/* Not matched: PAL SCES_532.85.
 * BYTES 25/224 (18 words differ).
 * obj and state get s0/s1 the other way round (retail state=s0, obj=s1, so the saves differ too), and before
 * the func_004535C0 call the &D_00222C28 address in a0 is loaded before the f13 load of state->f6C.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00483408 nonmatching/pal/shared/func_L01_00483408.c --diff
 */
#include "common.h"
typedef unsigned int u128 __attribute__((mode(TI)));
#include "pal/l01_object_callback.h"

typedef struct {
    u8 pad0[0x60];
    f32 f60[3];
    f32 f6C;
} Type2;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Type2 *fAC;
} Type1;

extern s32 D_00222C28;
extern PalObjectCallbackNode *D_L08_00222490;
extern s32 D_0021E298;
extern s32 func_L01_00598418(u128 value);
extern void func_L01_004834E8(Type1 *obj, Type2 *state);
extern void func_L01_00483738(Type1 *obj, Type2 *state);
extern void func_L01_004838C8(Type1 *obj);
extern s32 func_L01_00482F60(void *p);
extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);
extern void func_L01_00483BA0(void *object);

/* Update the object while it is on screen and queue its follow-up callback when it is in range. */
void func_L01_00483408(Type1 *obj) {
    Type2 *state;

    state = obj->fAC;
    if (func_L01_00598418(obj->f10) == 0) {
        return;
    }
    if (obj->f20 == 0) {
        func_L01_004834E8(obj, state);
    }
    func_L01_00483738(obj, state);
    if (func_004535C0(&D_00222C28, state->f60, 256.0f, state->f6C) != -1) {
        if (D_0021E298 == 4 || D_0021E298 == 0x18) {
            func_L01_004838C8(obj);
        }
        if (func_L01_00482F60(state)) {
            func_00449A28(&D_L08_00222490, func_L01_00483BA0, obj);
        } else {
            func_00449A28(&D_L01_00222B98, func_L01_00483BA0, obj);
        }
    }
}
