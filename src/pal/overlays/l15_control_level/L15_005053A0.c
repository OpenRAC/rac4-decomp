#include "common.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
    s32 x74;
    u8 pad78[0xC];
    s16 n;
    u8 pad86[0x16A];
    u8 *mobys[1];
} Arena;

extern Arena D_0023C200;
extern u8 *D_00362C38[];
extern s32 current_level;
extern void func_L00_00597628(s32, s32, s32, s32);
extern void func_L00_00598D18(s32);
extern void func_L15_00502480(void);

// Same as func_L05_0050C5C0 for level 15: per-moby effects by class id at +0xBC, then func_L15_00502480,
// func_L00_00598D18(0) and clears byte +0x31 of each D_00362C38 entry's +0x2EF0 object.
void func_L15_005053A0(void) {
    u8 *moby;
    u8 *m;
    u8 *q;
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < D_0023C200.n; i++) {
        moby = D_0023C200.mobys[i];
        if (moby != NULL) {
            id = *(s16 *)(moby + 0xBC);
            if (id == 0x216A || id == 0x2691 || (id == 0x2429 && current_level == 0x2574) || id == 0x20FD || id == 0x2703 || id == 0x2505) {
                func_L00_00597628(i, 0x7D, 0, 0);
            }
            if (*(s16 *)(moby + 0xBC) == 0x216A || *(s16 *)(moby + 0xBC) == 0x2691) {
                *(u16 *)(D_0023C200.mobys[i] + 0x74) |= 0x1000;
            }
            if (*(s16 *)(moby + 0xBC) == 0xA) {
                m = D_0023C200.mobys[i];
                if (D_0023C200.x70 == 2) {
                    *(u16 *)(m + 0x74) |= 0x1000;
                } else {
                    *(u16 *)(m + 0x74) |= 0x1002;
                }
                func_L00_00597628(i, 0x5C, 0x80306629, 0x8058B856);
            }
            if (*(s16 *)(moby + 0xBC) == 0x243D) {
                func_L00_00597628(i, 0x12C, 0xC0808080, 0x80505050);
            }
            if (*(s16 *)(moby + 0xBC) == 0x247F || *(s16 *)(moby + 0xBC) == 0x24D9 || *(s16 *)(moby + 0xBC) == 0x24D5) {
                func_L00_00597628(i, 0x4B, 0xFFC0C0C0, 0xB0505050);
            }
        }
    }
    func_L15_00502480();
    func_L00_00598D18(0);
    for (j = 0, q = D_00362C38[0]; j < 10; q = D_00362C38[++j]) {
        if (q != NULL) {
            (*(u8 **)(q + 0x2EF0))[0x31] = 0;
        }
    }
}
