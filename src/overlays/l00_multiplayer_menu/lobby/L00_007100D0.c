#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    u8 pad[0x28];
} Type1;

extern Type1 mp_lobby_slots[];
extern s32 D_172160[];
extern s32 mp_lobby_id;

// Copies five words from D_172160 + 0x1FC into `mp_lobby_slots` at a 0x2C-byte stride, then stores the word at D_172160 + 0x214 into `mp_lobby_id`.
void func_L00_007100D0(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        mp_lobby_slots[i].f0 = D_172160[127 + i];
    }
    mp_lobby_id = D_172160[133];
}
