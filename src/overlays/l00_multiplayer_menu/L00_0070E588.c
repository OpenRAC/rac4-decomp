#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    char s[0x16];
} Name;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    Name f1B;
    char pad[0x185 - 0x16];
} Type2;

extern s32 func_L00_00709AC8(void *);

extern Type1 D_003B1738[];
extern s32 D_003F41D0[];
extern Name D_004B78F0;
extern u8 D_003F40B8[];
extern s32 D_003F41B8[];
extern u8 D_002233B8;
s32 D_00220B04[1] = {4};
u8 D_00220B0A = 0;
s32 D_00220B0C = -1;
u8 D_00220B14 = 0;
u8 D_00220B15 = 0;
s32 D_00220B18 = 0;
s32 D_00220B1C = -1;
s32 D_00220B20 = -1;
s32 D_00220B24 = -1;
u8 D_00220B28 = 0;

static __inline__ void reset_slot(Type1 *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->f10 = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = D_00220B04[0];
}

static __inline__ void reset_state(void) {
    s32 i;
    s32 none;

    reset_slot(&D_003B1738[0]);
    none = -1;
    D_003F40B8[0] = 0;
    D_00220B0A = 0;
    for (i = 4; i >= 0; i--) {
        D_003F41B8[i] = none;
    }
    D_00220B14 = 0;
    D_00220B15 = 0;
    D_00220B18 = 0;
    D_00220B1C = -1;
    D_00220B20 = -1;
    D_00220B24 = -1;
    D_00220B0C = -1;
    D_00220B28 = 0;
    D_002233B8 = 0;
}

/* Sends a message for each active slot after the first, then resets all state. */
s32 func_L00_0070E588(void) {
    Type2 rec;
    Type1 *p;
    s32 result = 1;
    s32 i;

    i = 1;
    do {
        p = &D_003B1738[i];
        if (p->f0 != -1) {
            rec.f0 = D_003F41D0[7];
            rec.f4 = 1;
            rec.f8 = p->f0;
            rec.f1B = D_004B78F0;
            if (func_L00_00709AC8(&rec) != 0) {
                reset_slot(p);
            } else {
                result = 0;
            }
        }
        i++;
    } while (i < 5);

    reset_state();
    return result;
}
