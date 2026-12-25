#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    u8 pad[0x28];
} Type1;

extern Type1 mp_lobby_slots[];
extern s32 D_172160[];
s32 mp_lobby_id = 0;
s32 mp_lobby_channel_id = 0;

// Copies five words from `mp_lobby_slots` at a 0x2C-byte stride into D_172160 + 0x1FC,
// then sets the last two words from `mp_lobby_id` and `mp_lobby_channel_id`.
void func_L00_00710110(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_172160[127 + i] = mp_lobby_slots[i].f0;
    }
    D_172160[133] = mp_lobby_id;
    D_172160[132] = mp_lobby_channel_id;
}
