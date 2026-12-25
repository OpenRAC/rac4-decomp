#include "common.h"
#include "names/levels.h"

extern f32 func_L00_005E61D0(void);
extern void func_L01_004B6EB8(u8 *arg0);
extern void func_L01_004B70D0(void *arg0);
extern void func_L01_004B76B8(void *arg0);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void joint_layer_update(void *, void *, s32, f32, f32);
extern void func_L01_005A8A28(u8 *obj);
extern void func_L01_005BAE58(void *key, void *arg1, void *arg2, f32 x, f32 y);

typedef int u128 __attribute__((mode(TI)));

// Reset the object's timers and state, start the common updates, then set two timed values.
void func_L01_004B6BA8(u8 *arg0) {
    u8 *s1 = *(u8 **)(arg0 + 0xAC);

    s1[0x616] = 0;
    *(s16 *)(s1 + 0x5E4) = 0;
    *(u128 *)(s1 + 0x590) = *(u128 *)(arg0 + 0x10);
    *(s32 *)(s1 + 0x604) = 0;
    *(f32 *)(s1 + 0x600) = func_L00_005E61D0();
    *(s16 *)(s1 + 0x5EA) = -1;
    func_L01_004B6EB8(arg0);
    func_L01_005BAE58(arg0, arg0 + 0x10, 0x8000, 1.0f, 4.0f);
    func_L01_005A8A28(arg0);
    if (s1[0x60D] != 0) {
        func_L01_004B70D0(arg0);
        func_L01_00591BD8(arg0, 2, 2);
    } else {
        func_L01_004B76B8(arg0);
        func_L01_00591BD8(arg0, 0x12, 6);
    }
    joint_layer_update(arg0, s1 + 0x490, 1, 0.03f, 0.3f);
    joint_layer_update(arg0, s1 + 0x510, 2, 0.03f, 0.3f);
}
