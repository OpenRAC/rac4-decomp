#include "common.h"

extern void func_L01_00495050(void *object, s64 action);
extern s32 func_L01_004950F0(u8 *obj);
extern void func_L01_005AB318(u8 *arg0, f32 x);

// Picks the action once if unset, runs the per-frame update, then performs the stored action.
void func_L01_00494FF0(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);

    if (*(s16 *)(p + 0x4D6) == -1) {
        *(s16 *)(p + 0x4D6) = func_L01_004950F0(obj);
    }
    func_L01_005AB318(obj, *(f32 *)(obj + 0xF8));
    func_L01_00495050(obj, *(s16 *)(p + 0x4D6));
}
