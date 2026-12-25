#include "common.h"
#include "menu_network_session.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_01EEF414(u8 *, s32);

/* Updates the web manager, if it exists, with argument 3. */
void mp_web_manager_update(void)
{
    u8 *manager = mp_web_manager;
    if (manager != NULL)
        func_01EEF414(manager, 3);
}
