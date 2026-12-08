/* Worker-checked 188-byte native candidate. The overlay's D_0022212C collides with a different PAL object now defined in src/pal/game/00501888.c.
 * Check: python3 tools/check_func.py --version us func_L15_004D80A8 nonmatching/shared/func_L15_004D80A8.c --diff
 */
#include "common.h"
#include "pal/object_callback.h"

typedef struct {
    u8 f0[0x1D0];
    u8 f1D0[0x90];
    f32 f260;
    u8 f264[0x130];
    s32 f394;
    u8 f398[0xC];
    s32 f3A4;
    u8 f3A8[0x48];
    s32 f3F0;
} Type1;

typedef struct {
    u8 f0[0x20];
    u8 f20;
    u8 f21[0x8B];
    Type1 *fAC;
} Type2;

extern void func_004534D0(void *);
extern void func_L15_004DC498(Type2 *);
extern s32 func_L15_004E3140(Type2 *);
extern s32 func_L15_004E32B8(Type2 *);
extern s32 func_L15_004E3428(Type2 *);
extern void func_L01_00594B18(void *, s32, s32);
extern void func_L15_004DC118(void *);
extern void func_L15_004D8168(Type2 *);
extern void func_L15_004D8E90(Type2 *);
extern PalObjectCallbackNode *D_00222418;
s32 D_0022212C = 0;

/* Initializes the active object and registers its update callback when enabled. */
void func_L15_004D80A8(Type2 *object) {
    Type1 *state = object->fAC;

    func_004534D0(state->f1D0);
    func_L15_004DC498(object);
    state->f394 = func_L15_004E3140(object);
    state->f3A4 = func_L15_004E32B8(object);
    state->f3F0 = func_L15_004E3428(object);
    if (object->f20 != 0) {
        func_L01_00594B18(&D_0022212C, 0x34BC0, 1);
    }
    if (state->f260 > 0.0f) {
        PalObjectCallback callback = func_L15_004DC118;
        func_004493E8(&D_00222418, callback, object);
    }
    func_L15_004D8168(object);
    func_L15_004D8E90(object);
}
