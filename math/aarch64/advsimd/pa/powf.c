/*
 * Low accuracy single-precision vector pow(x, y) function.
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "mathlib.h"
#include "v_math.h"
#include "test_defs.h"
#include "math_entry.h"

/* Fast inaccurate powf.
   Only tested with make check yet.
   Maximum measured error: 214.066 +0.5 ULP. BASIS 2.
   Maximum measured error: 262.151 +0.5 ULP. BASIS e.
   Maximum measured error: 249.575 +0.5 ULP. BASIS 10.  */
float32x4_t VPCS_ATTR NOINLINE MATH_NAME (advsimd, pa, f32,
					  pow) (float32x4_t x, float32x4_t y)
{
  float32x4_t logx = MATH_NAME (advsimd, la, f32, log2) (x);
  float32x4_t ylogx = vmulq_f32 (y, logx);
  return MATH_NAME (advsimd, la, f32, exp2) (ylogx);
}
MATH_ALIAS (VF2, MATH_NAME (advsimd, pa, f32, pow), arm_math_advsimd_fast_powf)

TEST_ULP (MATH_NAME (advsimd, pa, f32, pow), 4096)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1p-1, 0x1p1, 0x1p-7,
		0x1p7, 500000)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1p-1, 0x1p1, -0x1p-7,
		-0x1p7, 500000)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1p-70, 0x1p70, 0x1p-1,
		0x1p1, 500000)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1p-70, 0x1p70, -0x1p-1,
		-0x1p1, 500000)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1.ep-1, 0x1.1p0, 0x1p8,
		0x1p14, 500000)
TEST_INTERVAL2 (MATH_NAME (advsimd, pa, f32, pow), 0x1.ep-1, 0x1.1p0, -0x1p8,
		-0x1p14, 500000)
