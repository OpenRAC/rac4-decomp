#include "common.h"
#include "names/levels.h"

/* Sets the pvar flag at +0xC. */
void class_247c_activate(void *moby) {
    *(u8*)(*(u32*)((u8*)moby + 0xac) + 0xc) = 0x1;
}
