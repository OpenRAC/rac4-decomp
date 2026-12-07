#include "common.h"

typedef struct { s32 f0; void (*f4)(void *); u8 pad[0x88]; } E90;
typedef struct { u8 pad[0x2B0]; s32 cnt; E90 *tbl; } Tab;
typedef struct { u8 pad[0x40]; u8 f40; u8 pad2[0xF]; } E50;

extern void func_L00_0066DA58(void *);
extern Tab D_1D2200[];
extern E50 D_0032AD20[];
s32 D_0021F5B4 = 0;

// Runs each set callback of the table at D_1D2200, then func_L00_0066DA58 on each set 0x50-byte entry of D_0032AD20
void func_L00_0066D760(void) {
    s32 i;
    E50 *e;
    E90 *ent;

    if (D_0021F5B4 != 0) {
        for (i = 0; i < D_1D2200[0].cnt; i++) {
            ent = (E90 *)(i * 0x90 + (s32)D_1D2200[0].tbl);
            if (ent->f4 != 0) {
                ent->f4(ent);
            }
        }
        e = D_0032AD20;
        do {
            if (e->f40 != 0) {
                func_L00_0066DA58(e);
            }
            e++;
        } while ((s32)e < (s32)&D_0032AD20[12]);
    }
}
