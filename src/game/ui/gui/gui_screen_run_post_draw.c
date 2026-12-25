#include "common.h"
#include "names/game.h"

// Calls the callback stored at offset 0x14 of the argument struct if that callback is non-null.
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    void (*on_post_draw)(void *);
} GuiScreen;

/* Calls the screen's post-draw callback (+0x14) if set. */
void gui_screen_run_post_draw(GuiScreen *screen) {
    void (*fp)(void *) = screen->on_post_draw;
    if (fp) {
        fp(screen);
    }
}
