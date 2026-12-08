/* cflags: -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with the func_L00_005A81B0 parameters reordered (f32 third).
 * The five src/pal declarations (L00_00614A00.c, L01_003D7540.c, L01_004A6770.c, L01_004D4DB8.c,
 * L05_003EBDF0.c) put the f32 last; same registers, but the argument load order follows it, so it waits for them.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004850D8 nonmatching/pal/shared/func_L01_004850D8.c --diff
 */
#include "pal/effect_0041B550.h"

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xBC - 0x21];
    s16 kind;
} Type1;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
    f32 f2C;
    u8 pad30[0x38 - 0x30];
    Type1 *f38;
} Type2;

typedef struct {
    u8 pad0[0x10];
    PalEffectQuad f10;
    u8 pad20[0xAC - 0x20];
    Type2 *fAC;
} Type3;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u8 pad1A[0x16];
} Type4;

extern PalEffectQuad D_002225D0;
f32 D_00221974__pal = 0.5f;
extern void func_004742B0(void *arg0, s32 arg1, s32 arg2, PalEffectQuad arg3, f32 arg4);
extern s32 func_L00_005A81B0(PalEffectQuad *, s32, f32, Type1 *, void *);

/* Spawn the effect at pos, then aim a beam at the target unless it is gone or of another kind. */
void func_L01_004850D8(Type3 *obj, PalEffectQuad *pos) {
    Type2 *s;
    Type1 *t;
    s32 flags;
    Type4 buf;

    s = obj->fAC;
    func_0041B550(*pos, 0, 0, 0x14, 0x14, 0xA, 0x2D, 0, D_00221974__pal, 0.0f, 0.0f, 2.0f,
                  0, 0, 0, 0, 1, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                  0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0,
                  D_002225D0);
    flags = 0x80800;
    t = s->f38;
    if (t == NULL || t->state == 0xFE || t->state == 0xFD || (t->kind != 0x10A9 && t->kind != 0x263B)) {
        flags |= 1;
    }
    if (s->f2C > 0.0f) {
        func_004742B0(&buf, (s32)obj, flags, D_002225D0, (f32)s->f18);
        buf.f18 = 3;
        buf.f19 = 2;
        func_L00_005A81B0(&obj->f10, 0, s->f2C, s->f38, &buf);
    }
}
