#include "common.h"

typedef struct Type1 {
    s32 f0;
    f32 f4;
    u8 pad8[0x14];
    s32 f1C;
    s32 f20;
    u8 pad24[0xC];
    s32 f30;
} Type1;

extern void func_004B01F0(u8 **, u8 **);
extern u8 D_L41_00310278[];
extern Type1 D_L41_00310290[];

void func_L41_0055EE78(s32 id, s32 value) {
    u8 *p[2];

    func_004B01F0(&p[0], &p[1]);
    if (*(s32 *)p[0] == id) {
        id = 0;
    } else if (*(s32 *)p[1] == id) {
        id = 1;
    }
    D_L41_00310278[0] = 1;
    D_L41_00310290[id].f1C = -1;
    D_L41_00310290[id].f20 = value;
    D_L41_00310290[id].f4 = 1.0f;
}
