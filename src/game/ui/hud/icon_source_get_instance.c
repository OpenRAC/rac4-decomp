#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 D_002215D4 = 0;
s32 D_002215C8 = 0;
extern void *D_002215CC;
extern s32 D_002215D0;
extern char icon_source_vtable[];

/* Initialize the shared descriptor on its first request. */
void *icon_source_get_instance(void)
{
    if (!D_002215D4) {
        D_002215C8 = 1;
        D_002215CC = icon_source_vtable;
        D_002215D4 = 1;
        D_002215D0 = 0;
    }
    return &D_002215C8;
}
