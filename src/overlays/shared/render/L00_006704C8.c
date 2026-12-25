#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern u8 *tie_instances;
extern u8 *tie_instances_end;
extern s32 D_00222DE8;
extern s32 D_00222E04;
extern s32 D_00222E08;
extern s32 D_00222E0C;
extern u8 *D_00222E10;
extern u8 *D_00222E30[];
extern u8 *D_00222E40[];
extern s32 D_00222E60[];
extern s32 D_00222E70[];
extern s32 D_00222E80[];
extern s32 D_0023FF14[];
extern u8 D_0032C700[];
extern s32 *hero_count_ptr;

// Reset the particle-style record pool, and each per-view pool when there is more than one view.
void func_L00_006704C8(void) {
    u8 *p;
    u8 *q;
    s32 i;

    D_00222DE8 = D_0023FF14[0];
    D_00222E10 = D_0032C700;
    D_00222E04 = 0;
    D_00222E08 = 0;
    D_00222E0C = 0;
    for (q = tie_instances; q != tie_instances_end; q += 0x20) {
        *(s16 *)(q + 0x16) = 0;
        *(u16 *)(q + 0x14) = 0xFFFF;
        q[0x1F] = 0xFF;
    }
    if (*hero_count_ptr >= 2) {
        for (i = 0; i < *hero_count_ptr; i++) {
            D_00222E60[i] = 0;
            D_00222E70[i] = 0;
            D_00222E80[i] = 0;
            for (p = D_00222E30[i]; p != D_00222E40[i]; p += 0x20) {
                *(s16 *)(p + 0x16) = 0;
                *(u16 *)(p + 0x14) = 0xFFFF;
                p[0x1F] = 0xFF;
            }
        }
    }
}
