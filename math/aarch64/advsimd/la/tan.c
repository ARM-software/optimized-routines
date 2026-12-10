/*
 * Double-precision vector tan(x) function.
 *
 * Copyright (c) 2023-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "v_math.h"
#include "v_poly_f64.h"
#include "test_sig.h"
#include "test_defs.h"
/* Enable accurate reduction to keep special case error < 3.  */
#define WANT_ACCURATE_REDUCTION 1
#include "v_trig_fallback.h"
#include "math_entry.h"

static const struct data
{
  float64x2_t poly[9];
  double half_pi[2];
  float64x2_t two_over_pi, shift;
  float64x2_t range_val;
} data = {
  /* Coefficients generated using FPMinimax.  */
  .poly = { V2 (0x1.5555555555556p-2), V2 (0x1.1111111110a63p-3),
	    V2 (0x1.ba1ba1bb46414p-5), V2 (0x1.664f47e5b5445p-6),
	    V2 (0x1.226e5e5ecdfa3p-7), V2 (0x1.d6c7ddbf87047p-9),
	    V2 (0x1.7ea75d05b583ep-10), V2 (0x1.289f22964a03cp-11),
	    V2 (0x1.4e4fd14147622p-12) },
  .half_pi = { 0x1.921fb54442d18p0, 0x1.1a62633145c07p-54 },
  .two_over_pi = V2 (0x1.45f306dc9c883p-1),
  .shift = V2 (0x1.8p52),
  .range_val = V2 (0x1p23),
};

#define RangeVal 0x4160000000000000  /* asuint64(0x1p23).  */
#define TinyBound 0x3e50000000000000 /* asuint64(2^-26).  */

/* Special cases use a vectorized implementation of sin(x) / cos(x).  */
static float64x2_t VPCS_ATTR NOINLINE
special_case (float64x2_t x, float64x2_t n, float64x2_t d, uint64x2_t special)
{
  uint64x2_t is_inf = vcageq_f64 (x, v_f64 (INFINITY));

  /* For large values, we can compute tan(x) = sin(x) / cos(x).  */
  struct reduction_result_t r = v_large_range_reduction (x, &reduction_data);
  float64x2x2_t lookup = v_sincos_lookup (r.quadrant);
  float64x2x2_t eval_fast = v_sincos_eval (r.remainder, &reduction_data);

  /* Construct sin(x) and cos (x) from k and r, using angle addition formula,
    with approximations of sin(r) and cos(r) - 1 to reduce rounding errors.
    sin(x) = sin(k + r)
    = cos(k)*sin(r) + sin(k)*cos(r)
    = cos(k)*sin(r) + sin(k)*cosm1(r) + sin(k).
    cos(x) = cos(k + r)
      = cos(k)*cos(r) - sin(k)*sin(r)
      = cos(k)*cosm1(r) - sin(k)*sin(r) + cos(k).  */

  float64x2_t sin_k = lookup.val[0];
  float64x2_t cos_k = lookup.val[1];
  float64x2_t sin_r = eval_fast.val[0];
  float64x2_t cosm1_r = eval_fast.val[1];

  float64x2_t sin_k_cosm1_r = vmulq_f64 (sin_k, cosm1_r);
  float64x2_t sin = vfmaq_f64 (sin_k_cosm1_r, cos_k, sin_r);

  float64x2_t cos_k_cosm1_r = vmulq_f64 (cos_k, cosm1_r);
  float64x2_t cos = vfmsq_f64 (cos_k_cosm1_r, sin_k, sin_r);

  sin = vaddq_f64 (sin, sin_k);
  cos = vaddq_f64 (cos, cos_k);

  /* For special lanes, computes sin(x)/cos(x)
     For non-special lanes, computes n/d.  */
  float64x2_t n_comb = vbslq_f64 (special, sin, n);
  float64x2_t d_comb = vbslq_f64 (special, cos, d);

  float64x2_t div = vdivq_f64 (n_comb, d_comb);

  return vbslq_f64 (is_inf, v_f64 (NAN), div);
}

