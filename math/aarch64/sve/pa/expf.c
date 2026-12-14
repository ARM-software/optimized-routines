/*
 * Low-accuracy single-precision vector e^x function.
 *
 * Copyright (c) 2025-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "sv_math.h"
#include "test_sig.h"
#include "test_defs.h"
#include "sv_expf_inline.h"
#include "math_entry.h"

/* Roughly 87.3. For x < -Thres, the result is subnormal and not handled
   correctly by FEXPA.  */
#define Thres 0x1.5d5e2ap+6f

static const struct data
{
  struct sv_expf_data d;
  float thres;
} data = {
  .d = SV_EXPF_DATA,
  .thres = Thres,
};

static svfloat32_t NOINLINE
special_case (svfloat32_t x, svbool_t special, const struct sv_expf_data *d)
{
  return sv_call_f32 (expf, x, expf_inline (x, svptrue_b32 (), d), special);
}

/* Low-accuracy SVE expf.
   Worst-case error is 248.94 +0.5 ULP.
   arm_math_sve_fast_expf(0x1.5d5314p+6) got 0x1.fd3a6p+125
					want 0x1.fd3c52p+125.  */
svfloat32_t MATH_NAME (sve, pa, f32, exp) (svfloat32_t x, const svbool_t pg)
{
  const struct data *d = ptr_barrier (&data);
  svbool_t is_special_case = svacgt (pg, x, d->thres);
  if (unlikely (svptest_any (pg, is_special_case)))
    return special_case (x, is_special_case, &d->d);
  return expf_inline (x, pg, &d->d);
}
MATH_ALIAS (SVF1, MATH_NAME (sve, pa, f32, exp), arm_math_sve_fast_expf)

TEST_ULP (MATH_NAME (sve, pa, f32, exp), 4096)
TEST_SYM_INTERVAL (MATH_NAME (sve, pa, f32, exp), 0, Thres, 50000)
TEST_SYM_INTERVAL (MATH_NAME (sve, pa, f32, exp), Thres, inf, 50000)
CLOSE_SVE_ATTR
