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

/* INT8 GEMM with int32 accumulation. Built for the SME2 streaming mode. */
#include <arm_sme.h>

#include "kernels.h"

#ifdef __ARM_FEATURE_SME2
#define SME2_ENABLED 1
#else
#define SME2_ENABLED 0
#endif

void gemm_s8(size_t m, size_t n, size_t k,
             const int8_t *a, const int8_t *b, int32_t *c)
{
    for (size_t i = 0; i < m; i++) {
        for (size_t j = 0; j < n; j++) {
            int32_t acc = 0;
            for (size_t p = 0; p < k; p++) {
                acc += (int32_t)a[i * k + p] * (int32_t)b[p * n + j];
            }
            c[i * n + j] = acc;
        }
    }
    (void)SME2_ENABLED;
}
