/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct { s32 f0[10]; s32 f28; } Obj;
void func_01F04BF0(s32);
/* Calls func_01F04BF0 on each of the registry objects (count at +0x28). */
void func_01F04E28(Obj *registry) {
    s32 i;
    for (i = 0; i < registry->f28; i++) {
        func_01F04BF0(registry->f0[i]);
    }
}
