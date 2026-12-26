#include "common.h"
#include "names/game.h"

typedef void (*Type1)(void *);
extern void *gui_screen_init(void *, Type1, Type1, Type1, Type1, void *);
extern void title_second_pad_warning_close(void *);
extern char D_003078F0[];
s32 D_002215C0 = 0;

/* Initialize the shared descriptor with its callback on first use. */
void *title_menu_screen_get(void)
{
    if (!D_002215C0) {
        gui_screen_init(D_003078F0, 0, 0, title_second_pad_warning_close, 0, 0);
        D_002215C0 = 1;
    }
    return D_003078F0;
}
