/*
 * Single-precision SVE exp(y * log(x)) function.
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "sv_math.h"
#include "test_sig.h"
#include "test_defs.h"
#include "math_entry.h"
#include "sv_powf_inline.h"

/* A scalar subroutine used to fix main powrf special cases.  */
static inline float
powrf_specialcase (float x, float y)
{
  uint32_t ix = asuint (x);
  uint32_t iy = asuint (y);
  /* |y| is 0, Inf or NaN.  */
  if (unlikely (zeroinfnan (iy)))
    {
      /* |x| or |y| is NaN.  */
      if (2 * ix > 2u * 0x7f800000 || 2 * iy > 2u * 0x7f800000)
	return __builtin_nanf ("");
      /* |y| = 0.  */
      if (2 * iy == 0)
	{
	  /* |x| = 0 or Inf.  */
	  if ((2 * ix == 0) || (2 * ix == 2u * 0x7f800000))
	    return __builtin_nanf ("");
	  /* x is finite.  */
	  return 1.0f;
	}
      /* |y| = Inf and x = 1.0.  */
      if (ix == 0x3f800000)
	return __builtin_nanf ("");
      /* |x| < 1 and y = Inf or |x| > 1 and y = -Inf.  */
      if ((2 * ix < 2 * 0x3f800000) == !(iy & 0x80000000))
	return 0.0f;
      /* |y| = Inf and previous conditions not met.  */
      return y * y;
    }
  /* x is 0, Inf or NaN. Negative x are handled in the core.  */
  if (unlikely (zeroinfnan (ix)))
    {
      float x2 = x * x;
      return iy & 0x80000000 ? 1 / x2 : x2;
    }
  /* Return x for convenience, but make sure result is never used.  */
  return x;
}

/* Scalar fallback for special case routines with custom signature.  */
static svfloat32_t NOINLINE
sv_call_powrf_sc (svfloat32_t x1, svfloat32_t x2, svfloat32_t y, svbool_t cmp)
{
  return sv_call2_f32 (powrf_specialcase, x1, x2, y, cmp);
}

/* Implementation of SVE powrf.

   Shares the logarithm and FEXPA exponential core with SVE powf.

   The maximum observed error is 2.54 + 0.5 ULP.
   SV_NAME_F2 (powr) (0x1.0314fap+0, 0x1.cbc136p+12)
     got 0x1.000002p+127
    want 0x1.fffffep+126.  */
svfloat32_t MATH_NAME (sve, la, f32, powr) (svfloat32_t x, svfloat32_t y,
					    const svbool_t pg)
{
  const struct data *d = ptr_barrier (&data);

  svuint32_t vix = svreinterpret_u32 (x);
  svuint32_t viy = svreinterpret_u32 (y);

  svbool_t xpos = svcmpge (pg, x, sv_f32 (0.0f));

  /* Special cases of x or y: zero, inf and nan.  */
  svbool_t xspecial = sv_zeroinfnan (xpos, vix);
  svbool_t yspecial = sv_zeroinfnan (xpos, viy);
  svbool_t cmp = svorr_z (xpos, xspecial, yspecial);

  /* Cases of subnormal x: |x| < 0x1p-126.  */
  svbool_t x_is_subnormal = svaclt (xpos, x, d->small_bound);
  if (unlikely (svptest_any (xpos, x_is_subnormal)))
    {
      /* Normalize subnormal x so exponent becomes negative.  */
      vix = svreinterpret_u32 (svmul_m (x_is_subnormal, x, 0x1p23f));
      vix = svsub_m (x_is_subnormal, vix, d->subnormal_bias);
    }

  /* Part of core computation carried in working precision.  */
  svuint32_t tmp = svsub_x (xpos, vix, d->off);
  svuint32_t i
      = svand_x (xpos, svlsr_x (xpos, tmp, (23 - V_POWF_LOG2_TABLE_BITS)),
		 V_POWF_LOG2_N - 1);
  svuint32_t top = svand_x (xpos, tmp, 0xff800000);
  svuint32_t iz = svsub_x (xpos, vix, top);
  svint32_t k = svasr_x (xpos, svreinterpret_s32 (top), 23);

  /* Compute core in extended precision and return intermediate ylogx results
     to handle cases of underflow and underflow in exp.  */
  svfloat32_t ylogx;
  svfloat32_t ret = sv_powf_core (xpos, i, iz, k, y, &ylogx, d);

  /* Handle exp special cases of underflow and overflow.  */
  svbool_t no_uflow = svcmpgt (xpos, ylogx, d->uflow_bound);
  svbool_t oflow = svcmpgt (xpos, ylogx, d->oflow_bound);
  svfloat32_t ret_flow = svdup_n_f32_z (no_uflow, INFINITY);
  ret = svsel (svorn_z (xpos, oflow, no_uflow), ret_flow, ret);

  /* Cases of negative x.  */
  ret = svsel (xpos, ret, sv_f32 (__builtin_nanf ("")));

  if (unlikely (svptest_any (cmp, cmp)))
    return sv_call_powrf_sc (x, y, ret, cmp);

  return ret;
}
MATH_GNU_ALIAS (SVF2, MATH_NAME (sve, la, f32, powr), SV_NAME_F2 (powr))

