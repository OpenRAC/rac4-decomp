#include "common.h"
#include "names/levels.h"

/* Returns the active byte. */
u8 mp_menu_is_active(void *menu) {
    return *(u8 *)((u8 *)menu + 1328);
}
