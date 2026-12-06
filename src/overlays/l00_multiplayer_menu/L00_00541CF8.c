/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_00505EE8). */
typedef struct Type2 Type2;
typedef struct {
    s32 f0;
    s32 (*init)(Type2 *);
} Type3;
typedef struct Type4 Type4;

typedef struct {
    s32 count;
    void **items;
} Type5;

extern s32 func_L00_005081E0(void *, void *);

void *func_L00_00541CF8(void *arg0, s32 arg1) {
    Type5 *list = *(Type5 **)((u8 *)arg0 + 8);
    s32 i;
    void *e;

    for (i = 0; i < list->count; i++) {
        e = list->items[i];
        if (arg1 == *(s32 *)((u8 *)e + 8)) {
            return e;
        }
    }
    e = func_L00_00541B60((Type3 *)arg1);
    if (e != 0) {
        *(void **)((u8 *)e + 0x10) = arg0;
        if (func_L00_005081E0(*(void **)((u8 *)arg0 + 8), e)) {
            return e;
        }
        func_L00_00541BE0((Type4 *)e);
    }
    return 0;
}
