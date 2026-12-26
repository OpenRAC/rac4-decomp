#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void net_set_wait_begin_callback(void *);
extern void net_set_wait_update_callback(void *);
extern u8 mp_menu_wait_callback[];

u8 mp_menu_wait_net_update_enabled = 0;

/* Sets the multiplayer-menu init flag, then hands the overlay's shared state block to both setup routines. */
void mp_menu_install_wait_callbacks(void) {
    mp_menu_wait_net_update_enabled = 1;
    net_set_wait_begin_callback(mp_menu_wait_callback);
    net_set_wait_update_callback(mp_menu_wait_callback);
}
