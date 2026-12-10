/*
 * Function entries for mathbench.
 *
 * Copyright (c) 2022-2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */
/* clang-format off */
{"pow", 'd', 0, 0.01, 11.1, {.d = xypow}},
D (xpow, 0.01, 11.1)
D (ypow, -9.9, 9.9)
#if defined (__APPLE__) || defined (_WIN32)
{"lgamma", 'd', 0, -10.0, 10.0, {.d = lgamma_r_wrap}},
#else
{"lgamma_r", 'd', 0, -10.0, 10.0, {.d = lgamma_r_wrap}},
#endif
{"powf", 'f', 0, 0.01, 11.1, {.f = xypowf}},
F (xpowf, 0.01, 11.1)
F (ypowf, -9.9, 9.9)
#if defined (__APPLE__) || defined (_WIN32)
{"lgammaf", 'f', 0, -10.0, 10.0, {.f = lgammaf_r_wrap}},
#else
{"lgammaf_r", 'f', 0, -10.0, 10.0, {.f = lgammaf_r_wrap}},
#endif
{"sincosf", 'f', 0, 0.1, 0.7, {.f = sincosf_wrap}},
{"sincosf", 'f', 0, 0.8, 3.1, {.f = sincosf_wrap}},
{"sincosf", 'f', 0, -3.1, 3.1, {.f = sincosf_wrap}},
{"sincosf", 'f', 0, 3.3, 33.3, {.f = sincosf_wrap}},
{"sincosf", 'f', 0, 100, 1000, {.f = sincosf_wrap}},
{"sincosf", 'f', 0, 1e6, 1e32, {.f = sincosf_wrap}},
{"sincospif", 'f', 0, -0.9, 0.9, {.f = sincospif_wrap}},
{"sincospi", 'd', 0, -0.9, 0.9, {.d = sincospi_wrap}},
{"atan2f", 'f', 0, -10.0, 10.0, {.f = atan2f_wrap}},
{"atan2",  'd', 0, -10.0, 10.0, {.d = atan2_wrap}},
{"atan2pif", 'f', 0, -10.0, 10.0, {.f = atan2pif_wrap}},
{"atan2pi", 'd', 0, -10.0, 10.0, {.d = atan2pi_wrap}},
{"powi",   'd', 0,  0.01, 11.1, {.d = powi_wrap}},
F (cospif, -0.9, 0.9)
D (cospi, -0.9, 0.9)
F (sinpif, -0.9, 0.9)
D (sinpi, -0.9, 0.9)
F (tanpif, -0.9, 0.9)
D (tanpi, -0.9, 0.9)

