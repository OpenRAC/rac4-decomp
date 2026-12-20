#include "common.h"

#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern u8 *func_006658C0(s32);
extern s32 func_L00_005A38F8(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_L00_006800F8(s32);
extern void func_L00_00680248(void);
extern s32 func_L00_006F3958(void *);
extern void func_L01_00591BD8(u8 *, s32, s32);

extern CollContext D_242340;

static __inline__ s32 func_L01_0050E650_check(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

// Check the selected actor and raycast to it, updating the hit object's state if applicable.
s32 func_L01_0050E650(u8 *object, s32 arg1) {
    vu0_q origin;
    vu0_q target;
    u8 *actor;
    vu0_q *start;
    vu0_q *end;
    s32 hit;
    s32 id;

    origin = *(vu0_q *)(object + 0x10);
    actor = func_006658C0(arg1);
    if (*(f32 *)(actor + 0x2E20) <= 0.0f) {
        return 1;
    }
    id = *(s32 *)(actor + 0x25CC);
    if (id == 0x39 || id == 0x68 || id == 0x6A || id == 0x76 || id == 0x7A ||
        id == 0x7B || id == 0x7E || id == 0x7F || id == 0x94 || id == 0x99) {
        return 1;
    }
    if (func_L00_006F3958(actor) != 0) {
        return 1;
    }

    target = *(vu0_q *)(actor + 0xA0);
    start = &origin;
    end = &target;
    func_L00_006800F8(-1);
    hit = func_L00_005A38F8(start, end, 0, object, 0);
    if (hit) {
        if (func_L01_0050E650_check(&D_242340)) {
            u8 *entry = D_242340.entry;
            if ((u8)(entry[0x20] ^ 3) == 0) {
                func_L01_00591BD8(entry, 4, -1);
            }
        }
    }
    func_L00_00680248();
    if (hit && D_242340.entry != 0) {
        s16 hit_id = *(s16 *)(D_242340.entry + 0xBC);
        if (hit_id == 0x2689 || hit_id == 0x2510) {
            return 0;
        }
    }
    return 1;
}
