#include "common.h"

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

extern Entry_3B1738 D_003B1738[];
extern Profile_1721E0 D_001721E0;
s32 D_00220BCC = 0;
s32 D_00220BDC = 0;

void func_L00_00713F30(void) {
    s32 i;

    for (i = 0; i < 5; i++) {
        D_001721E0.f1FC[i] = D_003B1738[i].f0;
    }
    D_001721E0.f214 = D_00220BCC;
    D_001721E0.f210 = D_00220BDC;
}
