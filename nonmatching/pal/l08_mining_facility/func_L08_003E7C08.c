/* PAL SCES_532.85 near miss.
 * BYTES 188/516 (63 words). Index and floating-point registers differ, and the compiler hoists the direction argument instead of the result-byte table base.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_003E7C08 nonmatching/pal/l08_mining_facility/func_L08_003E7C08.c --diff
 */
#include "common.h"
#include "pal/object_data.h"
#include "pal/moby_class.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_002227A0;
extern u8 D_00295418[];
extern u8 D_002233D0[];
extern f32 func_00472EB8(f32, f32);
extern f32 func_00454328(f32, f32);
extern u128 func_004FF8C0(u8 *, f32, f32, f32);
extern u8 *func_L01_005D6B28(u128 *, u128 *, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 func_004E3078(s32, s32, void *, u8 *, s32);

/* Spray 45 effects from a record chosen by the object's data, then register it. */
void func_L08_003E7C08(PalObject *object) {
    void *data;
    s32 index;
    u8 *slot;
    s32 i;
    f32 six;
    f32 angleA;
    f32 angleB;
    u128 direction;
    u8 *spawn;

    data = object->data;
    index = *(s32 *)((u8 *)data + 0x18);
    if (index == -1) {
        return;
    }
    slot = D_002227A0 + (index << 7);
    six = 6.0f;
    for (i = 0x2C; i >= 0; i--) {
        angleA = func_00454328(*(f32 *)(slot + 0x78), func_00472EB8(-30.0f, 30.0f) * 0.017453292f);
        angleB = func_00454328(*(f32 *)(slot + 0x74), func_00472EB8(-10.0f, 45.0f) * 0.017453292f);
        direction = func_004FF8C0(D_002233D0, func_00472EB8(2.0f, 7.0f) * 0.020000001f, angleA, angleB);
        spawn = func_L01_005D6B28((u128 *)(slot + 0x30), &direction, 0.025f, 1.0f, 0.6f, 1.0f,
            (s32)((func_00472EB8(15.0f, 45.0f) * 5.0f + 2.0f) / six), 0x7F0050FF, 0x500050FF, 5, 0);
        if (spawn != 0) {
            spawn[2] = **(u8 **)(D_00295418 + 0x17C);
        }
    }
    func_004E3078(1, 4, object, slot + 0x30, ((PalMobyClassView *)object)->classId);
}
