/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_session.h"
#include "names/pal/levels.h"

extern void ssl_session_free(PalMenuSession *);

// Removes a node from the lookup table and list, notifies a callback, and releases it.
s32 ssl_remove_session_locked(PalMenuSessionOwner *arg0, PalMenuSession *arg1)
{
    s32 removed = 0;
    PalMenuSession *node = lh_delete(arg0->f1C, arg1);

    if (node != NULL) {
        removed = 1;
        ssl_session_list_remove(arg0, arg1);
    }

    if (removed) {
        node->f8C = 1;
        if (arg0->f44 != NULL) {
            arg0->f44(arg0, node);
        }
        ssl_session_free(node);
    }

    return removed;
}
