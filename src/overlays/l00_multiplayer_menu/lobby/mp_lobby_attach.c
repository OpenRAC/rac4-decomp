#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 func_15DB80(s32, s32);
extern s32 mp_lobby_construct(s32, s32);
extern s32 mp_session;
extern s32 mp_menu_memory_areas[];

/* Records the memory range at arg0 of the given size, allocates 0x90 bytes from it and builds
   the multiplayer lobby there. */
void mp_lobby_attach(s32 memory, s32 size) {
    mp_menu_memory_areas[4] = memory + size;
    mp_menu_memory_areas[1] = memory;
    mp_session = mp_lobby_construct(func_15DB80(0x90, memory), size);
}
