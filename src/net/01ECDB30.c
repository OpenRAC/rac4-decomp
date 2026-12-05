/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA95C0(s32 *);

typedef struct {
    u8 pad[0x28];
    s32 a;
    s32 b;
} Ent;

typedef struct {
    u8 pad0[0xF8];
    u32 nF8;
    u8 pad1[0x158 - 0xFC];
    s32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    Ent *f16C;
    s32 f170;
    s32 f174;
    s32 f178;
    s32 f17C;
} Obj;

extern Obj *D_00167F38[];

// Releases the optional blocks of the active object and of its per-entry list, then the trailing blocks.
s32 func_01ECDB30(void) {
    u32 n;

    if (D_00167F38[0]->f158 != 0) {
        func_01EA95C0(&D_00167F38[0]->f158);
    }
    if (D_00167F38[0]->f15C != 0) {
        func_01EA95C0(&D_00167F38[0]->f15C);
    }
    if (D_00167F38[0]->f160 != 0) {
        func_01EA95C0(&D_00167F38[0]->f160);
    }
    if (D_00167F38[0]->f168 != 0) {
        func_01EA95C0(&D_00167F38[0]->f168);
    }
    if (D_00167F38[0]->f16C != 0) {
        for (n = 0; n < D_00167F38[0]->nF8; n++) {
            if (D_00167F38[0]->f16C[n].a != 0) {
                func_01EA95C0(&D_00167F38[0]->f16C[n].a);
            }
            if (D_00167F38[0]->f16C[n].b != 0) {
                func_01EA95C0(&D_00167F38[0]->f16C[n].b);
            }
        }
        func_01EA95C0((s32 *)&D_00167F38[0]->f16C);
    }
    if (D_00167F38[0]->f17C != 0) {
        func_01EA95C0(&D_00167F38[0]->f17C);
    }
    if (D_00167F38[0]->f164 != 0) {
        func_01EA95C0(&D_00167F38[0]->f164);
    }
    if (D_00167F38[0]->f170 != 0) {
        func_01EA95C0(&D_00167F38[0]->f170);
    }
    if (D_00167F38[0]->f174 != 0) {
        func_01EA95C0(&D_00167F38[0]->f174);
    }
    if (D_00167F38[0]->f178 != 0) {
        func_01EA95C0(&D_00167F38[0]->f178);
    }
    return 0;
}
