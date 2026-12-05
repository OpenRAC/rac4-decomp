/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00518150). */
typedef struct {
    u8 data[0x28];
} Type2;

typedef struct {
    u32 count;
    u32 cap;
    Type2 *items;
} Type3;

extern s32 func_L00_00554050(Type3 *, s32);
extern void func_0011A518(void *, s32, s32);

s32 func_L00_00553F60(Type3 *p, s32 *out) {
    s32 r;
    if (p->count >= p->cap) {
        r = func_L00_00554050(p, (p->count + 2) * 2);
        if (r != 0) {
            return r;
        }
    }
    *out = p->count;
    func_0011A518(&p->items[p->count++], 0, 0x28);
    return 0;
}
