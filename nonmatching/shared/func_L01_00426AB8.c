/* cflags: -mvu0-use-vf0-vf2 */
/* NTSC-U: MATCH (176 bytes; masked US bytes).
 * All seven Level 01 relocations agree. In the 12 other native placements the
 * two callback-list globals move, and the second callback is a byte-identical
 * no-op at a different address from the catalogue's copy of func_L00_005E5E08.
 * These placements still need binding evidence or a mapping.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L01_00426AB8 nonmatching/shared/func_L01_00426AB8.c --diff
 */
#include "common.h"
#include "pal/object_callback.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x2E78];
    s32 f2F28;
} Type1;

typedef struct {
    Type1 *f0;
} Type2;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[0x8B];
    Type2 *fAC;
} Type3;

extern void func_0046BDD0(Type3 *);
extern void func_L01_00426B70(void *);
extern void func_L00_005E5E08(void);
extern PalObjectCallbackNode *D_00222AA4;
extern PalObjectCallbackNode *D_00222A90;

/* Initializes the active object and follows its owner with a vertical offset. */
void func_L01_00426AB8(Type3 *obj)
{
    Type2 *state = obj->fAC;
    PalObjectCallback callback;
    vu0_q scale;
    vu0_q pos;
    u32 height = 0x40000000; /* 2.0f */

    if (state->f0 != NULL && state->f0->f2F28 == 0) {
        func_0046BDD0(obj);
        return;
    }
    if (obj->f20 == 0) {
        PalObjectCallback callback = func_L01_00426B70;
        func_004493E8(&D_00222AA4, callback, obj);
        obj->f20 = 1;
    }
    callback = (PalObjectCallback)func_L00_005E5E08;
    pos = state->f0->fA0;
    obj->f10 = pos;
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(height));
    __asm__("vaddx.z %0, %1, %2x" : "=j"(obj->f10) : "0"(pos), "j"(scale));
    func_004493E8(&D_00222A90, callback, obj);
}
