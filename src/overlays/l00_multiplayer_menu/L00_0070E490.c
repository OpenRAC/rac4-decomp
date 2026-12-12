#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    char f10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

extern char *func_0011A9EC(char *, char *);
extern Type1 D_003B1738[];
extern u8 D_003F4210[][0xF];
s32 D_00220B04[1] = {4};

static __inline__ void reset_slot(Type1 *p) {
    p->f0 = -1;
    p->f4 = 0;
    p->f8 = 0;
    p->fC = -1;
    p->f10[0] = 0;
    p->f20 = 0;
    p->f24 = -1;
    p->f28 = D_00220B04[0];
}

// Copies the matching entry's name into the first empty slot and clears the entry.
s32 func_L00_0070E490(s32 arg0) {
    s32 i;
    s32 j;
    s32 found;
    s32 result;

    for (i = 0; i < 5; i++) {
        if (arg0 == D_003B1738[i].f0) {
            break;
        }
    }
    result = -1;
    found = (i == 5) ? -1 : i;
    if (found != result) {
        for (j = 0; j < 5; j++) {
            if (D_003F4210[j][0] == 0) {
                func_0011A9EC((char *)D_003F4210[j], D_003B1738[found].f10);
                break;
            }
        }

        reset_slot(&D_003B1738[found]);
    }
    result = 0;
    return result;
}