#if __aarch64__
D (arm_math_erf, -6.0, 6.0)
F (arm_math_erff, -4.0, 4.0)
{MATH_NAME_STRING (_ZGVnN4vv_atan2f), 'f', 'n', -10.0, 10.0, {.vnf = _Z_atan2f_wrap}},
{MATH_NAME_STRING (_ZGVnN2vv_atan2),  'd', 'n', -10.0, 10.0, {.vnd = _Z_atan2_wrap}},
{MATH_NAME_STRING (_ZGVnN4vv_atan2pif), 'f', 'n', -10.0, 10.0, {.vnf = _Z_atan2pif_wrap}},
{MATH_NAME_STRING (_ZGVnN2vv_atan2pi), 'd', 'n', -10.0, 10.0, {.vnd = _Z_atan2pi_wrap}},
{MATH_NAME_STRING (_ZGVnN4vv_hypotf), 'f', 'n', -10.0, 10.0, {.vnf = _Z_hypotf_wrap}},
{MATH_NAME_STRING (_ZGVnN2vv_hypot),  'd', 'n', -10.0, 10.0, {.vnd = _Z_hypot_wrap}},
{MATH_NAME_STRING (_ZGVnN2vv_pow),    'd', 'n', -10.0, 10.0, {.vnd = xy_Z_pow}},
{"x" MATH_NAME_STRING (_ZGVnN2vv_pow),   'd', 'n', -10.0, 10.0, {.vnd = x_Z_pow}},
{"y" MATH_NAME_STRING (_ZGVnN2vv_pow),   'd', 'n', -10.0, 10.0, {.vnd = y_Z_pow}},
{MATH_NAME_STRING (_ZGVnN2vv_powr),   'd', 'n',   0.01, 11.1, {.vnd = xy_Z_powr}},
{"x" MATH_NAME_STRING (_ZGVnN2vv_powr),  'd', 'n',   0.01, 11.1, {.vnd = x_Z_powr}},
{"y" MATH_NAME_STRING (_ZGVnN2vv_powr),  'd', 'n',  -10.0, 10.0, {.vnd = y_Z_powr}},
{MATH_NAME_STRING (_ZGVnN4vv_powf),  'f', 'n',   0.01, 11.1, {.vnf = xy_Z_powf}},
{"x" MATH_NAME_STRING (_ZGVnN4vv_powf), 'f', 'n',   0.01, 11.1, {.vnf = x_Z_powf}},
{"y" MATH_NAME_STRING (_ZGVnN4vv_powf), 'f', 'n',  -10.0, 10.0, {.vnf = y_Z_powf}},
{MATH_NAME_STRING (_ZGVnN4vv_powrf), 'f', 'n',   0.01, 11.1, {.vnf = xy_Z_powrf}},
{"x" MATH_NAME_STRING (_ZGVnN4vv_powrf), 'f', 'n',  0.01, 11.1, {.vnf = x_Z_powrf}},
{"y" MATH_NAME_STRING (_ZGVnN4vv_powrf), 'f', 'n', -10.0, 10.0, {.vnf = y_Z_powrf}},
{MATH_NAME_STRING (_ZGVnN4vl4_modff), 'f', 'n', -10.0, 10.0, {.vnf = _Z_modff_wrap}},
{MATH_NAME_STRING (_ZGVnN2vl8_modf),  'd', 'n', -10.0, 10.0, {.vnd = _Z_modf_wrap}},
{MATH_NAME_STRING (_ZGVnN4v_modff_stret), 'f', 'n', -10.0, 10.0, {.vnf = _Z_modff_stret_wrap}},
{MATH_NAME_STRING (_ZGVnN2v_modf_stret),  'd', 'n', -10.0, 10.0, {.vnd = _Z_modf_stret_wrap}},
{MATH_NAME_STRING (_ZGVnN4vl4l4_sincosf), 'f', 'n', -3.1, 3.1, {.vnf = _Z_sincosf_wrap}},
{MATH_NAME_STRING (_ZGVnN2vl8l8_sincos), 'd', 'n', -3.1, 3.1, {.vnd = _Z_sincos_wrap}},
{MATH_NAME_STRING (_ZGVnN4v_cexpif), 'f', 'n', -3.1, 3.1, {.vnf = _Z_cexpif_wrap}},
{MATH_NAME_STRING (_ZGVnN2v_cexpi), 'd', 'n', -3.1, 3.1, {.vnd = _Z_cexpi_wrap}},
{MATH_NAME_STRING (_ZGVnN4v_sincosf_stret), 'f', 'n', -3.1, 3.1, {.vnf = _Z_sincosf_stret_wrap}},
{MATH_NAME_STRING (_ZGVnN2v_sincos_stret), 'd', 'n', -3.1, 3.1, {.vnd = _Z_sincos_stret_wrap}},
#if __linux__
VNF (_ZGVnN4v_lgammaf, -10.0, 10.0)
VND (_ZGVnN2v_lgamma, -10.0, 10.0)
#endif
VNF (_ZGVnN4v_expf_1u, -9.9, 9.9)
VNF (_ZGVnN4v_exp2f_1u, -9.9, 9.9)
VNF (arm_math_advsimd_fast_cosf, -3.1, 3.1)
VNF (arm_math_advsimd_fast_sinf, -3.1, 3.1)
{MATH_NAME_STRING (arm_math_advsimd_fast_powf),  'f', 'n',  0.01, 11.1, {.vnf = xy_Z_fast_powf}},
{"x" MATH_NAME_STRING (arm_math_advsimd_fast_powf), 'f', 'n',  0.01, 11.1, {.vnf = x_Z_fast_powf}},
{"y" MATH_NAME_STRING (arm_math_advsimd_fast_powf), 'f', 'n', -10.0, 10.0, {.vnf = y_Z_fast_powf}},
VNF (arm_math_advsimd_fast_expf, -10.0,10.0)
VNF (_ZGVnN4v_asinpif, -0.9, 0.9)
VND (_ZGVnN2v_asinpi, -0.9, 0.9)
VNF (_ZGVnN4v_acospif, -0.9, 0.9)
VND (_ZGVnN2v_acospi, -0.9, 0.9)
VNF (_ZGVnN4v_atanpif, -0.9, 0.9)
VND (_ZGVnN2v_atanpi, -0.9, 0.9)
VNF (_ZGVnN4v_cospif, -0.9, 0.9)
VND (_ZGVnN2v_cospi, -0.9, 0.9)
VNF (_ZGVnN4v_exp10m1f, -10.0, 10.0)
VND (_ZGVnN2v_exp10m1, -10.0, 10.0)
VNF (_ZGVnN4v_exp2m1f, -10.0, 10.0)
VND (_ZGVnN2v_exp2m1, -10.0, 10.0)
VNF (_ZGVnN4v_log2p1f, -0.9, 10)
VND (_ZGVnN2v_log2p1, -0.9, 10)
VNF (_ZGVnN4v_log10p1f, -0.9, 10)
VND (_ZGVnN2v_log10p1, -0.9, 10)
VNF (_ZGVnN4v_rsqrtf, 0.0, 10)
VND (_ZGVnN2v_rsqrt, 0.0, 10)
VNF (_ZGVnN4v_sinpif, -0.9, 0.9)
VND (_ZGVnN2v_sinpi, -0.9, 0.9)
VNF (_ZGVnN4v_tanpif, -0.9, 0.9)
VND (_ZGVnN2v_tanpi, -0.9, 0.9)
{MATH_NAME_STRING (_ZGVnN4vl4l4_sincospif), 'f', 'n', -0.9, 0.9, {.vnf = _Z_sincospif_wrap}},
{MATH_NAME_STRING (_ZGVnN2vl8l8_sincospi), 'd', 'n', -0.9, 0.9, {.vnd = _Z_sincospi_wrap}},
{MATH_NAME_STRING (_ZGVnN4v_cexpipif), 'f', 'n', -0.9, 0.9, {.vnf = _Z_cexpipif_wrap}},
{MATH_NAME_STRING (_ZGVnN2v_cexpipi), 'd', 'n', 0.9, 0.9, {.vnd = _Z_cexpipi_wrap}},
{MATH_NAME_STRING (_ZGVnN4v_sincospif_stret), 'f', 'n', -0.9, 0.9, {.vnf = _Z_sincospif_stret_wrap}},
{MATH_NAME_STRING (_ZGVnN2v_sincospi_stret), 'd', 'n', -0.9, 0.9, {.vnd = _Z_sincospi_stret_wrap}},
#endif

