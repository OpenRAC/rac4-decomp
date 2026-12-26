#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Cfg {
    u8 pad0[0x160A];
    s16 x160A;
    s16 x160C;
    s16 x160E;
    s16 pad1610;
    s16 x1612[9];
    s16 x1624;
    s16 x1626;
    s16 x1628;
    s16 x162A;
    s16 x162C[0xC];
    s16 x1644[8];
} Cfg;

typedef struct Opts {
    s8 x0;
    s8 x1;
    s8 x2;
    s8 x3;
    u8 pad4[0x38];
    s32 x3C;
} Opts;

extern Cfg online_session_state_pal;
extern u8 *D_L00_0021E070;
extern Opts *match_rules;
extern s32 current_level;
extern s32 *hero_count_ptr;
s32 match_setup = 0;

void match_pick_frame_rate(void) {
    u8 *p = D_L00_0021E070;
    s32 a;
    s32 b;
    s32 t;
    s32 flag;
    s32 i;
    Opts *o;
    s32 g;

    a = p[0x1A8];
    t = a * online_session_state_pal.x160C;
    b = p[0x1A9];
    t += online_session_state_pal.x1644[b];
    if (b == 0) {
        t += a * online_session_state_pal.x160E;
    }
    o = match_rules;
    g = current_level;
    flag = o->x3C & 1;
    for (i = 0; i < 9; i++) {
        if (flag) {
            t += online_session_state_pal.x1612[i];
        }
    }
    if (o->x2) {
        t += online_session_state_pal.x1624;
    }
    if (o->x0) {
        t += online_session_state_pal.x1626;
    }
    if (o->x1) {
        t += online_session_state_pal.x1628;
    }
    if (o->x3) {
        t += online_session_state_pal.x162A;
    }
    if ((u32)(g - 0x29) < 0x13) {
        t += online_session_state_pal.x162C[g - 0x28];
    }
    if (online_session_state_pal.x160A < t || *hero_count_ptr >= 2) {
        match_setup = 30;
    } else {
        match_setup = 60;
    }
}
