/*
 * Single-precision correctly rounded vector cos(x) function.
 *
 * Copyright (c) 2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "v_math.h"
#include "math_entry.h"
#include "test_defs.h"
#include "test_sig.h"

static const struct data
{
  float64x2_t shift;
  float64x2_t c0, c2, c4, c6;
  double large_inv_pi[16][2];
  double c1, c3, c5, c7;
  float64x2_t large_bound;
  float64x2_t hard_input[4];
  float64x2_t hard_output[4];
  uint64x2_t min_exp_group;
  float64x2_t inf, nan;
} cosf_data = {
  .shift = V2 (0x1.8p52),

  /* FP64 cospi coefficents, nudged to produce CR
     results for cosine when cast back to FP32.  */
  .c0 = V2 (0x1p2),
  .c1 = -0x1.de9e64df22f07p1,
  .c2 = V2 (0x1.472be1223eeadp0),
  .c3 = -0x1.d4fcd82b511ebp-3,
  .c4 = V2 (0x1.9f05c866286ddp-6),
  .c5 = -0x1.f308c07837812p-10,
  .c6 = V2 (0x1.b22004be59c73p-14),
  .c7 = -0x1.14bd54572305fp-18,

  .large_bound = V2 (0x1.90bdfcp+20),

  /* Two-double expansions of 2^(8*q) / pi, reduced modulo an even
     integer.  */
  .large_inv_pi = {
    { 0x1.45f306dc9c883p-2, -0x1.6b01ec55ff4d6p-56 },
    { -0x1.067c91b1bbeadp-1, -0x1.80f62a0b82b2dp-55 },
    { 0x1.836e4e44152ap-1, -0x1.ec54170565912p-56 },
    { -0x1.236377d5ac07bp-2, -0x1.505c1596447e5p-58 },
    { -0x1.b1bbead603d8bp-1, 0x1.f47d4d377036ep-55 },
    { -0x1.bbead603d8a83p-1, 0x1.f534ddc0db629p-57 },
    { 0x1.529fc2757d1f5p-5, 0x1.a6ee06db14acdp-60 },
    { 0x1.29fc2757d1f53p-1, 0x1.377036d8a5665p-55 },
    { 0x1.fc2757d1f534ep-1, -0x1.1f924eb53361ep-56 },
    { 0x1.3abe8fa9a6eep-4, 0x1.b6c52b3278872p-58 },
    { -0x1.505c1596447e5p-2, 0x1.b14acc9e21c82p-56 },
    { -0x1.70565911f924fp-4, 0x1.2b32788720840p-58 },
    { 0x1.f534ddc0db629p-1, 0x1.664f10e4107f9p-55 },
    { 0x1.45f306dc9c883p-26, -0x1.6b01ec5417056p-80 },
    { 0x1.45f306dc9c883p-18, -0x1.6b01ec5417056p-72 },
    { 0x1.45f306dc9c883p-10, -0x1.6b01e7abff3d6p-64 },
  },

  .hard_input[0] = V2 (0x1.90bdfcp+20),
  .hard_input[1] = V2 (0x1.fcd9eep+38),
  .hard_input[2] = V2 (0x1.3170fp+63),
  .hard_input[3] = V2 (0x1.15313ep+69),
  .hard_output[0] = V2 (0x1.fffffca833f5ap-2),
  .hard_output[1] = V2 (0x1.ffff3c46518f0p-2),
  .hard_output[2] = V2 (0x1.ba08d3c73542dp-6),
  .hard_output[3] = V2 (0x1.ffffd81ece554p-2),

  .min_exp_group = V2 (131),
  .inf = V2 (INFINITY),
  .nan = V2 (NAN),
};

struct reduction
{
  float64x2_t r;
  uint64x2_t odd;
};

static inline float64x2x2_t
v_lookup (const double tab[][2], uint64x2_t idx)
{
  float64x2_t row0 = vld1q_f64 (tab[idx[0] & 15]);
  float64x2_t row1 = vld1q_f64 (tab[idx[1] & 15]);
  return (float64x2x2_t){ vzip1q_f64 (row0, row1), vzip2q_f64 (row0, row1) };
}

static inline struct reduction VPCS_ATTR
fast_reduction (float64x2_t x, const struct data *d)
{
  float64x2_t inv_pi = vld1q_f64 ((double *) &d->large_inv_pi);

  float64x2_t z = vfmaq_laneq_f64 (d->shift, x, inv_pi, 0);
  float64x2_t t = vsubq_f64 (d->shift, z);
  float64x2_t r = vfmaq_laneq_f64 (t, x, inv_pi, 0);
  r = vfmaq_laneq_f64 (r, x, inv_pi, 1);

  return (struct reduction){ r, vreinterpretq_u64_f64 (z) };
}

