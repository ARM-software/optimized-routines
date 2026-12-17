/*
 * Double-precision vector cospi function.
 *
 * Copyright (c) 2023-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "mathlib.h"
#include "v_math.h"
#include "v_poly_f64.h"
#include "test_sig.h"
#include "test_defs.h"
#include "math_entry.h"

static const struct data
{
  float64x2_t poly[10];
  float64x2_t range_val;
} data = {
  /* Polynomial coefficients generated using Remez algorithm,
     see sinpi.sollya for details.  */
  .poly = { V2 (0x1.921fb54442d184p1), V2 (-0x1.4abbce625be53p2),
	    V2 (0x1.466bc6775ab16p1), V2 (-0x1.32d2cce62dc33p-1),
	    V2 (0x1.507834891188ep-4), V2 (-0x1.e30750a28c88ep-8),
	    V2 (0x1.e8f48308acda4p-12), V2 (-0x1.6fc0032b3c29fp-16),
	    V2 (0x1.af86ae521260bp-21), V2 (-0x1.012a9870eeb7dp-25) },
  .range_val = V2 (0x1p53),
};

/* Approximation for vector double-precision cospi(x).
   The maximum observed error is 2.75 + 0.5 ULP.
   _ZGVnN2v_cospi(0x1.f691211cc5978p-6)
    got 0x1.fd9fe07f782bfp-1
   want 0x1.fd9fe07f782c2p-1.  */
float64x2_t VPCS_ATTR MATH_NAME (advsimd, la, f64, cospi) (float64x2_t x)
{
  const struct data *d = ptr_barrier (&data);

  uint64x2_t odd
      = vshlq_n_u64 (vreinterpretq_u64_s64 (vcvtaq_s64_f64 (x)), 63);

  float64x2_t r = vsubq_f64 (x, vrndaq_f64 (x));

  /* cospi(x) = sinpi(0.5 - abs(x)) for values -1/2 .. 1/2.  */
  r = vsubq_f64 (v_f64 (0.5), vabsq_f64 (r));

  /* y = sin(r).  */
  float64x2_t r2 = vmulq_f64 (r, r);
  float64x2_t r4 = vmulq_f64 (r2, r2);
  float64x2_t y = vmulq_f64 (v_pw_horner_9_f64 (r2, r4, d->poly), r);

  /* Finite |x| >= 2^53 is always an even integer.  For those inputs r is
     0.5, the polynomial gives +1 and the sign bit is cleared.  */
  odd = vbicq_u64 (odd, vcageq_f64 (x, d->range_val));
  return vreinterpretq_f64_u64 (veorq_u64 (vreinterpretq_u64_f64 (y), odd));
}
MATH_GNU_ALIAS (VD1, MATH_NAME (advsimd, la, f64, cospi), V_NAME_D1 (cospi))

TEST_ULP (MATH_NAME (advsimd, la, f64, cospi), 2.75)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, cospi), 0, 0x1p-63, 5000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, cospi), 0x1p-63, 0.5, 10000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, cospi), 0.5, 0x1p51, 10000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, cospi), 0x1p51, inf, 10000)
