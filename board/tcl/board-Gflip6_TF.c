// SPDX-FileCopyrightText: 2026 WolfLink115 <wolflink747@gmail.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
#include <board_ops.h>

#define VOLUME_UP 17
#define VOLUME_DOWN 0

void board_early_init(void)
{
    printf("TCL Flip 2: board early init\n");
}

/* Keep ordinary stock fastboot behavior. No new generic OEM commands. */
void common_early_init(void)
{
    printf("TCL Flip 2: diagnostic board support only\n");
}

void board_late_init(void)
{
    bootmode_t mode = get_bootmode();
    bool up = mtk_detect_key(VOLUME_UP);
    bool down = mtk_detect_key(VOLUME_DOWN);

    /* Do not overwrite a mode already selected by stock firmware. */
    if (mode != BOOTMODE_NORMAL) {
        printf("TCL Flip 2: preserving existing boot mode\n");
        return;
    }
    if (up == down) {
        if (up)
            printf("TCL Flip 2: ambiguous keys; preserving normal boot\n");
        return;
    }

    mode = up ? BOOTMODE_RECOVERY : BOOTMODE_FASTBOOT;
    set_bootmode(mode);
    show_bootmode(mode);
}
