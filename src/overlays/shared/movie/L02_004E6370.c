#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
    s32 time;
    u8 pad78[0xC];
    s16 moby_count;
    u8 pad86[0x16A];
    u8 *mobys[1];
} ScriptedScene;

extern ScriptedScene D_0023C180;
extern u8 *D_00362C78[];
extern s32 current_level;
extern void func_L00_00596A28(s32, s32, s32, s32);
extern void func_L00_00598118(s32);
extern void func_L02_004E3270(void);

/* Goes over the scripted scene's mobys and, by class, gives them a pulsing color or sets drawing
   flags, then runs the scene's mode step and clears a byte on each player's moby. */
void func_L02_004E6370(void) {
    u8 *moby;
    u8 *m;
    u8 *q;
    s32 i;
    s32 j;
    s32 class_id;

    for (i = 0; i < D_0023C180.moby_count; i++) {
        moby = D_0023C180.mobys[i];
        if (moby != NULL) {
            class_id = *(s16 *)(moby + 0xBC);
            if (class_id == 0x216A || class_id == 0x2691 || (class_id == 0x2429 && current_level == 0x2574) || class_id == 0x20FD || class_id == 0x2703 || class_id == 0x2505) {
                func_L00_00596A28(i, 0x96, 0, 0);
            }
            if (*(s16 *)(moby + 0xBC) == 0x216A || *(s16 *)(moby + 0xBC) == 0x2691) {
                *(u16 *)(D_0023C180.mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(moby + 0xBC) == 0xA) {
                m = D_0023C180.mobys[i];
                if (D_0023C180.x70 == 2) {
                    *(u16 *)(m + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(m + 0x74) |= 0x1002;
                }
                func_L00_00596A28(i, 0x6E, 0x80306629, 0x8058B856);
            }
            if (*(s16 *)(moby + 0xBC) == 0x243D) {
                func_L00_00596A28(i, 0x168, 0xC0808080, 0x80505050);
            }
            if (*(s16 *)(moby + 0xBC) == 0x247F || *(s16 *)(moby + 0xBC) == 0x24D9 || *(s16 *)(moby + 0xBC) == 0x24D5) {
                func_L00_00596A28(i, 0x5A, 0xFFC0C0C0, 0xB0505050);
            }
        }
    }
    func_L02_004E3270();
    if (D_0023C180.x70 == 0x1 && D_0023C180.time < 0xA0) {
        func_L00_00598118(0);
    }
    if (D_0023C180.x70 == 0x2 && D_0023C180.time >= 0x65) {
        func_L00_00598118(0);
    }
    func_L00_00598118(0);
    for (j = 0, q = D_00362C78[0]; j < 10; q = D_00362C78[++j]) {
        if (q != NULL) {
            (*(u8 **)(q + 0x2EF0))[0x31] = 0;
        }
    }
}
