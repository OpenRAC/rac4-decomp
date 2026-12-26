#include "common.h"
#include "menu_network_session.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_manager_destroy(u8 *, s32);

/* Destroys the web manager, if it exists, and clears the handle. */
void mp_web_manager_destroy(void) {
    if (mp_web_manager != NULL) {
        web_manager_destroy(mp_web_manager, 0);
        mp_web_manager = NULL;
    }
}
