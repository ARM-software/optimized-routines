/*
 * Single-precision vector sincospi function (structure-return).
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "v_math.h"
#include "math_entry.h"
#include "v_sincospif_common.h"
#include "test_defs.h"

/* Single-precision vector function allowing calculation of both sinpi and
   cospi in one function call, using shared argument reduction and polynomial
   coefficients. Component 0 is sin(pi * x), and component 1 is cos(pi * x).
   Worst-case error for sinpi is 3.04 ULP:
   _ZGVnN4v_sincospif_stret_sin (0x1.1d341ap-1)
    got 0x1.f7cd56p-1
   want 0x1.f7cd5p-1.
   Worst-case error for cospi is 3.18 ULP:
   _ZGVnN4v_sincospif_stret_cos (0x1.d341a8p-5)
    got 0x1.f7cd56p-1
   want 0x1.f7cd5p-1.  */
VPCS_ATTR float32x4x2_t MATH_NAME (advsimd, la, f32,
				   sincospi_stret) (float32x4_t x)
{
  return v_sincospif_inline (x);
}

MATH_GNU_ALIAS (VF1_STRET, MATH_NAME (advsimd, la, f32, sincospi_stret),
		_ZGVnN4v_sincospif_stret)

TEST_ULP (MATH_NAME (advsimd, la, f32, sincospi_stret_sin), 2.54)
TEST_ULP (MATH_NAME (advsimd, la, f32, sincospi_stret_cos), 2.68)
#define V_SINCOSPIF_STRET_INTERVAL(lo, hi, n)                                 \
  TEST_INTERVAL (MATH_NAME (advsimd, la, f32, sincospi_stret_sin), lo, hi, n) \
  TEST_INTERVAL (MATH_NAME (advsimd, la, f32, sincospi_stret_cos), lo, hi, n)
V_SINCOSPIF_STRET_INTERVAL (0, 0, 1)
V_SINCOSPIF_STRET_INTERVAL (-0, -0, 1)
V_SINCOSPIF_STRET_INTERVAL (0.25, 0.25, 1)
V_SINCOSPIF_STRET_INTERVAL (-0.25, -0.25, 1)
V_SINCOSPIF_STRET_INTERVAL (0.5, 0.5, 1)
V_SINCOSPIF_STRET_INTERVAL (-0.5, -0.5, 1)
V_SINCOSPIF_STRET_INTERVAL (1, 1, 1)
V_SINCOSPIF_STRET_INTERVAL (-1, -1, 1)
V_SINCOSPIF_STRET_INTERVAL (1.5, 1.5, 1)
V_SINCOSPIF_STRET_INTERVAL (-1.5, -1.5, 1)
V_SINCOSPIF_STRET_INTERVAL (inf, inf, 1)
V_SINCOSPIF_STRET_INTERVAL (-inf, -inf, 1)
V_SINCOSPIF_STRET_INTERVAL (nan, nan, 1)
V_SINCOSPIF_STRET_INTERVAL (0, 0x1p20, 500000)
V_SINCOSPIF_STRET_INTERVAL (-0, -0x1p20, 500000)
V_SINCOSPIF_STRET_INTERVAL (0x1p20, inf, 10000)
V_SINCOSPIF_STRET_INTERVAL (-0x1p20, -inf, 10000)
