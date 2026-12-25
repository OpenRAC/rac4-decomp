/* cflags: */
/* C from the PAL source src/pal/overlays/l00_multiplayer_menu/ui/screens/L00_00769E40.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

s32 D_00221768 = 30135;

/* Returns entry index of the table starting at D_00221768, the label of an option on the
   four-option screen. */
s32 func_L00_00764E30(s32 index)
{
    return *(s32 *)((u32)&D_00221768 + ((u32)index << 2));
}
