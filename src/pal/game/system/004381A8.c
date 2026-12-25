#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"

extern PalObjectCallbackNode *D_0022131C__pal;
extern void *D_002372F0__pal[];
extern void func_00437160(void *object);

/* Registers func_00437160 on the callback list at D_0022131C__pal for the object in the first word of D_002372F0__pal. */
void func_004381A8(void)
{
    callback_list_append(&D_0022131C__pal, func_00437160, D_002372F0__pal[0]);
}
