/*
 *  -----------------------------------------------------
 *        __  __  _____  _____    _____
 *       |  \/  ||_   _||  __ \  / ____|
 *       | \  / |  | |  | |__) || (___
 *       | |\/| |  | |  |  ___/  \___ \
 *       | |  | | _| |_ | |      ____) |
 *       |_|  |_||_____||_|     |_____/
 *   -----------------------------------------------------
 *   Copyright (c) 2026, MIPS All rights reserved.
 *   SPDX-License-Identifier: GPL-3.0-or-later
 *  -----------------------------------------------------
 */

/* Saturating INT8 add. Built for SVE2. */
#include <arm_sve.h>

#include "kernels.h"

#ifdef __ARM_FEATURE_SVE2
#define HAVE_SVE2 1
#else
#define HAVE_SVE2 0
#endif

void add_s8(size_t n, const int8_t *a, const int8_t *b, int8_t *dst)
{
    for (size_t i = 0; i < n; i += svcntb()) {
        svbool_t pg = svwhilelt_b8((uint64_t)i, (uint64_t)n);
        svint8_t va = svld1_s8(pg, a + i);
        svint8_t vb = svld1_s8(pg, b + i);
        svst1_s8(pg, dst + i, svqadd_s8(va, vb));
    }
    (void)HAVE_SVE2;
}
