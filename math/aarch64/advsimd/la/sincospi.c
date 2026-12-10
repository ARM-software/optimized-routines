/*
 * Double-precision vector sincospi function.
 *
 * Copyright (c) 2024-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "v_math.h"
#include "v_sincospi_common.h"
#include "test_defs.h"
#include "math_entry.h"

/* Double-precision vector function allowing calculation of both sin and cos in
   one function call, using separate argument reduction and shared low-order
   polynomials.
   Approximation for vector double-precision sincospi(x).
   Maximum Error 3.09 ULP:
  _ZGVnN2v_sincospi_sin(0x1.7a41deb4b21e1p+14) got 0x1.fd54d0b327cf1p-1
					      want 0x1.fd54d0b327cf4p-1
   Maximum Error 3.16 ULP:
  _ZGVnN2v_sincospi_cos(-0x1.11e3c7e284adep-5) got 0x1.fd2da484ff3ffp-1
					      want 0x1.fd2da484ff402p-1.  */
VPCS_ATTR void MATH_NAME (advsimd, la, f64, sincospi) (float64x2_t x,
						       double *out_sin,
						       double *out_cos)
{
  float64x2x2_t sc = v_sincospi_inline (x);

  vst1q_f64 (out_sin, sc.val[0]);
  vst1q_f64 (out_cos, sc.val[1]);
}
MATH_GNU_ALIAS (VD1_L2, MATH_NAME (advsimd, la, f64, sincospi),
		_ZGVnN2vl8l8_sincospi)

TEST_ULP (MATH_NAME (advsimd, la, f64, sincospi_sin), 2.59)
TEST_ULP (MATH_NAME (advsimd, la, f64, sincospi_cos), 2.66)
#define V_SINCOSPI_INTERVAL(lo, hi, n)                                        \
  TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, sincospi_sin), lo, hi, n)   \
  TEST_SYM_INTERVAL (MATH_NAME (advsimd, la, f64, sincospi_cos), lo, hi, n)
V_SINCOSPI_INTERVAL (0, 0x1p-63, 10000)
V_SINCOSPI_INTERVAL (0x1p-63, 0.5, 50000)
V_SINCOSPI_INTERVAL (0.5, 0x1p63, 50000)
V_SINCOSPI_INTERVAL (0x1p63, inf, 10000)
