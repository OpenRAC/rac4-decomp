/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct Msg {
    s32 x0;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 pad7[0x19];
} Msg;

extern u8 *D_L00_0021E070;
extern s32 D_0021DC58;
extern s32 D_001721E0[];

extern void func_01E9E270(s32, s32, s32, s32, s32, Msg *);

void func_L00_00764088(void) {
    Msg m;
    s32 *g;
    s32 i;
    s32 t;

    if (D_L00_0021E070 != 0) {
        g = D_001721E0;
        t = *(u8 *)&g[0x94];
        if (t != 0) {
            for (i = 1; i < 10; i++) {
                if (D_001721E0[i + 0x191] != -1) {
                    m.x6 = D_001721E0[i + 0x19B];
                    m.x0 = i;
                    m.x5 = 0;
                    m.x4 = 0;
                    t = D_001721E0[0x96];
                    if (t == 0) {
                        func_01E9E270(*(u8 *)&D_001721E0[0x1FE] | 0x50, D_001721E0[2], D_001721E0[i + 0x191], D_0021DC58, 0x20, &m);
                    }
                    D_001721E0[i + 0x191] = -1;
                }
            }
        }
    }
}
