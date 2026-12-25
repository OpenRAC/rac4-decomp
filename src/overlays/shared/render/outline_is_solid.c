#include "common.h"
#include "names/levels.h"

/* Returns whether the outline is drawn as solid: the alpha of its color has the top bit set and
   both edge fades are zero. */
s32 outline_is_solid(void *vars) {
    return (*(u8*)((u8*)vars + 0xB) & 0x80) && (*(u16*)((u8*)vars + 0x20) == 0);
}
