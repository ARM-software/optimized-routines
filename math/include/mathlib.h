/*
 * Public API.
 *
 * Copyright (c) 2015-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#ifndef _MATHLIB_H
#define _MATHLIB_H

/* Public AOR names and their stability contract.  */
#include "arm_math.h"

#ifdef __cplusplus
extern "C"
{
#endif

  /* Legacy Arm entry points.  */
  float arm_math_erff (float);
  double arm_math_erf (double);
#if __aarch64__ && __linux__
  float32x4_t VPCS_ATTR arm_math_advsimd_fast_cosf (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_fast_expf (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_fast_powf (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_fast_sinf (float32x4_t);
  svfloat32_t arm_math_sve_fast_cosf (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_fast_expf (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_fast_powf (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_fast_sinf (svfloat32_t, svbool_t);
#endif

/* Scalar declarations also serve GCC autovectorisation on AArch64 Linux
   when the GNU vector ABI and fast-math are enabled.  */
#if USE_GLIBC_ABI && defined __aarch64__ && __linux__ && defined(__GNUC__)    \
    && !defined(__clang__) && defined(__FAST_MATH__)
#  define DECL_SIMD_aarch64 __attribute__ ((__simd__ ("notinbranch"), const))
#else
#  define DECL_SIMD_aarch64
#endif

  DECL_SIMD_aarch64 float cospif (float);
  DECL_SIMD_aarch64 float erfinvf (float);
  DECL_SIMD_aarch64 float sinpif (float);
  DECL_SIMD_aarch64 float tanpif (float);

  DECL_SIMD_aarch64 double cospi (double);
  DECL_SIMD_aarch64 double erfinv (double);
  DECL_SIMD_aarch64 double sinpi (double);
  DECL_SIMD_aarch64 double tanpi (double);

  long double erfinvl (long double);

  void sincosf (float, float *, float *);
  void sincospif (float, float *, float *);
  void sincospi (double, double *, double *);

  /* Redeclare standard libm functions to add the vector annotations.  */
  DECL_SIMD_aarch64 float acosf (float);
  DECL_SIMD_aarch64 float acoshf (float);
  DECL_SIMD_aarch64 float asinf (float);
  DECL_SIMD_aarch64 float asinhf (float);
  DECL_SIMD_aarch64 float atan2f (float, float);
  DECL_SIMD_aarch64 float atanf (float);
  DECL_SIMD_aarch64 float atanhf (float);
  DECL_SIMD_aarch64 float cbrtf (float);
  DECL_SIMD_aarch64 float cosf (float);
  DECL_SIMD_aarch64 float coshf (float);
  DECL_SIMD_aarch64 float erfcf (float);
  DECL_SIMD_aarch64 float erff (float);
  DECL_SIMD_aarch64 float exp10f (float);
  DECL_SIMD_aarch64 float exp2f (float);
  DECL_SIMD_aarch64 float expf (float);
  DECL_SIMD_aarch64 float expm1f (float);
  DECL_SIMD_aarch64 float hypotf (float, float);
  DECL_SIMD_aarch64 float log10f (float);
  DECL_SIMD_aarch64 float log1pf (float);
  DECL_SIMD_aarch64 float log2f (float);
  DECL_SIMD_aarch64 float logf (float);
  DECL_SIMD_aarch64 float powf (float, float);
  DECL_SIMD_aarch64 float sinf (float);
  DECL_SIMD_aarch64 float sinhf (float);
  DECL_SIMD_aarch64 float tanf (float);
  DECL_SIMD_aarch64 float tanhf (float);

  DECL_SIMD_aarch64 double acos (double);
  DECL_SIMD_aarch64 double acosh (double);
  DECL_SIMD_aarch64 double asin (double);
  DECL_SIMD_aarch64 double asinh (double);
  DECL_SIMD_aarch64 double atan2 (double, double);
  DECL_SIMD_aarch64 double atan (double);
  DECL_SIMD_aarch64 double atanh (double);
  DECL_SIMD_aarch64 double cbrt (double);
  DECL_SIMD_aarch64 double cos (double);
  DECL_SIMD_aarch64 double cosh (double);
  DECL_SIMD_aarch64 double erfc (double);
  DECL_SIMD_aarch64 double erf (double);
  DECL_SIMD_aarch64 double exp10 (double);
  DECL_SIMD_aarch64 double exp2 (double);
  DECL_SIMD_aarch64 double exp (double);
  DECL_SIMD_aarch64 double expm1 (double);
  DECL_SIMD_aarch64 double hypot (double, double);
  DECL_SIMD_aarch64 double log10 (double);
  DECL_SIMD_aarch64 double log1p (double);
  DECL_SIMD_aarch64 double log2 (double);
  DECL_SIMD_aarch64 double log (double);
  DECL_SIMD_aarch64 double pow (double, double);
  DECL_SIMD_aarch64 double sin (double);
  DECL_SIMD_aarch64 double sinh (double);
  DECL_SIMD_aarch64 double tan (double);
  DECL_SIMD_aarch64 double tanh (double);

#if USE_GLIBC_ABI && __aarch64__ && __linux__

  /* Vector functions following the vector PCS using ABI names.  */
  float32x4_t VPCS_ATTR _ZGVnN4v_acosf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_acoshf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_acospif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_asinf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_asinhf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_asinpif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_atanf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_atanhf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_atanpif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_cbrtf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_cosf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_coshf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_cospif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_erfcf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_erff (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_erfinvf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_exp10f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_exp2f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_exp2f_1u (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_exp2m1f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_exp10m1f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_expf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_expf_1u (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_expm1f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_lgammaf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_log10f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_log10p1f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_log1pf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_log2f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_log2p1f (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_logf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_rsqrtf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_sinf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_sinhf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_sinpif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_tanf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_tanhf (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4v_tanpif (float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4vl4_modff (float32x4_t, float *);
  float32x4_t VPCS_ATTR _ZGVnN4vv_atan2f (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4vv_atan2pif (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4vv_hypotf (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4vv_powrf (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR _ZGVnN4vv_powf (float32x4_t, float32x4_t);
  float32x4x2_t VPCS_ATTR _ZGVnN4v_cexpif (float32x4_t);
  float32x4x2_t VPCS_ATTR _ZGVnN4v_cexpipif (float32x4_t);
  float32x4x2_t VPCS_ATTR _ZGVnN4v_modff_stret (float32x4_t);
  void VPCS_ATTR _ZGVnN4vl4l4_sincosf (float32x4_t, float *, float *);
  void VPCS_ATTR _ZGVnN4vl4l4_sincospif (float32x4_t, float *, float *);

  float64x2_t VPCS_ATTR _ZGVnN2v_acos (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_acosh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_acospi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_asin (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_asinh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_asinpi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_atan (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_atanh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_atanpi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_cbrt (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_cos (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_cosh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_cospi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_erf (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_erfc (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_erfinv (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_exp (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_exp10 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_exp10m1 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_exp2 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_exp2m1 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_expm1 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_lgamma (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log10 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log10p1 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log1p (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log2 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_log2p1 (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_rsqrt (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_sin (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_sinh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_sinpi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_tan (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_tanh (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2v_tanpi (float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2vl8_modf (float64x2_t, double *);
  float64x2_t VPCS_ATTR _ZGVnN2vv_atan2 (float64x2_t, float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2vv_atan2pi (float64x2_t, float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2vv_hypot (float64x2_t, float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2vv_pow (float64x2_t, float64x2_t);
  float64x2_t VPCS_ATTR _ZGVnN2vv_powr (float64x2_t, float64x2_t);
  float64x2x2_t VPCS_ATTR _ZGVnN2v_cexpi (float64x2_t);
  float64x2x2_t VPCS_ATTR _ZGVnN2v_cexpipi (float64x2_t x);
  float64x2x2_t VPCS_ATTR _ZGVnN2v_modf_stret (float64x2_t x);
  void VPCS_ATTR _ZGVnN2vl8l8_sincos (float64x2_t, double *, double *);
  void VPCS_ATTR _ZGVnN2vl8l8_sincospi (float64x2_t, double *, double *);

  svfloat16_t _ZGVsMxv_expf16_1u (svfloat16_t, svbool_t);

  svfloat32_t _ZGVsMxv_acosf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_acoshf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_acospif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_asinf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_asinhf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_asinpif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_atanf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_atanhf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_atanpif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_cbrtf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_cosf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_coshf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_cospif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_erfcf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_erff (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_erfinvf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_exp10f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_exp2f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_expf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_expm1f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_exp2m1f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_exp10m1f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_log10f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_log10p1f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_log1pf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_log2f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_log2p1f (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_logf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_rsqrtf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_sinf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_sinhf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_sinpif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_tanf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_tanhf (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxv_tanpif (svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvl4_modff (svfloat32_t, float *, svbool_t);
  svfloat32_t _ZGVsMxvv_atan2f (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvv_atan2pif (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvv_hypotf (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvv_powrf (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvv_powf (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t _ZGVsMxvv_powi (svfloat32_t, svint32_t, svbool_t);
  svfloat32x2_t _ZGVsMxv_cexpif (svfloat32_t, svbool_t);
  svfloat32x2_t _ZGVsMxv_cexpipif (svfloat32_t, svbool_t);
  svfloat32x2_t _ZGVsMxv_modff_stret (svfloat32_t, svbool_t);
  void _ZGVsMxvl4l4_sincosf (svfloat32_t, float *, float *, svbool_t);
  void _ZGVsMxvl4l4_sincospif (svfloat32_t, float *, float *, svbool_t);

  svfloat64_t _ZGVsMxv_acos (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_acosh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_acospi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_asin (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_asinh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_asinpi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_atan (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_atanh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_atanpi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_cbrt (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_cos (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_cosh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_cospi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_erf (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_erfc (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_erfinv (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_exp (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_exp10 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_exp10m1 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_exp2 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_exp2m1 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_expm1 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log10 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log10p1 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log1p (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log2 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_log2p1 (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_rsqrt (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_sin (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_sinh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_sinpi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_tan (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_tanh (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxv_tanpi (svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxvl8_modf (svfloat64_t, double *, svbool_t);
  svfloat64_t _ZGVsMxvv_atan2 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxvv_atan2pi (svfloat64_t, svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxvv_hypot (svfloat64_t, svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxvv_pow (svfloat64_t, svfloat64_t, svbool_t);
  svfloat64_t _ZGVsMxvv_powk (svfloat64_t, svint64_t, svbool_t);
  svfloat64_t _ZGVsMxvv_powr (svfloat64_t, svfloat64_t, svbool_t);
  svfloat64x2_t _ZGVsMxv_cexpi (svfloat64_t, svbool_t);
  svfloat64x2_t _ZGVsMxv_cexpipi (svfloat64_t, svbool_t);
  svfloat64x2_t _ZGVsMxv_modf_stret (svfloat64_t, svbool_t);
  void _ZGVsMxvl8l8_sincos (svfloat64_t, double *, double *, svbool_t);
  void _ZGVsMxvl8l8_sincospi (svfloat64_t, double *, double *, svbool_t);

  float32x4x2_t VPCS_ATTR _ZGVnN4v_sincosf_stret (float32x4_t);
  float32x4x2_t VPCS_ATTR _ZGVnN4v_sincospif_stret (float32x4_t);
  float64x2x2_t VPCS_ATTR _ZGVnN2v_sincos_stret (float64x2_t);
  float64x2x2_t VPCS_ATTR _ZGVnN2v_sincospi_stret (float64x2_t);
  svfloat32x2_t _ZGVsMxv_sincosf_stret (svfloat32_t, svbool_t);
  svfloat32x2_t _ZGVsMxv_sincospif_stret (svfloat32_t, svbool_t);
  svfloat64x2_t _ZGVsMxv_sincos_stret (svfloat64_t, svbool_t);
  svfloat64x2_t _ZGVsMxv_sincospi_stret (svfloat64_t, svbool_t);

#endif

#ifdef __cplusplus
}
#endif

#endif
