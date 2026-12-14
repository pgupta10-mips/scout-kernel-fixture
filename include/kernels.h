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

#ifndef KERNEL_FIXTURE_KERNELS_H
#define KERNEL_FIXTURE_KERNELS_H

#include <stddef.h>
#include <stdint.h>

/* Returns sum of x[i] * y[i] for i in [0, n). */
float dot_f32(size_t n, const float *x, const float *y);

/* dst[i] = saturate(a[i] + b[i]) for i in [0, n). */
void add_s8(size_t n, const int8_t *a, const int8_t *b, int8_t *dst);

/* C[m x n] (int32) = A[m x k] (int8) * B[k x n] (int8), row-major, no bias. */
void gemm_s8(size_t m, size_t n, size_t k,
             const int8_t *a, const int8_t *b, int32_t *c);

#endif
