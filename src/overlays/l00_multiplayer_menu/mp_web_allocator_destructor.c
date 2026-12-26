#include "common.h"
#include "names/levels.h"
#include "names/net.h"

extern u8 D_004C1FB8[];
extern void web_allocator_destruct(u8 *);

/* Restores the method table D_004C1FB8 at +0x1041C and runs the base destructor. */
void mp_web_allocator_destructor(u8 *self) {
    *(u32 *)(self + 0x1041C) = (u32)D_004C1FB8;
    web_allocator_destruct(self);
}
