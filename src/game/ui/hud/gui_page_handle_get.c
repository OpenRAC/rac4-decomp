#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 gui_page_handle_construct(s32 *);
extern s32 gui_page_handles[];

volatile s32 gui_page_handles_built = 0;

// Initialize array if not yet done
void *gui_page_handle_get(s32 arg0) {
    s32 *ptr;
    s32 i;

    if (gui_page_handles_built == 0) {
        ptr = gui_page_handles;
        i = 4;
        do {
            gui_page_handle_construct(ptr);
            ptr += 1;
            i -= 1;
        } while (i != -1);
        gui_page_handles_built = 1;
    }
    return (void *)&gui_page_handles[arg0];
}
