/* PAL SCES_532.85 near miss.
 * BYTES 19/256. The object and its state use exchanged saved registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L08_004D2068 nonmatching/pal/l08_mining_facility/func_L08_004D2068.c --diff
 */
#include "common.h"

s32 D_00222714 = 0;

extern s32 func_L01_0058A760(void *obj);
extern void func_0046C6B0(void *obj);
extern s32 func_L08_004D23F8(void *obj, s32 count, f32 a, f32 b, f32 c);
extern void *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0047C2F0(void *obj, void *source);
extern s32 func_00474368(void *obj, s32 mode, s32 arg);

/* Spawn a row of class 0x2492, or retire the object, from its byte at 0x20. */
s32 func_L08_004D2068(u8 *obj) {
    s32 *state;
    s32 id;
    s32 i;
    void *spawn;

    if (obj[0x20] != 0) {
        return 0;
    }
    state = *(s32 **)(obj + 0xAC);
    if (func_L01_0058A760(obj) != 0) {
        id = state[0];
        if (id != -1) {
            func_0046C6B0((void *)(D_00222714 + (id << 8)));
        }
        func_0046C6B0(obj);
        return 1;
    }
    if (func_L08_004D23F8(obj, 5, 1.7f, 0.5f, 0.5f) == 0) {
        func_00474368(obj, 3, -1);
        return 1;
    }
    state = (s32 *)((u8 *)state + 0x5C0);
    for (i = 7; i >= 0; i--) {
        spawn = func_0046C1F0(0x2492, 0);
        *state = (s32)spawn;
        func_0047C2F0(spawn, obj);
        state += 1;
        *(u16 *)(obj + 0x34) = (u16)(*(u16 *)(obj + 0x34) | 0x100);
    }
    func_00474368(obj, 1, -1);
    return 1;
}
