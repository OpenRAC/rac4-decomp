#include "common.h"
#include "pal/profile_001721E0.h"
#include "pal/handle_pool.h"
#include "names/pal/game.h"

typedef struct Type2 {
    u8 pad0[0x2F28];
    s32 *f2F28;
} Type2;

typedef struct Type3 {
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
} Type3;

extern Type2 *D_00343E78[];
extern Type3 D_0035D0E8[];
extern s32 D_002207B8;
extern HandleEntry *func_005125F8(u32 *handle);
extern void guber_type7_send_grant(s32 *a0, s32 a1, u8 a2, u8 a3);

// picks another slot id than arg1 from D_00343E78, then resets or forwards the D_0035D0E8 entries on arg1
void func_L00_006F9A40(s32 arg0, s32 arg1) {
    Type3 *p;
    Type2 *obj;
    s32 i;
    s32 next;

    next = -1;
    D_002207B8 = D_001721E0.region20.words.f218;
    for (i = arg0 + 1; i < 10; i++) {
        obj = D_00343E78[i];
        if (obj != NULL) {
            if (*obj->f2F28 != arg1) {
                next = *obj->f2F28;
            }
        }
    }
    if (next == -1) {
        for (i = 0; i < arg0; i++) {
            obj = D_00343E78[i];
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
                if (p->f34 == D_001721E0.f10) {
                    func_005125F8(&p->f0);
                }
                p->f4 = -1;
                p->f34 = -1;
                p->f48 = -1;
                p->f4C = -1;
                p->f50 = 0;
                p->f51 = 1;
                p->f44 = next;
            } else if (p->f44 == D_001721E0.f10) {
                if (p->f4C == arg1) {
                    guber_type7_send_grant((s32 *)&p->f0, p->f48, p->f51, D_001721E0.f10);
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
