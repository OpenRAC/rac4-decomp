#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad[0x1C];
} LobbySlot;

extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern void mp_lobby_host_time_stamp(void);
extern const char D_L00_00220C20[];
extern LobbySlot D_L00_003B1738[];
extern s32 mp_lobby_slot_values_l00[];

s32 mp_lobby_slot_values_parse(s32 unused, u8 *message) {
    s32 var_s1;
    s32 var_s4;
    s32 buf;
    s32 offset = 0;

    var_s1 = 0;
    var_s4 = 1;
    mp_lobby_host_time_stamp();
    for (; var_s4 != 0 && var_s1 < 5; var_s1++) {
        if (libc_sscanf(message + 0x1B + offset, D_L00_00220C20, &buf) == 1) {
            offset += 9;
            D_L00_003B1738[var_s1].fC = buf;
            mp_lobby_slot_values_l00[var_s1] = buf;
        } else {
            var_s4 = 0;
        }
    }
    return 2;
}
