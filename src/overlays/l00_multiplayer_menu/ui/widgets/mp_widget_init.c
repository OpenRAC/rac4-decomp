#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);
/* Copies the id, the two words and the name from the descriptor into the base widget and clears
   its state fields. */
void mp_widget_init(void *widget, void *desc) {
    char *a0 = (char *)widget; char *a1 = (char *)desc;
    *(s32 *)(a0 + 0x0) = *(s32 *)(a1 + 0x0);
    *(s32 *)(a0 + 0xC) = 0;
    *(s32 *)(a0 + 0x10) = *(s32 *)(a1 + 0x4);
    *(s32 *)(a0 + 0x14) = *(s32 *)(a1 + 0x8);
    libc_strncpy(a0 + 0x18, a1 + 0xC, 0x33);
    *(s8 *)(a0 + 0x4B) = 0;
    *(s32 *)(a0 + 0x50) = 0;
    *(s32 *)(a0 + 0x4C) = 0;
}
