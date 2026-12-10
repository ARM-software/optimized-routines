/*
 * Calling-convention policy shared by AOR definitions and declarations.
 *
 * Copyright (c) 2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#ifndef MATH_ATTRIBUTES_H
#define MATH_ATTRIBUTES_H

/* Linux uses the vector PCS. Other targets use the default PCS.  */
#if defined __linux__
# define VPCS_ATTR __attribute__ ((aarch64_vector_pcs))
#else
# define VPCS_ATTR
#endif

#endif
