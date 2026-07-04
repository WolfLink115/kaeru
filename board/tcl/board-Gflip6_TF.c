//
// SPDX-FileCopyrightText: 2026 WolfLink115 <wolflink747@gmail.com>
// SPDX-License-Identifier: AGPL-3.0-or-later
//

#include <board_ops.h>

#define DPAD_CENTER 28
#define VOLUME_UP 115
#define VOLUME_DOWN 114

void board_early_init(void) {
    printf("Entering early init for TCL Flip 2\n");
}

void board_late_init(void) {
    printf("Entering late init for TCL Flip 2\n");

    uint32_t addr = 0;

    // Disables the dm-verity corruption warning shown during boot when
    // the device is unlocked. Without this patch, the user gets a scary
    // "Your device is corrupt" screen that waits for a power button
    // press and powers off after 5 seconds if ignored.
    addr = SEARCH_PATTERN(LK_START, LK_END, 0x2802, 0xD000, 0x4770, 0xB510);
    if (addr) {
        printf("Found dm_verity_corruption at 0x%08X\n", addr);
        FORCE_RETURN(addr, 0);
    }

/*     // Map the DPAD Center key to Preloader Mode since the Stock Bootloader
    // doesn't support it.
    if (mtk_detect_key(DPAD_CENTER)) {
        video_printf("DPAD Center key pressed...");
        set_bootmode(BOOTMODE_PRELOADER);
        show_bootmode(BOOTMODE_PRELOADER);
    }
*/

    // Map the Volume Up key to Recovery Mode since the Stock Bootloader
    // doesn't support it.'
    if (mtk_detect_key(VOLUME_UP)) {
        video_printf("Volume Up key pressed...");
        set_bootmode(BOOTMODE_RECOVERY);
        show_bootmode(BOOTMODE_RECOVERY);
    }

    // Map the Volume Down key to Fastboot Mode since the Stock Bootloader
    // doesn't support it.
    if (mtk_detect_key(VOLUME_DOWN)) {
        video_printf("Volume Down key pressed...");
        set_bootmode(BOOTMODE_FASTBOOT);
        show_bootmode(BOOTMODE_FASTBOOT);
    }
}
