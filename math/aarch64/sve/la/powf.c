/*
 * Single-precision SVE x^y function.
 *
 * Copyright (c) 2023-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "sv_math.h"
#include "test_sig.h"
#include "test_defs.h"
#include "math_entry.h"
#include "sv_powf_inline.h"

/* A scalar subroutine used to fix main power special cases. Similar to the
   preamble of scalar powf except that we do not update ix and sign_bias. This
   is done in the preamble of the SVE powf.  */
static inline float
powf_specialcase (float x, float y)
{
  uint32_t ix = asuint (x);
  uint32_t iy = asuint (y);
  if (unlikely (zeroinfnan (iy)))
    {
      if (2 * iy == 0)
	return issignalingf_inline (x) ? x + y : 1.0f;
      if (ix == 0x3f800000)
	return issignalingf_inline (y) ? x + y : 1.0f;
      if (2 * ix > 2u * 0x7f800000 || 2 * iy > 2u * 0x7f800000)
	return x + y;
      if (2 * ix == 2 * 0x3f800000)
	return 1.0f;
      if ((2 * ix < 2 * 0x3f800000) == !(iy & 0x80000000))
	return 0.0f; /* |x|<1 && y==inf or |x|>1 && y==-inf.  */
      return y * y;
    }
  if (unlikely (zeroinfnan (ix)))
    {
      float x2 = x * x;
      if (ix & 0x80000000 && checkint (iy) == 1)
	x2 = -x2;
      return iy & 0x80000000 ? 1 / x2 : x2;
    }
  /* Return x for convenience, but make sure result is never used.  */
  return x;
}

/* Scalar fallback for special case routines with custom signature.  */
static svfloat32_t NOINLINE
sv_call_powf_sc (svfloat32_t x1, svfloat32_t x2, svfloat32_t y, svbool_t cmp)
{
  return sv_call2_f32 (powf_specialcase, x1, x2, y, cmp);
}

/* Implementation of SVE powf.

   Shares the logarithm and FEXPA exponential core with SVE powrf.

   The maximum observed error is 2.54 + 0.5 ULP.
   SV_NAME_F2 (pow) (0x1.0314fap+0, 0x1.cbc136p+12)
     got 0x1.000002p+127
    want 0x1.fffffep+126.  */
