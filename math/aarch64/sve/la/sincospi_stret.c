/*
 * Double-precision SVE sincospi function (structure-return).
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "sv_math.h"
#include "math_entry.h"
#include "sv_sincospi_common.h"
#include "test_defs.h"

/* Double-precision vector function allowing calculation of both sinpi and
   cospi in one function call, using shared argument reduction and polynomial
   coefficients. Component 0 is sin(pi * x), and component 1 is cos(pi * x).
   Worst-case error for sinpi is 3.09 ULP:
   _ZGVsMxv_sincospi_stret_sin (0x1.7a41deb4b21e1p+14)
    got 0x1.fd54d0b327cf1p-1
   want 0x1.fd54d0b327cf4p-1.
   Worst-case error for cospi is 3.16 ULP:
   _ZGVsMxv_sincospi_stret_cos (-0x1.11e3c7e284adep-5)
    got 0x1.fd2da484ff3ffp-1
   want 0x1.fd2da484ff402p-1.  */
svfloat64x2_t MATH_NAME (sve, la, f64, sincospi_stret) (svfloat64_t x,
							svbool_t pg)
{
  return sv_sincospi_inline (pg, x);
}

MATH_GNU_ALIAS (SVD1_STRET, MATH_NAME (sve, la, f64, sincospi_stret),
		_ZGVsMxv_sincospi_stret)

TEST_ULP (MATH_NAME (sve, la, f64, sincospi_stret_sin), 2.59)
TEST_ULP (MATH_NAME (sve, la, f64, sincospi_stret_cos), 2.66)
#define SV_SINCOSPI_STRET_INTERVAL(lo, hi, n)                                 \
  TEST_INTERVAL (MATH_NAME (sve, la, f64, sincospi_stret_sin), lo, hi, n)     \
  TEST_INTERVAL (MATH_NAME (sve, la, f64, sincospi_stret_cos), lo, hi, n)
SV_SINCOSPI_STRET_INTERVAL (0, 0, 1)
SV_SINCOSPI_STRET_INTERVAL (-0, -0, 1)
SV_SINCOSPI_STRET_INTERVAL (0.25, 0.25, 1)
SV_SINCOSPI_STRET_INTERVAL (-0.25, -0.25, 1)
SV_SINCOSPI_STRET_INTERVAL (0.5, 0.5, 1)
SV_SINCOSPI_STRET_INTERVAL (-0.5, -0.5, 1)
SV_SINCOSPI_STRET_INTERVAL (1, 1, 1)
SV_SINCOSPI_STRET_INTERVAL (-1, -1, 1)
SV_SINCOSPI_STRET_INTERVAL (1.5, 1.5, 1)
SV_SINCOSPI_STRET_INTERVAL (-1.5, -1.5, 1)
SV_SINCOSPI_STRET_INTERVAL (inf, inf, 1)
SV_SINCOSPI_STRET_INTERVAL (-inf, -inf, 1)
SV_SINCOSPI_STRET_INTERVAL (nan, nan, 1)
SV_SINCOSPI_STRET_INTERVAL (0, 0x1p23, 500000)
SV_SINCOSPI_STRET_INTERVAL (-0, -0x1p23, 500000)
SV_SINCOSPI_STRET_INTERVAL (0x1p23, inf, 10000)
SV_SINCOSPI_STRET_INTERVAL (-0x1p23, -inf, 10000)
CLOSE_SVE_ATTR
