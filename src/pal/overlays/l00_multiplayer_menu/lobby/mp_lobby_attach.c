#include "common.h"
#include "pal/global_002234A4.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[4];
    void *f4;
    u8 pad08[8];
    void *f10;
} Type1;

extern Type1 mp_menu_memory_areas;
extern void *placement_new(u32, void *);
extern void *mp_lobby_construct(void *, s32);

/* Record the block range and install the menu state built from it. */
void mp_lobby_attach(void *block, s32 size)
{
    mp_menu_memory_areas.f4 = block;
    mp_menu_memory_areas.f10 = (u8 *)block + size;
    mp_session_pal = mp_lobby_construct(placement_new(0x90, block), size);
}
