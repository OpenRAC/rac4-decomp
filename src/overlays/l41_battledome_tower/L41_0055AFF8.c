#include "common.h"

/* Port of the PAL twin func_L41_0055EE78; references are the NTSC-U placements. */

typedef struct Type1 {
    s32 f0;
    f32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 f30;
} Type1;

extern void func_0055A1B8(u8 **, u8 **);
extern u8 D_L41_00310178[];
extern Type1 D_L41_00310190[];

void func_L41_0055AFF8(s32 id, s32 value) {
    u8 *p[2];

    func_0055A1B8(&p[0], &p[1]);
    if (*(s32 *)p[0] == id) {
        id = 0;
    } else if (*(s32 *)p[1] == id) {
        id = 1;
    }
    D_L41_00310178[0] = 1;
    D_L41_00310190[id].f1C = -1;
    D_L41_00310190[id].f20 = value;
    D_L41_00310190[id].f4 = 1.0f;
}
