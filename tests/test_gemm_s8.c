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

#include <stdio.h>

#include "kernels.h"

int main(void)
{
    /* 2x3 times 3x2 */
    const int8_t a[6] = {1, 2, 3, 4, 5, 6};
    const int8_t b[6] = {7, 8, 9, 10, 11, 12};
    const int32_t expect[4] = {58, 64, 139, 154};
    int32_t c[4] = {0};

    gemm_s8(2, 2, 3, a, b, c);
    for (int i = 0; i < 4; i++) {
        if (c[i] != expect[i]) {
            printf("gemm_s8: FAIL at %d (got %d, want %d)\n", i, c[i], expect[i]);
            return 1;
        }
    }
    printf("gemm_s8: PASS\n");
    return 0;
}
