/* memcmp - compare memory
 *
 * Copyright (c) 2026, Arm Limited.
 * SPDX-License-Identifier: MIT OR Apache-2.0 WITH LLVM-exception
 */

#include "asmdefs.h"

.arch armv8-a+sve

/* Assumptions:
 *
 * ARMv8-a, AArch64
 * SVE Available.
 */

#define src1		x0
#define src2		x1
#define limit		x2
#define result		w0

#define tmp		x6
#define src1end		x7		/* Ptr on the last byte. */
#define src2end		x8		/* Ptr on the last byte. */

#define vlength		x9
#define wvlength	w9

#define zdata1		z0		/* Data pointed by src1. */
#define zdata2		z1		/* Data pointed by src2. */
#define zdata3		z2		/* Data pointed by src1 + 1VL. */
#define zdata4		z3		/* Data pointed by src2 + 1VL. */

#define eorv1		z4		/* EOR with zdata1 and zdata2. */
#define eorv2		z5		/* EOR with zdata3 and zdata4. */

#define pall		p0

ENTRY (__memcmp_aarch64_sve2)
	cntb	vlength
	cmp	limit, vlength
	b.lo	L(less_vl)

	ptrue	pall.b
	ldbsve	zdata1, [src1]
	ldbsve	zdata2, [src2]
	mov	x15, vlength, lsl 1
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b
	b.any	L(check_difference)	/* Check greater or lower. */
	cmp	limit, x15
	b.ls	L(last_bytes)		/* < vl bytes? */

	ldbsve	zdata1, [src1, 1, mul vl]
	ldbsve	zdata2, [src2, 1, mul vl]
	mov	x14, vlength, lsl 2
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b
	b.any	L(check_difference)
	cmp	limit, x14
	b.ls	L(end_loop_2vl)		/* Less than vl bytes. */
	/* Align src2 to VL, adjust src1 and limit. */
	and	tmp, src2, 15
	decb	tmp, all, mul #2	/* 2VL processed until now. */
	sub	src2, src2, tmp		/* Align src2. */
	add	limit, limit, tmp	/* Adjust limit. */
	sub	src1, src1, tmp		/* Adjust src1. */
	cmp	limit, x14		/* Limit>4vl? */
	b.ls	L(end_loop)

	.p2align 4
L(loop):
	ldbsve	zdata1, [src1]
	ldbsve	zdata2, [src2]
	ldbsve	zdata3, [src1, 1, mul vl]
	eor	eorv1.d,  zdata1.d, zdata2.d	/* 0 if equal. */
	ldbsve	zdata4, [src2, 1, mul vl]
	sub	limit, limit, x14
	eor	eorv2.d,  zdata3.d, zdata4.d
	umax	eorv1.b, pall/m, eorv1.b, eorv2.b	/* Search non-zero. */
	cmpne	p1.b, pall/z, eorv1.b, 0	/* Check difference. */
	b.any	L(find_vect_not_equal)

	ldbsve	zdata1, [src1, 2, mul vl]
	ldbsve	zdata2, [src2, 2, mul vl]
	ldbsve	zdata3, [src1, 3, mul vl]
	eor	eorv1.d,  zdata1.d, zdata2.d
	ldbsve	zdata4, [src2, 3, mul vl]
	add	src1, src1, x14
	eor	eorv2.d,  zdata3.d, zdata4.d
	umax	eorv1.b, pall/m, eorv1.b, eorv2.b
	cmpne	p1.b, pall/z, eorv1.b, 0
	b.any	L(find_vect_not_equal)
	add	src2, src2, x14
	cmp	limit, x14		/* Limit>4vl? */
	b.hs	L(loop)

	.p2align 4
L(end_loop):				/* Process the remaining bytes. */
	cmp	limit, vlength
	b.ls	L(last_bytes)		/* Is there at least VL bytes? */
L(end_loop2):
        ldbsve  zdata1, [src1]
        ldbsve  zdata2, [src2]
	cmpne   p2.b, pall/z, zdata1.b, zdata2.b
        b.any   L(check_difference)

        cmp     limit, x15
        b.ls    L(last_bytes)

        ldbsve  zdata1, [src1, 1, mul vl]
        ldbsve  zdata2, [src2, 1, mul vl]
        add     src1, src1, x15
        add     src2, src2, x15
	cmpne   p2.b, pall/z, zdata1.b, zdata2.b
        sub     limit, limit, x15
        b.any   L(check_difference)

        cmp     limit, vlength
        b.hs    L(end_loop2)

	.p2align 4
L(last_bytes):
	add	src1end, src1, limit	/* Compute last ptr. */
	add	src2end, src2, limit	/* Compute last ptr. */
	ldbsve	zdata1, [src1end, -1, mul vl]	/* Last bytes. */
	ldbsve	zdata2, [src2end, -1, mul vl]	/* Last bytes. */
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b
	b.any	L(check_difference)
L(return_zero):
	mov	result, 0
	ret

	.p2align 4
L(find_vect_not_equal):
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b	/* 1st equal? */
	b.any	L(check_difference)
	cmplo	p4.b, p1/z, zdata3.b, zdata4.b	/* Check 2nd vector. */
	cneg	result, wvlength, first
	ret

	.p2align 4
L(check_difference):
	cmplo	p4.b, p2/z, zdata1.b, zdata2.b
	cneg	result, wvlength, first
	ret

	.p2align 6
L(less_vl):
	whilelo	p2.b, xzr, limit		/* Mask unvalid bytes. */
	ld1b	zdata1.b, p2/z, [src1]
	ld1b	zdata2.b, p2/z, [src2]
	cmpne	p1.b, p2/z, zdata1.b, zdata2.b
	b.none	L(return_zero)
	cmplo	p4.b, p1/z, zdata1.b, zdata2.b
	cneg	result, wvlength, first
	ret

L(end_loop_2vl):
	sub	tmp, limit, x15
	cmp	tmp, vlength
	b.ls	L(last_bytes)		/* Is there at least VL bytes? */

	ldbsve	zdata1, [src1, 2, mul vl]
	ldbsve	zdata2, [src2, 2, mul vl]
	add	src1end, src1, limit	/* Compute last ptr. */
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b
	b.any	L(check_difference)
	add	src2end, src2, limit	/* Compute last ptr. */
	ldbsve	zdata1, [src1end, -1, mul vl]	/* Last bytes. */
	ldbsve	zdata2, [src2end, -1, mul vl]	/* Last bytes. */
	cmpne	p2.b, pall/z, zdata1.b, zdata2.b
	b.any	L(check_difference)
	mov	result, 0
	ret

END (__memcmp_aarch64_sve2)
