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

/* FP32 dot product using SVE predicated loads. */
#include <arm_sve.h>

#include "kernels.h"

float dot_f32(size_t n, const float *x, const float *y)
{
    svfloat32_t acc = svdup_n_f32(0.0f);
    for (size_t i = 0; i < n; i += svcntw()) {
        svbool_t pg = svwhilelt_b32((uint64_t)i, (uint64_t)n);
        svfloat32_t vx = svld1_f32(pg, x + i);
        svfloat32_t vy = svld1_f32(pg, y + i);
        acc = svmla_f32_m(pg, acc, vx, vy);
    }
    return svaddv_f32(svptrue_b32(), acc);
}
