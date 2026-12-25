/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[8]; void (*f8)(Type1 *, s32); } Type2;
struct Type1 { Type2 *vt; };
extern Type1 *ui_list_box_factory_instance;
/* Destroys the list box factory if it exists. */
void ui_list_box_factory_shutdown(void) {
    if (ui_list_box_factory_instance != NULL) {
        ui_list_box_factory_instance->vt->f8(ui_list_box_factory_instance, 3);
        ui_list_box_factory_instance = NULL;
    }
}
