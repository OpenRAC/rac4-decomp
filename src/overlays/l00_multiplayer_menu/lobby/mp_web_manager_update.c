#include "common.h"
#include "menu_network_session.h"
#include "names/levels.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void web_manager_update(u8 *, s32);

/* Updates the web manager, if it exists, with argument 3. */
void mp_web_manager_update(void)
{
    u8 *manager = mp_web_manager;
    if (manager != NULL)
        web_manager_update(manager, 3);
}
