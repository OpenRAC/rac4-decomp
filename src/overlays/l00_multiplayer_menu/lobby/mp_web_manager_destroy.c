#include "common.h"
#include "menu_network_session.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_01EEEDD0(u8 *, s32);

/* Destroys the web manager, if it exists, and clears the handle. */
void mp_web_manager_destroy(void) {
    if (mp_web_manager != NULL) {
        func_01EEEDD0(mp_web_manager, 0);
        mp_web_manager = NULL;
    }
}
