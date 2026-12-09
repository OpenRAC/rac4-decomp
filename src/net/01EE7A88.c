/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern s32 func_01EE7A2C(void *arg0);
extern void func_01EE98EC(void *arg0, s32 arg1, s32 arg2);
extern s32 func_01EF2CC4(void);

extern u8 D_1BD2B0[];

typedef struct {
    u8 pad0[0x18];
    s32 (*f18)(void *, s32);
    void (*f1C)(void *, s32, s32 *, void *, void *);
} Type2;

typedef struct {
    Type2 *vtable;
} Type1;

/* Find the first matching handler in func_01EF2CC4's table, create an instance, and register it. */
void func_01EE7A88(void *arg0, s32 arg1) {
    Type1 **list = (Type1 **)func_01EF2CC4();
    s32 i;

    for (i = 0; i < 0x80 && list[i] != 0; i++) {
        Type1 *obj = list[i];
        if (obj->vtable->f18(obj, arg1) != 0) {
            s32 sp0 = 0;
            obj->vtable->f1C(obj, arg1, &sp0, (void *)(*(u32 *)((u8 *)arg0 + 0x635C) + 8), D_1BD2B0);
            if (sp0 != 0) {
                func_01EE98EC(arg0, func_01EE7A2C(arg0), sp0);
            }
            return;
        }
    }
}
