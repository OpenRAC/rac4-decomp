/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct TagFactory TagFactory;
typedef struct { char _p0[8]; void (*destroy)(TagFactory *, s32); } TagFactoryVtable;
struct TagFactory { TagFactoryVtable *vt; };
extern TagFactory *ui_list_box_factory_instance;
/* Destroys the list box factory if it exists. */
void ui_list_box_factory_shutdown(void) {
    if (ui_list_box_factory_instance != NULL) {
        ui_list_box_factory_instance->vt->destroy(ui_list_box_factory_instance, 3);
        ui_list_box_factory_instance = NULL;
    }
}