svfloat32_t MATH_NAME (sve, la, f32, pow) (svfloat32_t x, svfloat32_t y,
					   const svbool_t pg)
{
  const struct data *d = ptr_barrier (&data);

  svuint32_t vix0 = svreinterpret_u32 (x);
  svuint32_t viy0 = svreinterpret_u32 (y);

  /* Negative x cases.  */
  svbool_t xisneg = svcmplt (pg, x, sv_f32 (0));

  /* Set sign and ix depending on sign of x and nature of y.  */
  svbool_t yint_or_xpos = pg;
  svuint32_t sign = sv_u32 (0);
  svuint32_t vix = vix0;
  if (unlikely (svptest_any (pg, xisneg)))
    {
      /* Determine nature of y, preserving lanes where x isn't negative.  */
      yint_or_xpos = svorn_z (pg, svisint (xisneg, y), xisneg);
      svbool_t yisodd_xisneg = svisodd (xisneg, y);
      /* Discard sign, regardless of y value (for efficiency).  */
      vix = svand_x (svptrue_b32 (), vix0, 0x7fffffff);
      /* Extract sign if x is negative and y is odd.  */
      sign = svand_z (yisodd_xisneg, vix0, 0x80000000);
    }

  /* Special cases of x or y: zero, inf and nan.  */
  svbool_t xspecial = sv_zeroinfnan (pg, vix0);
  svbool_t yspecial = sv_zeroinfnan (pg, viy0);
  svbool_t cmp = svorr_z (pg, xspecial, yspecial);

  /* Cases of subnormal x: |x| < 0x1p-126.  */
  svbool_t x_is_subnormal = svaclt (yint_or_xpos, x, d->small_bound);
  if (unlikely (svptest_any (yint_or_xpos, x_is_subnormal)))
    {
      /* Normalize subnormal x so exponent becomes negative.  */
      vix = svreinterpret_u32 (
	  svmul_m (x_is_subnormal, svreinterpret_f32 (vix), 0x1p23f));
      /* Discard sign, regardless of x value (for efficiency).  */
      vix = svand_x (svptrue_b32 (), vix, 0x7fffffff);
      vix = svsub_m (x_is_subnormal, vix, d->subnormal_bias);
    }
  /* Part of core computation carried in working precision.  */
  svuint32_t tmp = svsub_x (yint_or_xpos, vix, d->off);
  svuint32_t i = svand_x (
      yint_or_xpos, svlsr_x (yint_or_xpos, tmp, (23 - V_POWF_LOG2_TABLE_BITS)),
      V_POWF_LOG2_N - 1);
  svuint32_t top = svand_x (yint_or_xpos, tmp, 0xff800000);
  svuint32_t iz = svsub_x (yint_or_xpos, vix, top);
  svint32_t k = svasr_x (yint_or_xpos, svreinterpret_s32 (top), 23);

  /* Compute core in extended precision and return intermediate ylogx results
     to handle cases of underflow and overflow in exp.  */
  svfloat32_t ylogx;
  svfloat32_t ret = sv_powf_core (yint_or_xpos, i, iz, k, y, &ylogx, d);

  /* Handle exp special cases of underflow and overflow.  */
  svfloat32_t ret_oflow = sv_f32 (INFINITY);
  svfloat32_t ret_uflow = sv_f32 (0);
  ret = svsel (svcmple (yint_or_xpos, ylogx, d->uflow_bound), ret_uflow, ret);
  ret = svsel (svcmpgt (yint_or_xpos, ylogx, d->oflow_bound), ret_oflow, ret);

  /* Copysign outside the core and after under/overflow.  */
  ret = svreinterpret_f32 (
      svorr_x (svptrue_b32 (), svreinterpret_u32 (ret), sign));

  /* Cases of finite y and finite negative x.  */
  ret = svsel (yint_or_xpos, ret, sv_f32 (__builtin_nanf ("")));

  if (unlikely (svptest_any (cmp, cmp)))
    return sv_call_powf_sc (x, y, ret, cmp);

  return ret;
}
MATH_GNU_ALIAS (SVF2, MATH_NAME (sve, la, f32, pow), SV_NAME_F2 (pow))

TEST_SIG (SV, F, 2, pow)
TEST_ULP (MATH_NAME (sve, la, f32, pow), 2.55)
/* Exercise negative-base lanes beside zero and subnormal bases.  */
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, pow), 1)
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, pow), 0)
TEST_CONTROL_VALUE (MATH_NAME (sve, la, f32, pow), 0x1p-127)
/* Wide intervals spanning the whole domain but shared between x and y.  */
#define SV_POWF_INTERVAL2(xlo, xhi, ylo, yhi, n)                              \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), xlo, xhi, ylo, yhi, n)       \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), xlo, xhi, -ylo, -yhi, n)     \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -xlo, -xhi, ylo, yhi, n)     \
  TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -xlo, -xhi, -ylo, -yhi, n)
