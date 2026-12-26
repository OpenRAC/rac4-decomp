/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct PopupTagFactory PopupTagFactory;
typedef struct { char _p0[8]; void (*destroy)(PopupTagFactory *, s32); } PopupTagFactoryVtable;
struct PopupTagFactory { PopupTagFactoryVtable *vt; };
extern PopupTagFactory *popup_tag_factory_instance;
/* Destroys the single object held in `popup_tag_factory_instance`, if any, and clears the pointer. */
void popup_tag_module_destroy(void) {
    if (popup_tag_factory_instance != NULL) {
        popup_tag_factory_instance->vt->destroy(popup_tag_factory_instance, 3);
        popup_tag_factory_instance = NULL;
    }
}
