/* BYTES 19/376 (7 words differ).
 * Mission record addressing and loop registers now agree. Initial field loads
 * and stores and the mission ID load are scheduled differently.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_L08_004B7170 nonmatching/shared/func_L08_004B7170.c --diff
 */
#include "common.h"

typedef struct Obj Obj;
extern void func_00473A88(Obj *, u8, s32);
extern s32 D_0021E694;
extern s32 D_0021EA58;
extern s32 D_0021DE10[];
typedef struct { u8 bytes[0x304]; } Mission;
extern Mission D_001F87F0[];
extern u8 *D_00222694;

s32 func_L08_004B7170(Obj *object)
{
    u8 *bytes = (u8 *)object;
    u8 *p;
    s32 *indices;
    s32 i;

    if (D_0021E694 == 1) {
        *(u32 *)(bytes + 0x9C) |= 1;
        return 1;
    }
    if (bytes[0x20] != 0) {
        return 0;
    }
    p = *(u8 **)(bytes + 0xAC);
    if (p == NULL) {
        return 0;
    }

    bytes[0x30] = 0xFF;
    *(u16 *)(bytes + 0x32) = 0xFF;
    *(f32 *)(p + 0x33C) = *(f32 *)(bytes + 0x18);
    *(s32 *)(p + 0x340) = -1;
    i = 0;
    indices = (s32 *)(p + 0x10);
    for (; i < 6; i++, indices++) {
        *(u32 *)(p + 0xC) |= 1U << i;
        (D_00222694 + *indices * 0x100)[0x30] = bytes[0x30];
        *(u16 *)(D_00222694 + *indices * 0x100 + 0x32) = *(u16 *)(bytes + 0x32);
    }
    if (D_0021EA58 == 1) {
        s32 mission = D_0021DE10[0] - 1;
        const Mission *parameters = (const Mission *)((mission % 20) * 0x304 + (u32)D_001F87F0);
        if (parameters->bytes[0x15] == 0) {
            *(s32 *)(p + 0x344) = 300;
        }
    }

    if (*(s32 *)p != -1) {
        func_00473A88(object, 1, -1);
    } else if (*(s32 *)(p + 4) != -1) {
        func_00473A88(object, 3, -1);
    } else {
        func_00473A88(object, 9, -1);
    }
    return 1;
}
