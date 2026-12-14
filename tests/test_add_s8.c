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
    const int8_t a[4] = {1, 100, -100, -128};
    const int8_t b[4] = {2, 100, -100, -1};
    const int8_t expect[4] = {3, 127, -128, -128};
    int8_t dst[4] = {0};

    add_s8(4, a, b, dst);
    for (int i = 0; i < 4; i++) {
        if (dst[i] != expect[i]) {
            printf("add_s8: FAIL at %d (got %d, want %d)\n", i, dst[i], expect[i]);
            return 1;
        }
    }
    printf("add_s8: PASS\n");
    return 0;
}
