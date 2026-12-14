/*
 * Single-precision SVE sincospi function (structure-return).
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "sv_math.h"
#include "math_entry.h"
#include "sv_sincospif_common.h"
#include "test_defs.h"

/* Single-precision vector function allowing calculation of both sinpi and
   cospi in one function call, using shared argument reduction and polynomial
   coefficients. Component 0 is sin(pi * x), and component 1 is cos(pi * x).
   Worst-case error for sinpi is 3.04 ULP:
   _ZGVsMxv_sincospif_stret_sin (0x1.b51b8p-2)
    got 0x1.f28b5ep-1
   want 0x1.f28b58p-1.
   Worst-case error for cospi is 3.18 ULP:
   _ZGVsMxv_sincospif_stret_cos (0x1.d341a8p-5)
    got 0x1.f7cd56p-1
   want 0x1.f7cd5p-1.  */
svfloat32x2_t MATH_NAME (sve, la, f32, sincospi_stret) (svfloat32_t x,
							svbool_t pg)
{
  return sv_sincospif_inline (pg, x);
}

MATH_GNU_ALIAS (SVF1_STRET, MATH_NAME (sve, la, f32, sincospi_stret),
		_ZGVsMxv_sincospif_stret)

TEST_ULP (MATH_NAME (sve, la, f32, sincospi_stret_sin), 2.54)
TEST_ULP (MATH_NAME (sve, la, f32, sincospi_stret_cos), 2.68)
#define SV_SINCOSPIF_STRET_INTERVAL(lo, hi, n)                                \
  TEST_INTERVAL (MATH_NAME (sve, la, f32, sincospi_stret_sin), lo, hi, n)     \
  TEST_INTERVAL (MATH_NAME (sve, la, f32, sincospi_stret_cos), lo, hi, n)
SV_SINCOSPIF_STRET_INTERVAL (0, 0, 1)
SV_SINCOSPIF_STRET_INTERVAL (-0, -0, 1)
SV_SINCOSPIF_STRET_INTERVAL (0.25, 0.25, 1)
SV_SINCOSPIF_STRET_INTERVAL (-0.25, -0.25, 1)
SV_SINCOSPIF_STRET_INTERVAL (0.5, 0.5, 1)
SV_SINCOSPIF_STRET_INTERVAL (-0.5, -0.5, 1)
SV_SINCOSPIF_STRET_INTERVAL (1, 1, 1)
SV_SINCOSPIF_STRET_INTERVAL (-1, -1, 1)
SV_SINCOSPIF_STRET_INTERVAL (1.5, 1.5, 1)
SV_SINCOSPIF_STRET_INTERVAL (-1.5, -1.5, 1)
SV_SINCOSPIF_STRET_INTERVAL (inf, inf, 1)
SV_SINCOSPIF_STRET_INTERVAL (-inf, -inf, 1)
SV_SINCOSPIF_STRET_INTERVAL (nan, nan, 1)
SV_SINCOSPIF_STRET_INTERVAL (0, 0x1p20, 500000)
SV_SINCOSPIF_STRET_INTERVAL (-0, -0x1p20, 500000)
SV_SINCOSPIF_STRET_INTERVAL (0x1p20, inf, 10000)
SV_SINCOSPIF_STRET_INTERVAL (-0x1p20, -inf, 10000)
CLOSE_SVE_ATTR