TEST_ULP (MATH_NAME (sve, la, f32, powr), 2.55)
/* Add control lanes for normal, special and subnormal bases.  */
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, powr), 1)
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, powr), 0)
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, powr), 0x1p-127)
/* Wide intervals spanning the whole domain but shared between x and y.  */
#define SV_POWR_INTERVAL2(xlo, xhi, ylo, yhi, n)                              \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, powr), xlo, xhi, ylo, yhi, n)      \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, powr), xlo, xhi, -ylo, -yhi, n)    \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, powr), -xlo, -xhi, ylo, yhi, n)    \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, powr), -xlo, -xhi, -ylo, -yhi, n)
SV_POWR_INTERVAL2 (0, 0x1p-126, 0, inf, 40000)
SV_POWR_INTERVAL2 (0x1p-126, 1, 0, inf, 50000)
SV_POWR_INTERVAL2 (1, inf, 0, inf, 50000)
/* x~1 or y~1.  */
SV_POWR_INTERVAL2 (0x1p-1, 0x1p1, 0x1p-10, 0x1p10, 10000)
SV_POWR_INTERVAL2 (0x1.ep-1, 0x1.1p0, 0x1p8, 0x1p16, 10000)
SV_POWR_INTERVAL2 (0x1p-500, 0x1p500, 0x1p-1, 0x1p1, 10000)
/* around estimated argmaxs of ULP error.  */
SV_POWR_INTERVAL2 (0x1p-300, 0x1p-200, 0x1p-20, 0x1p-10, 10000)
SV_POWR_INTERVAL2 (0x1p50, 0x1p100, 0x1p-20, 0x1p-10, 10000)
#define SV_POWR_SPECIALX(ylo, yhi, n)                                         \
  SV_POWR_INTERVAL2 (0, 0, ylo, yhi, n)                                       \
  SV_POWR_INTERVAL2 (1, 1, ylo, yhi, n)                                       \
  SV_POWR_INTERVAL2 (inf, inf, ylo, yhi, n)                                   \
  SV_POWR_INTERVAL2 (nan, nan, ylo, yhi, n)                                   \
  SV_POWR_INTERVAL2 (0xffff0000, 0xffff0000, ylo, yhi, n)
#define SV_POWR_SPECIALY(xlo, xhi, n)                                         \
  SV_POWR_INTERVAL2 (xlo, xhi, 0, 0, n)                                       \
  SV_POWR_INTERVAL2 (xlo, xhi, inf, inf, n)                                   \
  SV_POWR_INTERVAL2 (xlo, xhi, nan, nan, n)                                   \
  SV_POWR_INTERVAL2 (xlo, xhi, 0xffff0000, 0xffff0000, n)
/* x is 0, inf or nan. |y| is finite.  */
SV_POWR_SPECIALX (0.0, inf, 1000)
/* x is 0, inf or nan. |y| is special.  */
SV_POWR_SPECIALX (0.0, 0.0, 1)
SV_POWR_SPECIALX (inf, inf, 1)
SV_POWR_SPECIALX (nan, nan, 1)
SV_POWR_SPECIALX (0xffff0000, 0xffff0000, 1)
/* |y| is 0, inf or nan. x is finite.  */
SV_POWR_SPECIALY (0.0, inf, 1000)
/* |y| is 0, inf or nan. x is special.  */
SV_POWR_SPECIALY (0.0, 0.0, 1)
SV_POWR_SPECIALY (1.0, 1.0, 1)
SV_POWR_SPECIALY (inf, inf, 1)
SV_POWR_SPECIALY (0xffff0000, 0xffff0000, 1)
/* x is negative.  */
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, powr), -0.0, -inf, 0, 0xffff0000,
		1000)
CLOSE_SVE_ATTR