#if WANT_SVE_TESTS
# if WANT_FP16_TESTS
SVH (_ZGVsMxv_expf16_1u, -9.9, 9.9)
# endif
{ "_ZGVsMxvv_atan2f", 'f', 's', -10.0, 10.0, { .svf = _Z_sv_atan2f_wrap } },
{ "_ZGVsMxvv_atan2", 'd', 's', -10.0, 10.0, { .svd = _Z_sv_atan2_wrap } },
{ "_ZGVsMxvv_atan2pif", 'f', 's', -10.0, 10.0, { .svf = _Z_sv_atan2pif_wrap } },
{ "_ZGVsMxvv_atan2pi", 'd', 's', -10.0, 10.0, { .svd = _Z_sv_atan2pi_wrap } },
{ "_ZGVsMxvv_hypotf", 'f', 's', -10.0, 10.0, { .svf = _Z_sv_hypotf_wrap } },
{ "_ZGVsMxvv_hypot", 'd', 's', -10.0, 10.0, { .svd = _Z_sv_hypot_wrap } },
{"_ZGVsMxvv_powf",   'f', 's', -10.0, 10.0, {.svf = xy_Z_sv_powf}},
{"x_ZGVsMxvv_powf",  'f', 's', -10.0, 10.0, {.svf = x_Z_sv_powf}},
{"y_ZGVsMxvv_powf",  'f', 's', -10.0, 10.0, {.svf = y_Z_sv_powf}},
{"_ZGVsMxvv_pow",    'd', 's', -10.0, 10.0, {.svd = xy_Z_sv_pow}},
{"x_ZGVsMxvv_pow",   'd', 's', -10.0, 10.0, {.svd = x_Z_sv_pow}},
{"y_ZGVsMxvv_pow",   'd', 's', -10.0, 10.0, {.svd = y_Z_sv_pow}},
{"_ZGVsMxvl4_modff", 'f', 's', -10.0, 10.0, {.svf = _Z_sv_modff_wrap}},
{"_ZGVsMxvl8_modf",  'd', 's', -10.0, 10.0, {.svd = _Z_sv_modf_wrap}},
{"_ZGVsMxv_modff_stret", 'f', 's', -10.0, 10.0, {.svf = _Z_sv_modff_stret_wrap}},
{"_ZGVsMxv_modf_stret", 'd', 's', -10.0, 10.0, {.svd = _Z_sv_modf_stret_wrap}},
{"_ZGVsMxvl4l4_sincosf", 'f', 's', -3.1, 3.1, {.svf = _Z_sv_sincosf_wrap}},
{"_ZGVsMxvl8l8_sincos", 'd', 's', -3.1, 3.1, {.svd = _Z_sv_sincos_wrap}},
{"_ZGVsMxv_cexpif", 'f', 's', -3.1, 3.1, {.svf = _Z_sv_cexpif_wrap}},
{"_ZGVsMxv_cexpi", 'd', 's', -3.1, 3.1, {.svd = _Z_sv_cexpi_wrap}},
{"_ZGVsMxv_sincosf_stret", 'f', 's', -3.1, 3.1, {.svf = _Z_sv_sincosf_stret_wrap}},
{"_ZGVsMxv_sincos_stret", 'd', 's', -3.1, 3.1, {.svd = _Z_sv_sincos_stret_wrap}},
SVF (_ZGVsMxv_acospif, -0.9, 0.9)
SVD (_ZGVsMxv_acospi, -0.9, 0.9)
SVF (_ZGVsMxv_asinpif, -0.9, 0.9)
SVD (_ZGVsMxv_asinpi, -0.9, 0.9)
SVF (_ZGVsMxv_atanpif, -0.9, 0.9)
SVD (_ZGVsMxv_atanpi, -0.9, 0.9)
SVF (_ZGVsMxv_cospif, -0.9, 0.9)
SVD (_ZGVsMxv_cospi, -0.9, 0.9)
SVF (_ZGVsMxv_exp10m1f, -10.0, 10.0)
SVD (_ZGVsMxv_exp10m1, -10.0, 10.0)
SVF (_ZGVsMxv_exp2m1f, -10.0, 10.0)
SVD (_ZGVsMxv_exp2m1, -10.0, 10.0)
SVD (_ZGVsMxv_log10p1, -0.9, 10.0)
SVF (_ZGVsMxv_log10p1f, -0.9, 10.0)
SVF (_ZGVsMxv_log2p1f, -0.9, 10.0)
SVD (_ZGVsMxv_log2p1, -0.9, 10.0)
SVF (_ZGVsMxv_rsqrtf, 0.0, 10)
SVD (_ZGVsMxv_rsqrt, 0.0, 10)
SVF (_ZGVsMxv_sinpif, -0.9, 0.9)
SVD (_ZGVsMxv_sinpi, -0.9, 0.9)
SVF (_ZGVsMxv_tanpif, -0.9, 0.9)
SVD (_ZGVsMxv_tanpi, -0.9, 0.9)
{"x_ZGVsMxvv_powrf",    'f', 's', -10.0, 10.0, {.svf = x_Z_sv_powrf}},
{"y_ZGVsMxvv_powrf",    'f', 's', -10.0, 10.0, {.svf = y_Z_sv_powrf}},
{"_ZGVsMxvv_powrf",    'f', 's', -10.0, 10.0, {.svf = xy_Z_sv_powrf}},
{"x_ZGVsMxvv_powr",     'd', 's', -10.0, 10.0, {.svd = x_Z_sv_powr}},
{"y_ZGVsMxvv_powr",     'd', 's', -10.0, 10.0, {.svd = y_Z_sv_powr}},
{"_ZGVsMxvv_powr",     'd', 's', -10.0, 10.0, {.svd = xy_Z_sv_powr}},
{"_ZGVsMxvl4l4_sincospif", 'f', 's', -0.9, 0.9, {.svf = _Z_sv_sincospif_wrap}},
{"_ZGVsMxvl8l8_sincospi", 'd', 's', -0.9, 0.9, {.svd = _Z_sv_sincospi_wrap}},
{"_ZGVsMxv_cexpipif", 'f', 's', -0.9, 0.9, {.svf = _Z_sv_cexpipif_wrap}},
{"_ZGVsMxv_cexpipi", 'd', 's', -0.9, 0.9, {.svd = _Z_sv_cexpipi_wrap}},
{"_ZGVsMxv_sincospif_stret", 'f', 's', -0.9, 0.9, {.svf = _Z_sv_sincospif_stret_wrap}},
{"_ZGVsMxv_sincospi_stret", 'd', 's', -0.9, 0.9, {.svd = _Z_sv_sincospi_stret_wrap}},
SVF (arm_math_sve_fast_cosf, -3.1, 3.1)
SVF (arm_math_sve_fast_sinf, -3.1, 3.1)
{"arm_math_sve_fast_powf",  'f', 's',  0.01, 11.1, {.svf = xy_Z_sv_fast_powf}},
{"xarm_math_sve_fast_powf", 'f', 's',  0.01, 11.1, {.svf = x_Z_sv_fast_powf}},
{"yarm_math_sve_fast_powf", 'f', 's', -10.0, 10.0, {.svf = y_Z_sv_fast_powf}},
{"_ZGVsMxvv_powi",   'f', 's', -10.0, 10.0, {.svf = _Z_sv_powi_wrap}},
{"_ZGVsMxvv_powk",   'd', 's', -10.0, 10.0, {.svd = _Z_sv_powk_wrap}},
SVF (arm_math_sve_fast_expf, -9.9, 9.9)
#endif
/* clang-format on */

#define _ZSF1(fun, a, b) F (fun##f, a, b)
#define _ZSD1(f, a, b) D (f, a, b)

#define _ZVH1(fun, a, b) VNH (_ZGVnN8v_##fun##f16, a, b)
#define _ZVF1(fun, a, b) VNF (_ZGVnN4v_##fun##f, a, b)
#define _ZVD1(f, a, b) VND (_ZGVnN2v_##f, a, b)

#define _ZSVH1(fun, a, b) SVH (_ZGVsMxv_##fun##f16, a, b)
#define _ZSVF1(fun, a, b) SVF (_ZGVsMxv_##fun##f, a, b)
#define _ZSVD1(f, a, b) SVD (_ZGVsMxv_##f, a, b)

/* No auto-generated wrappers for binary functions - they have be
   manually defined in mathbench_wrappers.h. We have to define silent
   macros for them anyway as they will be emitted by TEST_SIG.  */
#define _ZSF2(...)
#define _ZSD2(...)
#define _ZVH2(...)
#define _ZVF2(...)
#define _ZVD2(...)
#define _ZSVH2(...)
#define _ZSVF2(...)
#define _ZSVD2(...)

#include "test/mathbench_funcs_gen.h"
