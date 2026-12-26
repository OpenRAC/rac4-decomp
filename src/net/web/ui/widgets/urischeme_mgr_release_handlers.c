/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct UriSchemeHandler UriSchemeHandler;
typedef struct { char _p0[0x18]; void (*destroy)(UriSchemeHandler *, s32); } UriSchemeHandlerVtable;
struct UriSchemeHandler { UriSchemeHandlerVtable *vt; };
typedef struct { UriSchemeHandler *p; s32 x; } Slot;
/* Destroys each of the 8 objects in the table. */
void urischeme_mgr_release_handlers(Slot *slots) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (slots[i].p != 0) {
            slots[i].p->vt->destroy(slots[i].p, 1);
        }
    }
}
