#include "common.h"

/* Sets the text entry screen's flag at +0x360, which makes the update give up when the
   connection state is not 2. */
void func_L00_0071ACC0(void *screen, s32 enabled) {
    ((u8 *)screen)[0x360] = (u8)enabled;
}
