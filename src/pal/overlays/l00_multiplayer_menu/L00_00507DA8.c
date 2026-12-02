/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_session.h"

extern void func_L00_00507E38(PalMenuSession *);

// Removes a node from the lookup table and list, notifies a callback, and releases it.
s32 func_L00_00507DA8(PalMenuSessionOwner *arg0, PalMenuSession *arg1)
{
    s32 removed = 0;
    PalMenuSession *node = func_L00_004F9028(arg0->f1C, arg1);

    if (node != NULL) {
        removed = 1;
        func_L00_00507C68(arg0, arg1);
    }

    if (removed) {
        node->f8C = 1;
        if (arg0->f44 != NULL) {
            arg0->f44(arg0, node);
        }
        func_L00_00507E38(node);
    }

    return removed;
}
