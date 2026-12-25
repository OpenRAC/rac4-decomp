#include "common.h"
#include "menu_network_session.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void mp_web_manager_create(void);

/* Creates the web manager if there is none yet, then clears the caller's byte at +0x5E. */
void mp_web_manager_ensure(u8 *screen) {
    if (mp_web_manager == NULL) {
        mp_web_manager_create();
        screen[0x5E] = 0;
    }
}