/* Vector version of tan.
   Maximum observed error is 2.83 + 0.5 ULP when |x| >= 0x1p23.
   _ZGVnN2v_tan (0x1.ebf54d48ea5e9p+580)
    got 0x1.ff898411c4eep+5
   want 0x1.ff898411c4eddp+5
   The fast path has a higher maximum error than the special domain:
   The maximum observed error is 2.98 + 0.5 ULP when |x| < 0x1p23.
   _ZGVnN2v_tan (0x1.4457047ef78d8p+20)
    got -0x1.f6ccd8ecf7dedp+37
   want -0x1.f6ccd8ecf7deap+37.  */
float64x2_t VPCS_ATTR MATH_NAME (advsimd, la, f64, tan) (float64x2_t x)
{
  const struct data *dat = ptr_barrier (&data);
  /* Our argument reduction cannot calculate q with sufficient accuracy for
     very large inputs. For large values we use the special case to compute
     tan(x) = sin(x) / cos(x).  */

  /* q = nearest integer to 2 * x / pi.  */
  float64x2_t q
      = vsubq_f64 (vfmaq_f64 (dat->shift, x, dat->two_over_pi), dat->shift);
  int64x2_t qi = vcvtq_s64_f64 (q);

  /* Use q to reduce x to r in [-pi/4, pi/4], by:
     r = x - q * pi/2, in extended precision.  */
  float64x2_t half_pi = vld1q_f64 (dat->half_pi);
  float64x2_t r = vfmsq_laneq_f64 (x, q, half_pi, 0);
  r = vfmsq_laneq_f64 (r, q, half_pi, 1);
  /* Further reduce r to [-pi/8, pi/8], to be reconstructed using double angle
     formula.  */
  r = vmulq_n_f64 (r, 0.5);

  /* Approximate tan(r) using order 8 polynomial.
     tan(x) is odd, so polynomial has the form:
     tan(x) ~= x + C0 * x^3 + C1 * x^5 + C3 * x^7 + ...
     Hence we first approximate P(r) = C1 + C2 * r^2 + C3 * r^4 + ...
     Then compute the approximation by:
     tan(r) ~= r + r^3 * (C0 + r^2 * P(r)).  */
  float64x2_t r2 = vmulq_f64 (r, r), r4 = vmulq_f64 (r2, r2),
	      r8 = vmulq_f64 (r4, r4);
  /* Offset coefficients to evaluate from C1 onwards.  */
  float64x2_t p = v_estrin_7_f64 (r2, r4, r8, dat->poly + 1);
  p = vfmaq_f64 (dat->poly[0], p, r2);
  p = vfmaq_f64 (r, r2, vmulq_f64 (p, r));

  /* Recombination uses double-angle formula:
     tan(2x) = 2 * tan(x) / (1 - (tan(x))^2)
     and reciprocity around pi/2:
     tan(x) = 1 / (tan(pi/2 - x))
     to assemble result using change-of-sign and conditional selection of
     numerator/denominator, dependent on odd/even-ness of q (hence quadrant).
   */
  float64x2_t n = vfmaq_f64 (v_f64 (-1), p, p);
  float64x2_t d = vaddq_f64 (p, p);

  uint64x2_t no_recip = vtstq_u64 (vreinterpretq_u64_s64 (qi), v_u64 (1));

  uint64x2_t special = vcageq_f64 (x, dat->range_val);
  float64x2_t swap = vbslq_f64 (no_recip, n, vnegq_f64 (d));
  d = vbslq_f64 (no_recip, d, n);
  n = swap;

  if (unlikely (v_any_u64 (special)))
    return special_case (x, n, d, special);

  return vdivq_f64 (n, d);
}
MATH_GNU_ALIAS (VD1, MATH_NAME (advsimd, la, f64, tan), V_NAME_D1 (tan))

TEST_SIG (V, D, 1, tan, -3.1, 3.1)
TEST_ULP (MATH_NAME (advsimd, la, f64, tan), 2.99)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, tan), 0, TinyBound, 5000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, tan), TinyBound, RangeVal,
		   100000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, tan), RangeVal, inf, 5000)
