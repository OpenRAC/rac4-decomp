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
} ElementFactoryMethods;

typedef struct {
    ElementFactoryMethods *vtable;
} ElementFactory;

/* Creates an element for `arg1` with the first element factory that accepts it and adds it to
   the page being built. */
/* Find the first matching handler in func_01EF2CC4's table, create an instance, and register it. */
void func_01EE7A88(void *page, s32 node) {
    ElementFactory **factories = (ElementFactory **)func_01EF2CC4();
    s32 i;

    for (i = 0; i < 0x80 && factories[i] != 0; i++) {
        ElementFactory *factory = factories[i];
        if (factory->vtable->f18(factory, node) != 0) {
            s32 element = 0;
            factory->vtable->f1C(factory, node, &element, (void *)(*(u32 *)((u8 *)page + 0x635C) + 8), D_1BD2B0);
            if (element != 0) {
                func_01EE98EC(page, func_01EE7A2C(page), element);
            }
            return;
        }
    }
}
