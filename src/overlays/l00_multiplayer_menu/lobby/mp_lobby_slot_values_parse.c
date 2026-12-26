#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    u8 pad[0x1C];
} LobbySlot;

extern s32 libc_sscanf(void *p, const char *fmt, ...);
extern void mp_lobby_host_time_stamp(void);
extern const char mp_lobby_id_prefix_format_l00[];
extern LobbySlot mp_lobby_slots_l00[];
extern s32 mp_lobby_slot_values_l00[];

/* Reads up to five numbers, 9 characters apart from offset 0x1B of the message, into each lobby
   slot and `mp_lobby_slot_values`, stamps the host time, and returns 2. */
s32 mp_lobby_slot_values_parse(s32 unused, u8 *message) {
    s32 var_s1;
    s32 var_s4;
    s32 buf;
    s32 offset = 0;

    var_s1 = 0;
    var_s4 = 1;
    mp_lobby_host_time_stamp();
    for (; var_s4 != 0 && var_s1 < 5; var_s1++) {
        if (libc_sscanf(message + 0x1B + offset, mp_lobby_id_prefix_format_l00, &buf) == 1) {
            offset += 9;
            mp_lobby_slots_l00[var_s1].fC = buf;
            mp_lobby_slot_values_l00[var_s1] = buf;
        } else {
            var_s4 = 0;
        }
    }
    return 2;
}
