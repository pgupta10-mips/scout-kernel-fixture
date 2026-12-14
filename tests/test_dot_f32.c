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
    const float x[5] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    const float y[5] = {5.0f, 4.0f, 3.0f, 2.0f, 1.0f};
    const float expect = 35.0f;
    float got = dot_f32(5, x, y);

    if (got != expect) {
        printf("dot_f32: FAIL (got %f, want %f)\n", got, expect);
        return 1;
    }
    printf("dot_f32: PASS\n");
    return 0;
}
