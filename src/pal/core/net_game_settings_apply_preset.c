/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct Type5 {
    s8 b[0x3C];
    s32 f3C;
} Type5;

extern Type5 net_game_settings_short;
extern void net_settings_restore(void);

void net_game_settings_apply_preset(s32 mode) {
    net_settings_restore();
    switch (mode) {
    case 0:
        net_game_settings_short.b[0x2F] = 1;
        net_game_settings_short.b[0x25] = 0;
        net_game_settings_short.b[0xB] = 0;
        net_game_settings_short.b[0x9] = 1;
        net_game_settings_short.b[0xF] = 1;
        net_game_settings_short.b[0x10] = 1;
        net_game_settings_short.b[0x8] = 0;
        net_game_settings_short.b[0x19] = 0;
        net_game_settings_short.b[0x1A] = 0;
        net_game_settings_short.b[0x1D] = 0;
        break;
    case 1:
        net_game_settings_short.b[0x25] = 2;
        net_game_settings_short.b[0x12] = 1;
        net_game_settings_short.b[0xB] = 1;
        net_game_settings_short.b[0x9] = 0;
        net_game_settings_short.b[0xF] = 0;
        net_game_settings_short.b[0x10] = 0;
        net_game_settings_short.b[0x8] = 0;
        net_game_settings_short.b[0x19] = 0;
        net_game_settings_short.b[0x1B] = 0;
        net_game_settings_short.b[0x1D] = 0;
        break;
    case 2:
        net_game_settings_short.b[0x25] = 3;
        net_game_settings_short.b[0xD] = 1;
        net_game_settings_short.b[0xB] = 0;
        net_game_settings_short.b[0x9] = 0;
        net_game_settings_short.b[0xF] = 0;
        net_game_settings_short.b[0x10] = 0;
        net_game_settings_short.b[0x8] = 0;
        net_game_settings_short.b[0xC] = 1;
        net_game_settings_short.b[0x6] = 0;
        net_game_settings_short.b[0x7] = 0;
        net_game_settings_short.b[0x1A] = 0;
        net_game_settings_short.b[0x1B] = 0;
        net_game_settings_short.b[0x1D] = 0;
        break;
    case 3:
        net_game_settings_short.b[0x25] = 3;
        net_game_settings_short.b[0x13] = 1;
        net_game_settings_short.b[0xB] = 0;
        net_game_settings_short.b[0x9] = 0;
        net_game_settings_short.b[0xF] = 0;
        net_game_settings_short.b[0x10] = 0;
        net_game_settings_short.b[0x8] = 0;
        net_game_settings_short.b[0xC] = 0;
        net_game_settings_short.b[0xD] = 1;
        net_game_settings_short.b[0x19] = 0;
        net_game_settings_short.b[0x1A] = 0;
        net_game_settings_short.b[0x1B] = 0;
        break;
    case 4:
        net_game_settings_short.b[0x18] = 10;
        net_game_settings_short.b[0x25] = 3;
        net_game_settings_short.b[0x32] = 1;
        net_game_settings_short.b[0x34] = 0;
        net_game_settings_short.b[0xB] = 0;
        net_game_settings_short.b[0x9] = 0;
        net_game_settings_short.b[0xF] = 0;
        net_game_settings_short.b[0x10] = 0;
        net_game_settings_short.b[0x8] = 0;
        net_game_settings_short.b[0x19] = 10;
        net_game_settings_short.b[0xC] = 1;
        net_game_settings_short.b[0xD] = 1;
        net_game_settings_short.b[0x6] = 0;
        net_game_settings_short.b[0x7] = 0;
        net_game_settings_short.b[0x1A] = 0;
        net_game_settings_short.b[0x1B] = 0;
        net_game_settings_short.b[0x1D] = 0;
        net_game_settings_short.b[0x22] = 0;
        break;
    }
}
