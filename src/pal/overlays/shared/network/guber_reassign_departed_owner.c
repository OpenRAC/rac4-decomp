#include "common.h"
#include "pal/profile_001721E0.h"
#include "pal/handle_pool.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Type2 {
    u8 pad0[0x2F28];
    s32 *f2F28;
} Type2;

typedef struct GuberRecord {
    u32 f0;
    s32 f4;
    u8 pad8[0x2C - 8];
    u8 f2C;
    u8 pad2D[0x34 - 0x2D];
    s32 f34;
    u8 pad38[0x44 - 0x38];
    s32 f44;
    s32 f48;
    s32 f4C;
    u8 f50;
    u8 f51;
    u8 pad52[2];
} GuberRecord;

extern Type2 *hero_by_player_ntsc[];
extern GuberRecord D_0035D0E8[];
extern s32 D_002207B8;
extern HandleEntry *guber_pool_release(u32 *handle);
extern void guber_type7_send_grant(s32 *a0, s32 a1, u8 a2, u8 a3);

// picks another slot id than arg1 from `hero_by_player_ntsc`, then resets or forwards the D_0035D0E8 entries on arg1
void guber_reassign_departed_owner(s32 arg0, s32 arg1) {
    GuberRecord *p;
    Type2 *obj;
    s32 i;
    s32 next;

    next = -1;
    D_002207B8 = online_session_state_pal.region20.words.f218;
    for (i = arg0 + 1; i < 10; i++) {
        obj = hero_by_player_ntsc[i];
        if (obj != NULL) {
            if (*obj->f2F28 != arg1) {
                next = *obj->f2F28;
            }
        }
    }
    if (next == -1) {
        for (i = 0; i < arg0; i++) {
            obj = hero_by_player_ntsc[i];
            if (obj != NULL) {
                if (*obj->f2F28 != arg1) {
                    next = *obj->f2F28;
                }
            }
        }
    }
    for (i = 0; i < 0x200; i++) {
        p = &D_0035D0E8[i];
        if (p->f2C != 0) {
            if (p->f44 == arg1) {
                if (p->f34 == online_session_state_pal.f10) {
                    guber_pool_release(&p->f0);
                }
                p->f4 = -1;
                p->f34 = -1;
                p->f48 = -1;
                p->f4C = -1;
                p->f50 = 0;
                p->f51 = 1;
                p->f44 = next;
            } else if (p->f44 == online_session_state_pal.f10) {
                if (p->f4C == arg1) {
                    guber_type7_send_grant((s32 *)&p->f0, p->f48, p->f51, online_session_state_pal.f10);
                    p->f4C = -1;
                    p->f51++;
                } else if (p->f48 == arg1) {
                    p->f4 = -1;
                    p->f34 = -1;
                    p->f48 = -1;
                    p->f4C = -1;
                }
            }
        }
    }
}
