/*
 * Single-precision vector modf(x, *y) function (structure-return).
 *
 * Copyright (c) 2024-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "v_math.h"
#include "v_modff_inline.h"
#include "test_sig.h"
#include "test_defs.h"
#include "math_entry.h"

/* Modff algorithm. Produces exact values in all rounding modes.  */
float32x4x2_t VPCS_ATTR MATH_NAME (advsimd, base, f32,
				   modf_stret) (float32x4_t x)
{
  return v_modff_inline (x);
}
MATH_GNU_ALIAS (VF1_STRET, MATH_NAME (advsimd, base, f32, modf_stret),
		V_NAME_F1_STRET (modf))

TEST_ULP (MATH_NAME (advsimd, base, f32, modf_stret_frac), 0.0)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, base, f32, modf_stret_frac), 0, 1,
		   20000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, base, f32, modf_stret_frac), 1, inf,
		   20000)

TEST_ULP (MATH_NAME (advsimd, base, f32, modf_stret_int), 0.0)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, base, f32, modf_stret_int), 0, 1, 20000)
TEST_SYM_INTERVAL (MATH_NAME (advsimd, base, f32, modf_stret_int), 1, inf,
		   20000)