SV_POWF_INTERVAL2 (0, 0x1p-126, 0, inf, 40000)
SV_POWF_INTERVAL2 (0x1p-126, 1, 0, inf, 50000)
SV_POWF_INTERVAL2 (1, inf, 0, inf, 50000)
/* x~1 or y~1.  */
SV_POWF_INTERVAL2 (0x1p-1, 0x1p1, 0x1p-10, 0x1p10, 10000)
SV_POWF_INTERVAL2 (0x1.ep-1, 0x1.1p0, 0x1p8, 0x1p16, 10000)
SV_POWF_INTERVAL2 (0x1p-500, 0x1p500, 0x1p-1, 0x1p1, 10000)
/* around estimated argmaxs of ULP error.  */
SV_POWF_INTERVAL2 (0x1p-300, 0x1p-200, 0x1p-20, 0x1p-10, 10000)
SV_POWF_INTERVAL2 (0x1p50, 0x1p100, 0x1p-20, 0x1p-10, 10000)
#define SV_POWF_SPECIALX(ylo, yhi, n)                                         \
  SV_POWF_INTERVAL2 (0, 0, ylo, yhi, n)                                       \
  SV_POWF_INTERVAL2 (1, 1, ylo, yhi, n)                                       \
  SV_POWF_INTERVAL2 (inf, inf, ylo, yhi, n)                                   \
  SV_POWF_INTERVAL2 (nan, nan, ylo, yhi, n)                                   \
  SV_POWF_INTERVAL2 (0xffff0000, 0xffff0000, ylo, yhi, n)
#define SV_POWF_SPECIALY(xlo, xhi, n)                                         \
  SV_POWF_INTERVAL2 (xlo, xhi, 0, 0, n)                                       \
  SV_POWF_INTERVAL2 (xlo, xhi, inf, inf, n)                                   \
  SV_POWF_INTERVAL2 (xlo, xhi, nan, nan, n)                                   \
  SV_POWF_INTERVAL2 (xlo, xhi, 0xffff0000, 0xffff0000, n)
/* x is 0, inf or nan. |y| is finite.  */
SV_POWF_SPECIALX (0.0, inf, 1000)
/* x is 0, inf or nan. |y| is special.  */
SV_POWF_SPECIALX (0.0, 0.0, 1)
SV_POWF_SPECIALX (inf, inf, 1)
SV_POWF_SPECIALX (nan, nan, 1)
SV_POWF_SPECIALX (0xffff0000, 0xffff0000, 1)
/* |y| is 0, inf or nan. x is finite.  */
SV_POWF_SPECIALY (0.0, inf, 1000)
/* |y| is 0, inf or nan. x is special.  */
SV_POWF_SPECIALY (0.0, 0.0, 1)
SV_POWF_SPECIALY (1.0, 1.0, 1)
SV_POWF_SPECIALY (inf, inf, 1)
SV_POWF_SPECIALY (0xffff0000, 0xffff0000, 1)
/* x is negative.  */
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -0.0, -inf, 0, 0xffff0000, 1000)

/* pow-specific cases, not shared with powr.  */

TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -2, -2, 1, 1, 1)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -2, -2, 2, 2, 1)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -2, -2, -1, -1, 1)

/* x is negative, y is odd or even integer, or y is real not integer.  */
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -0.0, -10.0, 3.0, 3.0, 10000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -0.0, -10.0, 4.0, 4.0, 10000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), -0.0, -10.0, 0.0, 10.0, 10000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), 0.0, 10.0, -0.0, -10.0, 10000)
/* |x| is inf, y is odd or even integer, or y is real not integer.  */
SV_POWF_INTERVAL2 (inf, inf, 0.5, 0.5, 1)
SV_POWF_INTERVAL2 (inf, inf, 1.0, 1.0, 1)
SV_POWF_INTERVAL2 (inf, inf, 2.0, 2.0, 1)
SV_POWF_INTERVAL2 (inf, inf, 3.0, 3.0, 1)
/* 0.0^y.  */
SV_POWF_INTERVAL2 (0.0, 0.0, 0.0, 0x1p120, 1000)
/* 1.0^y.  */
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), 1.0, 1.0, 0.0, 0x1p-50, 1000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), 1.0, 1.0, 0x1p-50, 1.0, 1000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), 1.0, 1.0, 1.0, 0x1p100, 1000)
TEST_INTERVAL2 (MATH_NAME (sve, la, f32, pow), 1.0, 1.0, -1.0, -0x1p120, 1000)
CLOSE_SVE_ATTR
