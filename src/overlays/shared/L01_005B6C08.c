#include "common.h"

extern void *func_0011A518(void *, s32, s32);
extern s32 func_L00_006005B8(void *, void *, s32, s32, s32);
typedef struct {
    u8 pad0[6];
    u8 b6;
    u8 b7;
    u8 b8;
    u8 pad9[0x47];
} Ent;
extern Ent D_3A0A50[];

/* Marks the table entries whose byte 6 equals arg1, collects them in a local list, and calls the follow-up when arg2 is set. */
s32 func_L01_005B6C08(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Ent *found[3];
    Ent *e;
    s32 i;

    func_0011A518(found, 0, 0xC);
    e = D_3A0A50;
    for (i = 0; i < 3; i++, e++) {
        if (e->b8 != 0 && arg1 == e->b6) {
            found[i] = e;
            e->b7 |= 8;
        }
    }
    if (arg2 != 0) {
        func_L00_006005B8(arg0, found, arg3, arg4, arg5);
    }
    return 1;
}
