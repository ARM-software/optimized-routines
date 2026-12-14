/*
 * Public, unstable AOR interfaces.
 *
 * Copyright (c) 2015-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#ifndef _ARM_MATH_H
#define _ARM_MATH_H

/* Match the library default without depending on internal headers.  */
#ifndef USE_GLIBC_ABI
# if defined __linux__ && defined __GNUC__
#  define USE_GLIBC_ABI 1
# else
#  define USE_GLIBC_ABI 0
# endif
#endif

#include "math_attributes.h"

#if __aarch64__
# include <arm_neon.h>
#endif

#if __aarch64__ && __linux__
# include <arm_sve.h>
#endif

#ifdef __cplusplus
extern "C"
{
#endif

  /* These public arm_math_* interfaces are unstable: names, signatures and
     availability may change between releases.  */

  /* Availability follows the existing build configuration. Accuracy names
     identify the contribution class; each routine documents its full contract.
     Entries without an accuracy component have not moved into a bucket yet. */

  float arm_math_scalar_ha_cos_f32 (float);
  double arm_math_scalar_ha_exp_f64 (double);
  double arm_math_scalar_ha_exp10_f64 (double);
  double arm_math_scalar_ha_exp2_f64 (double);
  float arm_math_scalar_ha_exp2_f32 (float);
  float arm_math_scalar_ha_exp_f32 (float);
  double arm_math_scalar_ha_log_f64 (double);
  float arm_math_scalar_ha_log10_f32 (float);
  double arm_math_scalar_ha_log2_f64 (double);
  float arm_math_scalar_ha_log2_f32 (float);
  float arm_math_scalar_ha_log_f32 (float);
  double arm_math_scalar_ha_pow_f64 (double, double);
  float arm_math_scalar_ha_pow_f32 (float, float);
  void arm_math_scalar_ha_sincos_f32 (float, float *, float *);
  float arm_math_scalar_ha_sin_f32 (float);
  double arm_math_scalar_la_erf_f64 (double);
  float arm_math_scalar_la_erf_f32 (float);

#if __aarch64__
  /* Keep scalar PA routines on AArch64 for now. Before enabling them on
     other targets, validate their performance and accuracy requirements.  */
  double arm_math_scalar_pa_acos_f64 (double);
  float arm_math_scalar_pa_acos_f32 (float);
  double arm_math_scalar_pa_acosh_f64 (double);
  float arm_math_scalar_pa_acosh_f32 (float);
  double arm_math_scalar_pa_asin_f64 (double);
  float arm_math_scalar_pa_asin_f32 (float);
  double arm_math_scalar_pa_asinh_f64 (double);
  float arm_math_scalar_pa_asinh_f32 (float);
  double arm_math_scalar_pa_atan_f64 (double);
  double arm_math_scalar_pa_atan2_f64 (double, double);
  float arm_math_scalar_pa_atan2_f32 (float, float);
  float arm_math_scalar_pa_atan_f32 (float);
  double arm_math_scalar_pa_atanh_f64 (double);
  float arm_math_scalar_pa_atanh_f32 (float);
  double arm_math_scalar_pa_cbrt_f64 (double);
  float arm_math_scalar_pa_cbrt_f32 (float);
  double arm_math_scalar_pa_cosh_f64 (double);
  float arm_math_scalar_pa_cosh_f32 (float);
  double arm_math_scalar_pa_erf_f64 (double);
  double arm_math_scalar_pa_erfc_f64 (double);
  float arm_math_scalar_pa_erfc_f32 (float);
  float arm_math_scalar_pa_erf_f32 (float);
  double arm_math_scalar_pa_erfinv_f64 (double);
  float arm_math_scalar_pa_erfinv_f32 (float);
  long double arm_math_scalar_pa_erfinv_ldbl (long double);
  double arm_math_scalar_pa_expm1_f64 (double);
  float arm_math_scalar_pa_expm1_f32 (float);
  double arm_math_scalar_pa_log10_f64 (double);
  double arm_math_scalar_pa_log1p_f64 (double);
  float arm_math_scalar_pa_log1p_f32 (float);
  double arm_math_scalar_pa_sinh_f64 (double);
  float arm_math_scalar_pa_sinh_f32 (float);
  float arm_math_scalar_pa_tan_f32 (float);
  double arm_math_scalar_pa_tanh_f64 (double);
  float arm_math_scalar_pa_tanh_f32 (float);

# if defined __linux__
  float32x4_t VPCS_ATTR arm_math_advsimd_cr_sin_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_cr_cos_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_cr_exp10_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_cr_exp2_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_cr_exp_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_ha_exp2_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_ha_exp_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_acos_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_acos_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_acosh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_acosh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_acospi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_acospi_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_asin_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_asin_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_asinh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_asinh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_asinpi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_asinpi_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_atan_f64 (float64x2_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_atan2_f64 (float64x2_t,
						       float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_atan2_f32 (float32x4_t,
						       float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_atan2pi_f64 (float64x2_t,
							 float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_atan2pi_f32 (float32x4_t,
							 float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_atan_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_atanh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_atanh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_atanpi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_atanpi_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_cbrt_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_cbrt_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_cos_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_cos_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_cosh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_cosh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_cospi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_cospi_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_erf_f64 (float64x2_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_erfc_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_erfc_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_erf_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_exp_f64 (float64x2_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_exp10_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_exp10_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_exp10m1_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_exp10m1_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_exp2_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_exp2_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_exp2m1_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_exp2m1_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_exp_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_expm1_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_expm1_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_hypot_f64 (float64x2_t,
						       float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_hypot_f32 (float32x4_t,
						       float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log_f64 (float64x2_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log10_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log10_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log10p1_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log10p1_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log1p_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log1p_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log2_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log2_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_log2p1_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log2p1_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_log_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_pow_f64 (float64x2_t, float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_pow_f32 (float32x4_t, float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_powr_f64 (float64x2_t,
						      float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_powr_f32 (float32x4_t,
						      float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_rsqrt_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_rsqrt_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_sin_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_sin_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_sinh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_sinh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_sinpi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_sinpi_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_tan_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_tan_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_tanh_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_tanh_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_la_tanpi_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_la_tanpi_f32 (float32x4_t);
  float64x2x2_t VPCS_ATTR arm_math_advsimd_la_sincos_stret_f64 (float64x2_t);
  float64x2x2_t VPCS_ATTR arm_math_advsimd_la_sincospi_stret_f64 (float64x2_t);
  float32x4x2_t VPCS_ATTR arm_math_advsimd_la_sincospi_stret_f32 (float32x4_t);
  float32x4x2_t VPCS_ATTR arm_math_advsimd_la_sincos_stret_f32 (float32x4_t);
  float16x8_t VPCS_ATTR arm_math_advsimd_cr_exp_f16 (float16x8_t);
  float64x2x2_t VPCS_ATTR arm_math_advsimd_la_cexpi_f64 (float64x2_t);
  float32x4x2_t VPCS_ATTR arm_math_advsimd_la_cexpi_f32 (float32x4_t);
  float64x2x2_t VPCS_ATTR arm_math_advsimd_la_cexpipi_f64 (float64x2_t);
  float32x4x2_t VPCS_ATTR arm_math_advsimd_la_cexpipi_f32 (float32x4_t);
  void VPCS_ATTR arm_math_advsimd_la_sincos_f64 (float64x2_t, double *,
						 double *);
  void VPCS_ATTR arm_math_advsimd_la_sincos_f32 (float32x4_t, float *,
						 float *);
  void VPCS_ATTR arm_math_advsimd_la_sincospi_f64 (float64x2_t, double *,
						   double *);
  void VPCS_ATTR arm_math_advsimd_la_sincospi_f32 (float32x4_t, float *,
						   float *);
  float64x2_t VPCS_ATTR arm_math_advsimd_lgamma_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_lgamma_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_modf_f64 (float64x2_t, double *);
  float64x2x2_t VPCS_ATTR arm_math_advsimd_modf_stret_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_modf_f32 (float32x4_t, float *);
  float32x4x2_t VPCS_ATTR arm_math_advsimd_modf_stret_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_pa_cos_f32 (float32x4_t);
  float64x2_t VPCS_ATTR arm_math_advsimd_pa_erfinv_f64 (float64x2_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_pa_erfinv_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_pa_exp_f32 (float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_pa_pow_f32 (float32x4_t, float32x4_t);
  float32x4_t VPCS_ATTR arm_math_advsimd_pa_sin_f32 (float32x4_t);
# else
  float32x4_t arm_math_advsimd_novpcs_cr_sin_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_cr_cos_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_cr_exp10_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_cr_exp2_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_cr_exp_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_ha_exp2_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_ha_exp_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_acos_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_acos_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_acosh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_acosh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_acospi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_acospi_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_asin_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_asin_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_asinh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_asinh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_asinpi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_asinpi_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_atan_f64 (float64x2_t);
  float64x2_t arm_math_advsimd_novpcs_la_atan2_f64 (float64x2_t, float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_atan2_f32 (float32x4_t, float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_atan2pi_f64 (float64x2_t,
						      float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_atan2pi_f32 (float32x4_t,
						      float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_la_atan_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_atanh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_atanh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_atanpi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_atanpi_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_cbrt_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_cbrt_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_cos_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_cos_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_cosh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_cosh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_cospi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_cospi_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_erf_f64 (float64x2_t);
  float64x2_t arm_math_advsimd_novpcs_la_erfc_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_erfc_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_la_erf_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_exp_f64 (float64x2_t);
  float64x2_t arm_math_advsimd_novpcs_la_exp10_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_exp10_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_exp10m1_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_exp10m1_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_exp2_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_exp2_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_exp2m1_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_exp2m1_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_la_exp_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_expm1_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_expm1_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_hypot_f64 (float64x2_t, float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_hypot_f32 (float32x4_t, float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_log_f64 (float64x2_t);
  float64x2_t arm_math_advsimd_novpcs_la_log10_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_log10_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_log10p1_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_log10p1_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_log1p_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_log1p_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_log2_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_log2_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_log2p1_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_log2p1_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_la_log_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_pow_f64 (float64x2_t, float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_pow_f32 (float32x4_t, float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_powr_f64 (float64x2_t, float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_powr_f32 (float32x4_t, float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_rsqrt_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_rsqrt_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_sin_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_sin_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_sinh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_sinh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_sinpi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_sinpi_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_tan_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_tan_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_tanh_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_tanh_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_la_tanpi_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_la_tanpi_f32 (float32x4_t);
  float64x2x2_t arm_math_advsimd_novpcs_la_sincos_stret_f64 (float64x2_t);
  float64x2x2_t arm_math_advsimd_novpcs_la_sincospi_stret_f64 (float64x2_t);
  float32x4x2_t arm_math_advsimd_novpcs_la_sincospi_stret_f32 (float32x4_t);
  float32x4x2_t arm_math_advsimd_novpcs_la_sincos_stret_f32 (float32x4_t);
  float64x2x2_t arm_math_advsimd_novpcs_la_cexpi_f64 (float64x2_t);
  float32x4x2_t arm_math_advsimd_novpcs_la_cexpi_f32 (float32x4_t);
  float64x2x2_t arm_math_advsimd_novpcs_la_cexpipi_f64 (float64x2_t);
  float32x4x2_t arm_math_advsimd_novpcs_la_cexpipi_f32 (float32x4_t);
  void arm_math_advsimd_novpcs_la_sincos_f64 (float64x2_t, double *, double *);
  void arm_math_advsimd_novpcs_la_sincos_f32 (float32x4_t, float *, float *);
  void arm_math_advsimd_novpcs_la_sincospi_f64 (float64x2_t, double *,
						double *);
  void arm_math_advsimd_novpcs_la_sincospi_f32 (float32x4_t, float *, float *);
  float64x2_t arm_math_advsimd_novpcs_modf_f64 (float64x2_t, double *);
  float64x2x2_t arm_math_advsimd_novpcs_modf_stret_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_modf_f32 (float32x4_t, float *);
  float32x4x2_t arm_math_advsimd_novpcs_modf_stret_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_pa_cos_f32 (float32x4_t);
  float64x2_t arm_math_advsimd_novpcs_pa_erfinv_f64 (float64x2_t);
  float32x4_t arm_math_advsimd_novpcs_pa_erfinv_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_pa_exp_f32 (float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_pa_pow_f32 (float32x4_t, float32x4_t);
  float32x4_t arm_math_advsimd_novpcs_pa_sin_f32 (float32x4_t);
# endif
#endif

#if __aarch64__ && __linux__
  svfloat64x2_t arm_math_sve_la_sincos_stret_f64 (svfloat64_t, svbool_t);
  svfloat64x2_t arm_math_sve_la_sincospi_stret_f64 (svfloat64_t, svbool_t);
  svfloat32x2_t arm_math_sve_la_sincospi_stret_f32 (svfloat32_t, svbool_t);
  svfloat32x2_t arm_math_sve_la_sincos_stret_f32 (svfloat32_t, svbool_t);
  svfloat16_t arm_math_sve_ha_exp_f16 (svfloat16_t, svbool_t);
  svfloat64_t arm_math_sve_la_acos_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_acos_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_acosh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_acosh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_acospi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_acospi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_asin_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_asin_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_asinh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_asinh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_asinpi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_asinpi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_atan_f64 (svfloat64_t, svbool_t);
  svfloat64_t arm_math_sve_la_atan2_f64 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_atan2_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_atan2pi_f64 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_atan2pi_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_la_atan_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_atanh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_atanh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_atanpi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_atanpi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_cbrt_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_cbrt_f32 (svfloat32_t, svbool_t);
  svfloat64x2_t arm_math_sve_la_cexpi_f64 (svfloat64_t, svbool_t);
  svfloat32x2_t arm_math_sve_la_cexpi_f32 (svfloat32_t, svbool_t);
  svfloat64x2_t arm_math_sve_la_cexpipi_f64 (svfloat64_t, svbool_t);
  svfloat32x2_t arm_math_sve_la_cexpipi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_cos_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_cos_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_cosh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_cosh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_cospi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_cospi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_erf_f64 (svfloat64_t, svbool_t);
  svfloat64_t arm_math_sve_la_erfc_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_erfc_f32 (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_la_erf_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_exp_f64 (svfloat64_t, svbool_t);
  svfloat64_t arm_math_sve_la_exp10_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_exp10_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_exp10m1_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_exp10m1_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_exp2_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_exp2_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_exp2m1_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_exp2m1_f32 (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_la_exp_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_expm1_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_expm1_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_hypot_f64 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_hypot_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_log_f64 (svfloat64_t, svbool_t);
  svfloat64_t arm_math_sve_la_log10_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_log10_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_log10p1_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_log10p1_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_log1p_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_log1p_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_log2_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_log2_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_log2p1_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_log2p1_f32 (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_la_log_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_pow_f64 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_pow_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_powr_f64 (svfloat64_t, svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_powr_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_rsqrt_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_rsqrt_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_sin_f64 (svfloat64_t, svbool_t);
  void arm_math_sve_la_sincos_f64 (svfloat64_t, double *, double *, svbool_t);
  void arm_math_sve_la_sincos_f32 (svfloat32_t, float *, float *, svbool_t);
  void arm_math_sve_la_sincospi_f64 (svfloat64_t, double *, double *,
				     svbool_t);
  void arm_math_sve_la_sincospi_f32 (svfloat32_t, float *, float *, svbool_t);
  svfloat32_t arm_math_sve_la_sin_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_sinh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_sinh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_sinpi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_sinpi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_tan_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_tan_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_tanh_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_tanh_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_la_tanpi_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_la_tanpi_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_modf_f64 (svfloat64_t, double *, svbool_t);
  svfloat64x2_t arm_math_sve_modf_stret_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_modf_f32 (svfloat32_t, float *, svbool_t);
  svfloat32x2_t arm_math_sve_modf_stret_f32 (svfloat32_t, svbool_t);

  svfloat32_t arm_math_sve_pa_cos_f32 (svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_pa_erfinv_f64 (svfloat64_t, svbool_t);
  svfloat32_t arm_math_sve_pa_erfinv_f32 (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_pa_exp_f32 (svfloat32_t, svbool_t);
  svfloat32_t arm_math_sve_pa_pow_f32 (svfloat32_t, svfloat32_t, svbool_t);
  svfloat64_t arm_math_sve_pa_powi_f64 (svfloat64_t, svint64_t, svbool_t);
  svfloat32_t arm_math_sve_pa_powi_f32 (svfloat32_t, svint32_t, svbool_t);
  svfloat32_t arm_math_sve_pa_sin_f32 (svfloat32_t, svbool_t);

#endif

#ifdef __cplusplus
}
#endif

#endif
