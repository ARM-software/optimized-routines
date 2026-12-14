/*
 * strcmp - compare two strings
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
#define result		x0

#define zdata1		z0		/* Data pointed by src1+offset.  */
#define zdata2		z1		/* Data pointed by src2+offset.  */
#define eorv		z2		/* Null if z0 = z1.  */
#define zdata1cpy	z3		/* Copy used to save zdata1.  */

#define pall		p0		/* True.  */

#define pgoffset1	x2		/* Src1 page offset.  */
#define pgoffset2	x3		/* Src2 page offset.  */
#define largeroffset	x4		/* Max between page offsets.  */
#define maxoffset	x5		/* Size of a page - VL.  */
#define distpage	x6		/* Distance to the next page.  */
#define offset		x7		/* Offset used to read the data.  */
#define range		x8		/* Allowed range for the offset.  */
#define absoffsetpage	x9		/* New page offset.  */
#define offsetneg	x10		/* Shift for the last bytes.  */

ENTRY (__strcmp_aarch64_sve2)
	ptrue   pall.b
	mov     maxoffset, 0x1000
	decb	maxoffset, all

	and     pgoffset1, src1, 0xfff		/* Get page alignment.  */
	and     pgoffset2, src2, 0xfff
	cmp     pgoffset1, pgoffset2		/* Closest to the page.  */
	csel    largeroffset, pgoffset1, pgoffset2, hi
	cmp     largeroffset, maxoffset		/* Page cross check.  */
	b.hi    L(pagecross_1st_vect)

	ldbsve  zdata1, [src1]
	ldbsve  zdata2, [src2]
	cmpne   p2.b, pall/z, zdata1.b, zdata2.b	/* Compare strings.  */
	b.any   L(first_mismatch)
	cmpeq   p2.b, pall/z, zdata1.b, 0	/* Search for zero.  */
	b.any	L(equality)

	sub	range, maxoffset, largeroffset	/* Range is positive.  */
	mov	offset, 0
	incb    offset, all			/* VL bytes were processed.  */
	cmp     offset, range			/* Check range.  */
	b.hi    L(check_pagecross)

	.p2align 4
L(loop):
	ld1b	{zdata1.b}, pall/z, [src1, offset]
	ld1b	{zdata2.b}, pall/z, [src2, offset]

	incb    offset, all			/* Increment offset by VL.  */

	eor	eorv.d, zdata1.d, zdata2.d	/* Zero if equal.  */
	movprfx	zdata1cpy, zdata1		/* Copy for the comparison.  */
	umin	zdata1cpy.b, zdata1cpy.b, 1	/* Zero if a byte is null.  */
	cmphs	p2.b, pall/z, eorv.b, zdata1cpy.b	/* Check both.  */
	b.any	L(mismatch_or_null)
						/* Range is positive.  */
	cmp     offset, range			/* Valid offset?  */
	b.ls    L(loop)
L(check_pagecross):
	add	absoffsetpage, offset, largeroffset	/* Page offset.  */
	cmp	absoffsetpage, 0x1000			/* At the boundary?  */
	b.eq	L(update_offset)			/* Shortcut.  */
L(pagecross):
	sub	offsetneg, range, offset		/* Last valid data.  */
	add	offset, offset, offsetneg		/* New offset.  */
	ld1b    {zdata1.b}, pall/z, [src1, offset]	/* Read valid data.  */
	ld1b    {zdata2.b}, pall/z, [src2, offset]

	incb	offset, all

	eor	eorv.d, zdata1.d, zdata2.d
	movprfx	zdata1cpy, zdata1
	umin	zdata1cpy.b, zdata1cpy.b, 1
	cmphs	p2.b, pall/z, eorv.b, zdata1cpy.b
	b.any	L(mismatch_or_null)

L(update_offset):
	add	src1, src1, offset
	add	src2, src2, offset
	orr	largeroffset, src1, src2
	and	largeroffset, largeroffset, 0xfff

	mov	offset, 0
	sub	range, maxoffset, largeroffset	/* range could be negative.  */
	cmp     largeroffset, maxoffset		/* Page cross check.  */
	b.ls    L(loop)				/* Likely no page cross.  */

	.p2align 4					/* Use 1st code.  */
L(pagecross_1st_vect):
	mov	x11, 0x1000
	whilelo	p1.b, largeroffset, x11		/* From offset to 0x1000.  */
	ld1b    {zdata1.b}, p1/z, [src1]
	ld1b    {zdata2.b}, p1/z, [src2]

	sub	distpage, x11, largeroffset	/* Avoid incp.  */

	eor	eorv.d, zdata1.d, zdata2.d
	movprfx	zdata1cpy, zdata1
	umin	zdata1cpy.b, zdata1cpy.b, 1
	cmphs	p2.b, p1/z, eorv.b, zdata1cpy.b
	b.any	L(mismatch_or_null)

	add	src1, src1, distpage		/* Update src1.  */
	add	src2, src2, distpage
	orr	largeroffset, src1, src2	/* One is aligned.  */
	and	largeroffset, largeroffset, 0xfff
	cmp     largeroffset, maxoffset		/* Page cross check.  */
	b.hi    L(pagecross_1st_vect)
	mov	offset, 0
	sub	range, maxoffset, largeroffset
	b       L(loop)

	.p2align 4
L(first_mismatch):
	brkb    p3.b, pall/z, p2.b	/* Mask invalid bytes.  */
	cmpeq	p5.b, p3/z, zdata1.b, 0
	b.any	L(equality)
	cmplo   p6.b, p2/z, zdata1.b, zdata2.b
	cneg	result, maxoffset, first	/* maxoffset is positive.  */
	ret

	.p2align 4
L(mismatch_or_null):
	cmpeq	p3.b, p2/z, zdata1.b, zdata2.b
	b.first	L(equality)
	cmplo   p6.b, p2/z, zdata1.b, zdata2.b
	cneg	result, maxoffset, first
	ret

	.p2align 4
L(equality):
	mov	result, 0
	ret

END (__strcmp_aarch64_sve2)
