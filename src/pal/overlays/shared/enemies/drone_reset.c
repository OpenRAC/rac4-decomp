#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void moby_unit_enable(u8 *obj);
extern void func_L01_004C7C00(u8 *obj);
extern u8 func_004887D8(s32, s32);
extern void func_L01_004C8908(u8 *object);
extern void moby_set_state(void *object, u8 state, s32 type);

/* Runs three setup calls, copies the quadword at obj+0x10 to vars+0x540, sets 0x8A0 to 1.0f and 0x8A4/0x8A8 to 0, calls func_L01_004C8908, sets 0x8AC to -1, then sets state 6 (type 1) when vars+0x592 is 0 and vars+0x418 >= 0, else state 1 (type 0). */
void drone_reset(u8 *obj) {
    u8 *vars = *(u8 **)(obj + 0xAC);

    moby_unit_enable(obj);
    func_L01_004C7C00(obj);
    func_004887D8((s32)obj, 0);
    *(u128 *)(vars + 0x540) = *(u128 *)(obj + 0x10);
    *(f32 *)(vars + 0x8A0) = 1.0f;
    *(s32 *)(vars + 0x8A4) = 0;
    *(s32 *)(vars + 0x8A8) = 0;
    func_L01_004C8908(obj);
    *(s32 *)(vars + 0x8AC) = -1;
    if (*(u8 *)(vars + 0x592) == 0 && *(s32 *)(vars + 0x418) >= 0) {
        moby_set_state(obj, 6, 1);
    } else {
        moby_set_state(obj, 1, 0);
    }
}
