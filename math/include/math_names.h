/*
 * AOR entry-point names, independent of the GNU compatibility ABI.
 *
 * Copyright (c) 2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#ifndef MATH_NAMES_H
#define MATH_NAMES_H

#include "math_attributes.h"

/* MATH_NAME returns the implementation's symbol token.  For example,
   MATH_NAME (scalar, ha, f32, exp) is arm_math_scalar_ha_exp_f32.
   C types and attributes remain explicit at the definition.  */
/* Precision is explicit in the name; ldbl denotes C long double.  Entries
   without an accuracy classification use base.  */
#define MATH_NAME(form, accuracy, precision, fun)                             \
  MATH_NAME_##accuracy (MATH_NAME_##form, fun, precision)

#define MATH_NAME_scalar arm_math_scalar
#define MATH_NAME_sve arm_math_sve

/* Use a separate namespace for the default PCS.  */
#if !defined __linux__
# define MATH_NAME_advsimd arm_math_advsimd_novpcs
#else
# define MATH_NAME_advsimd arm_math_advsimd
#endif

#define MATH_NAME_base(prefix, fun, precision)                                \
  MATH_NAME_BASE (prefix, fun, precision)
#define MATH_NAME_cr(prefix, fun, precision)                                  \
  MATH_NAME_ACCURACY (prefix, cr, fun, precision)
#define MATH_NAME_ha(prefix, fun, precision)                                  \
  MATH_NAME_ACCURACY (prefix, ha, fun, precision)
#define MATH_NAME_la(prefix, fun, precision)                                  \
  MATH_NAME_ACCURACY (prefix, la, fun, precision)
#define MATH_NAME_pa(prefix, fun, precision)                                  \
  MATH_NAME_ACCURACY (prefix, pa, fun, precision)
#define MATH_NAME_BASE(prefix, fun, precision) prefix##_##fun##_##precision
#define MATH_NAME_ACCURACY(prefix, accuracy, fun, precision)                  \
  prefix##_##accuracy##_##fun##_##precision

/* Expand the selected symbol before stringifying it for tool output.  */
#define MATH_NAME_STRING(name) MATH_NAME_STRING_ (name)
#define MATH_NAME_STRING_(name) #name

#endif
