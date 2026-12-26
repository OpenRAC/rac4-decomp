#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct PictureListScreen {
    s32 f0;
    s32 f4;
    s32 dirty_flags;
    char pad[0x150];
} PictureListScreen;

extern PictureListScreen picture_list_screens[];
extern s32 gui_context_current(void);

/* Clears dirty bit 1 (unused part) of the current player's picture list screen. */
void func_004D1BC0(void) {
    PictureListScreen *e = &picture_list_screens[gui_context_current()];
    e->dirty_flags = e->dirty_flags & ~1;
}
