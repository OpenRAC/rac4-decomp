#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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
extern Profile_1721E0 online_session_state_pal;
s32 mp_lobby_id = 0;
s32 mp_lobby_channel_id = 0;

void mp_lobby_slots_save(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        online_session_state_pal.f1FC[i] = mp_lobby_slots[i].f0;
    }
    online_session_state_pal.f214 = mp_lobby_id;
    online_session_state_pal.f210 = mp_lobby_channel_id;
}
