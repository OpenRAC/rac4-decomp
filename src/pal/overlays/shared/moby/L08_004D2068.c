/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"

typedef struct Obj Obj;

extern s32 D_L08_00222714;

extern s32 func_L01_0058A760(void *obj);
extern void moby_delete(Obj *obj);
extern s32 func_L08_004D23F8(void *obj, s32 count, f32 a, f32 b, f32 c);
extern void *func_0046C1F0(s32 classId, s32 privateSize);
extern void func_0047B9B8(void *obj, void *source);
extern void moby_set_state(Obj *obj, u8 mode, s32 arg);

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
            s32 base = D_L08_00222714;
            u32 offset = (u32)id << 8;
            moby_delete((Obj *)(base + offset));
        }
        moby_delete((Obj *)obj);
        return 1;
    }
    if (func_L08_004D23F8(obj, 5, 1.7f, 0.5f, 0.5f) == 0) {
        moby_set_state((Obj *)obj, 3, -1);
        return 1;
    }
    state = (s32 *)((u8 *)state + 0x5C0);
    for (i = 7; i >= 0; i--) {
        spawn = func_0046C1F0(0x2492, 0);
        *state = (s32)spawn;
        func_0047B9B8(spawn, obj);
        state += 1;
        *(u16 *)(obj + 0x34) = (u16)(*(u16 *)(obj + 0x34) | 0x100);
    }
    moby_set_state((Obj *)obj, 1, -1);
    return 1;
}