static inline struct reduction VPCS_ATTR
large_reduction (float64x2_t x, const struct data *d)
{
  /* Scale x to an integer below 2^33, then multiply by an
     exponent-indexed table row reduced modulo an even integer.  */
  uint64x2_t ix = vreinterpretq_u64_f64 (x);

  uint64x2_t exp_group = vshrq_n_u64 (vshlq_n_u64 (ix, 1), 56);

  /* Clamping inputs to q = 0 allows this reduction to work for the
     entire domain, drastically reducing control flow complexity.  */
  uint64x2_t is_small = vcltq_u64 (exp_group, d->min_exp_group);
  exp_group = vbslq_u64 (is_small, d->min_exp_group, exp_group);

  uint64x2_t q = vsubq_u64 (exp_group, d->min_exp_group);

  float64x2x2_t c = v_lookup (d->large_inv_pi, q);
  float64x2_t c_hi = c.val[0];
  float64x2_t c_lo = c.val[1];

  /* xr = x * 2^(-8*q), and is bound by [2^25, 2^33) for |x| >= 2^25.  */
  uint64x2_t scale = vshlq_n_u64 (q, 55);
  float64x2_t xr = vreinterpretq_f64_u64 (vsubq_u64 (ix, scale));

  /* Remove integer portion of pi_hi, and add tail.  */
  float64x2_t biased = vfmaq_f64 (d->shift, xr, c_hi);
  float64x2_t neg_kd = vsubq_f64 (d->shift, biased);
  float64x2_t r = vfmaq_f64 (neg_kd, xr, c_hi);
  r = vfmaq_f64 (r, xr, c_lo);

  uint64x2_t is_finite = vcaltq_f64 (x, d->inf);
  r = vbslq_f64 (is_finite, r, d->nan);

  float64x2_t ax = vabsq_f64 (x);
  uint64x2_t hard0 = vceqq_f64 (ax, d->hard_input[0]);
  uint64x2_t hard1 = vceqq_f64 (ax, d->hard_input[1]);
  uint64x2_t hard2 = vceqq_f64 (ax, d->hard_input[2]);
  uint64x2_t hard3 = vceqq_f64 (ax, d->hard_input[3]);
  uint64x2_t is_hard
      = vorrq_u64 (vorrq_u64 (hard0, hard1), vorrq_u64 (hard2, hard3));
  if (unlikely (v_any_u64 (is_hard)))
    {
      /* Choose reduced arguments whose polynomial results round correctly.  */
      r = vbslq_f64 (hard0, d->hard_output[0], r);
      r = vbslq_f64 (hard1, d->hard_output[1], r);
      r = vbslq_f64 (hard2, d->hard_output[2], r);
      r = vbslq_f64 (hard3, d->hard_output[3], r);
    }

  return (struct reduction){ r, vreinterpretq_u64_f64 (biased) };
}

/* Approximate cos(pi * r) as (1/4 - r^2) * P(r^2) for |r| <= 0.5.  */
static inline float64x2_t VPCS_ATTR
cos_poly (float64x2_t r, const struct data *d)
{
  float64x2_t c13 = vld1q_f64 (&d->c1);
  float64x2_t c57 = vld1q_f64 (&d->c5);
  float64x2_t r2 = vmulq_f64 (r, r);
  float64x2_t r4 = vmulq_f64 (r2, r2);

  float64x2_t p01 = vfmaq_laneq_f64 (d->c0, r2, c13, 0);
  float64x2_t p23 = vfmaq_laneq_f64 (d->c2, r2, c13, 1);
  float64x2_t p45 = vfmaq_laneq_f64 (d->c4, r2, c57, 0);
  float64x2_t p67 = vfmaq_laneq_f64 (d->c6, r2, c57, 1);

  float64x2_t p47 = vfmaq_f64 (p45, r4, p67);
  float64x2_t p27 = vfmaq_f64 (p23, r4, p47);
  float64x2_t p07 = vfmaq_f64 (p01, r4, p27);

  float64x2_t factor = vfmsq_f64 (v_f64 (0.25), r, r);

  return vmulq_f64 (factor, p07);
}

static inline struct reduction VPCS_ATTR
inline_reduction (float64x2_t x, const struct data *d)
{
  uint64x2_t special = vcageq_f64 (x, d->large_bound);
  if (unlikely (v_any_u64 (special)))
    return large_reduction (x, d);
  return fast_reduction (x, d);
}

/* Single-precision correctly rounded vector cosf routine.  */
float32x4_t VPCS_ATTR MATH_NAME (advsimd, cr, f32, cos) (float32x4_t x)
{
  const struct data *d = ptr_barrier (&cosf_data);

  float64x2_t x_lo = vcvt_f64_f32 (vget_low_f32 (x));
  float64x2_t x_hi = vcvt_high_f64_f32 (x);

  struct reduction reduce_lo = inline_reduction (x_lo, d);
  struct reduction reduce_hi = inline_reduction (x_hi, d);

  float64x2_t p_lo = cos_poly (reduce_lo.r, d);
  float64x2_t p_hi = cos_poly (reduce_hi.r, d);

  float32x4_t y = vcombine_f32 (vcvt_f32_f64 (p_lo), vcvt_f32_f64 (p_hi));
  uint32x4_t odd = vuzp1q_u32 (vreinterpretq_u32_u64 (reduce_lo.odd),
			       vreinterpretq_u32_u64 (reduce_hi.odd));
  uint32x4_t sign = vshlq_n_u32 (odd, 31);

  return vreinterpretq_f32_u32 (veorq_u32 (vreinterpretq_u32_f32 (y), sign));
}

TEST_SIG (V, F, 1, cr_cos, -3.1, 3.1)
TEST_ULP (MATH_NAME (advsimd, cr, f32, cos), 0.00)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, cr, f32, cos), 0, 0x1p-12, 50000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, cr, f32, cos), 0x1p-12, 0x1.90bdfcp+20,
		   500000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, cr, f32, cos), 0x1.90bdfcp+20, inf,
		   500000)
