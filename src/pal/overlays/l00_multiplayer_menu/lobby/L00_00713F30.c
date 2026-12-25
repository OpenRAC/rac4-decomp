#include "common.h"
#include "names/pal/level_00.h"

typedef struct {
    s32 f0;
    u8 _p4[0x28];
} Entry_3B1738;

typedef struct {
    u8 _p0[0x1FC];
    s32 f1FC[5];
    s32 f210;
    s32 f214;
} Profile_1721E0;

extern Entry_3B1738 mp_lobby_slots[];
extern Profile_1721E0 D_001721E0;
s32 mp_lobby_id = 0;
s32 mp_lobby_channel_id = 0;

void func_L00_00713F30(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_001721E0.f1FC[i] = mp_lobby_slots[i].f0;
    }
    D_001721E0.f214 = mp_lobby_id;
    D_001721E0.f210 = mp_lobby_channel_id;
}
