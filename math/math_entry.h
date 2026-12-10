/*
 * Emit compatibility exports for definitions using the AOR interface.
 *
 * Copyright (c) 2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#ifndef MATH_ENTRY_H
#define MATH_ENTRY_H

#include "math_names.h"

/* Sources define MATH_NAME entries with explicit C types.  Expand their
   names before emitting compatibility aliases, which retain the definition's
   address, PCS and attributes on ELF.  Other object formats use typed
   forwarding functions for the legacy names.  */
/* target is the implementation name, normally a MATH_NAME expansion;
   symbol is the compatibility name to export.  family selects the typed
   forwarding signature on non-ELF targets (for example SF1 or VD2).  */
#define MATH_ALIAS(family, target, symbol)                                    \
  MATH_ALIAS_EXPAND (family, target, symbol)
#define MATH_HIDDEN_ALIAS(family, target, symbol)                             \
  MATH_HIDDEN_ALIAS_EXPAND (family, target, symbol)

/* GNU vector names are optional; scalar libm aliases remain unconditional.  */
#if USE_GLIBC_ABI
# define MATH_GNU_ALIAS(family, target, symbol)                              \
    MATH_ALIAS (family, target, symbol)
#else
# define MATH_GNU_ALIAS(family, target, symbol)
#endif

#if defined __ELF__
# define MATH_ALIAS_EXPAND(family, target, symbol)                           \
    strong_alias (target, symbol)
# define MATH_HIDDEN_ALIAS_EXPAND(family, target, symbol)                    \
    hidden_alias (target, symbol)
#else
# define MATH_ALIAS_EXPAND(family, target, symbol)                           \
    MATH_FORWARD_##family (target, symbol)
# define MATH_HIDDEN_ALIAS_EXPAND(family, target, symbol)                    \
    HIDDEN MATH_FORWARD_##family (target, symbol)

# define MATH_FORWARD_SD1(target, symbol)                                    \
    double symbol (double x) { return target (x); }
# define MATH_FORWARD_SD1_L2(target, symbol)                                 \
    void symbol (double x, double *y, double *z) { target (x, y, z); }
# define MATH_FORWARD_SD2(target, symbol)                                    \
    double symbol (double x, double y) { return target (x, y); }
# define MATH_FORWARD_SF1(target, symbol)                                    \
    float symbol (float x) { return target (x); }
# define MATH_FORWARD_SF1_L2(target, symbol)                                 \
    void symbol (float x, float *y, float *z) { target (x, y, z); }
# define MATH_FORWARD_SF2(target, symbol)                                    \
    float symbol (float x, float y) { return target (x, y); }
# define MATH_FORWARD_SL1(target, symbol)                                    \
    long double symbol (long double x) { return target (x); }
# define MATH_FORWARD_SVD1(target, symbol)                                   \
    svfloat64_t symbol (svfloat64_t x, svbool_t y) { return target (x, y); }
# define MATH_FORWARD_SVD1_L1(target, symbol)                                \
    svfloat64_t symbol (svfloat64_t x, double *y, svbool_t z)                 \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVD1_L2(target, symbol)                                \
    void symbol (svfloat64_t x, double *y, double *z, svbool_t p)             \
    {                                                                         \
      target (x, y, z, p);                                                    \
    }
# define MATH_FORWARD_SVD1_STRET(target, symbol)                             \
    svfloat64x2_t symbol (svfloat64_t x, svbool_t y) { return target (x, y); }
# define MATH_FORWARD_SVD2(target, symbol)                                   \
    svfloat64_t symbol (svfloat64_t x, svfloat64_t y, svbool_t z)             \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVDI(target, symbol)                                   \
    svfloat64_t symbol (svfloat64_t x, svint64_t y, svbool_t z)               \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVF1(target, symbol)                                   \
    svfloat32_t symbol (svfloat32_t x, svbool_t y) { return target (x, y); }
# define MATH_FORWARD_SVF1_L1(target, symbol)                                \
    svfloat32_t symbol (svfloat32_t x, float *y, svbool_t z)                  \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVF1_L2(target, symbol)                                \
    void symbol (svfloat32_t x, float *y, float *z, svbool_t p)               \
    {                                                                         \
      target (x, y, z, p);                                                    \
    }
# define MATH_FORWARD_SVF1_STRET(target, symbol)                             \
    svfloat32x2_t symbol (svfloat32_t x, svbool_t y) { return target (x, y); }
# define MATH_FORWARD_SVF2(target, symbol)                                   \
    svfloat32_t symbol (svfloat32_t x, svfloat32_t y, svbool_t z)             \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVFI(target, symbol)                                   \
    svfloat32_t symbol (svfloat32_t x, svint32_t y, svbool_t z)               \
    {                                                                         \
      return target (x, y, z);                                                \
    }
# define MATH_FORWARD_SVH1(target, symbol)                                   \
    svfloat16_t symbol (svfloat16_t x, svbool_t y) { return target (x, y); }
# define MATH_FORWARD_VD1(target, symbol)                                    \
    float64x2_t VPCS_ATTR symbol (float64x2_t x) { return target (x); }
# define MATH_FORWARD_VD1_L1(target, symbol)                                 \
    float64x2_t VPCS_ATTR symbol (float64x2_t x, double *y)                   \
    {                                                                         \
      return target (x, y);                                                   \
    }
# define MATH_FORWARD_VD1_L2(target, symbol)                                 \
    void VPCS_ATTR symbol (float64x2_t x, double *y, double *z)               \
    {                                                                         \
      target (x, y, z);                                                       \
    }
# define MATH_FORWARD_VD1_STRET(target, symbol)                              \
    float64x2x2_t VPCS_ATTR symbol (float64x2_t x) { return target (x); }
# define MATH_FORWARD_VD2(target, symbol)                                    \
    float64x2_t VPCS_ATTR symbol (float64x2_t x, float64x2_t y)               \
    {                                                                         \
      return target (x, y);                                                   \
    }
# define MATH_FORWARD_VF1(target, symbol)                                    \
    float32x4_t VPCS_ATTR symbol (float32x4_t x) { return target (x); }
# define MATH_FORWARD_VF1_L1(target, symbol)                                 \
    float32x4_t VPCS_ATTR symbol (float32x4_t x, float *y)                    \
    {                                                                         \
      return target (x, y);                                                   \
    }
# define MATH_FORWARD_VF1_L2(target, symbol)                                 \
    void VPCS_ATTR symbol (float32x4_t x, float *y, float *z)                 \
    {                                                                         \
      target (x, y, z);                                                       \
    }
# define MATH_FORWARD_VF1_STRET(target, symbol)                              \
    float32x4x2_t VPCS_ATTR symbol (float32x4_t x) { return target (x); }
# define MATH_FORWARD_VF2(target, symbol)                                    \
    float32x4_t VPCS_ATTR symbol (float32x4_t x, float32x4_t y)               \
    {                                                                         \
      return target (x, y);                                                   \
    }
# define MATH_FORWARD_VH1(target, symbol)                                    \
    float16x8_t VPCS_ATTR symbol (float16x8_t x) { return target (x); }
#endif

#endif
