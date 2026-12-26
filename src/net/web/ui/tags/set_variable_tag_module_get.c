/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **set_variable_tag_factory_instance;
extern s32 set_variable_tag_module_vtable[];

/* Returns this widget type's factory object, allocating it on first use. */
void **set_variable_tag_module_get(void) {
    void **temp_v0;

    if (set_variable_tag_factory_instance == NULL) {
        temp_v0 = ui_tag_module_alloc(4);
        *temp_v0 = set_variable_tag_module_vtable;
        set_variable_tag_factory_instance = temp_v0;
    }
    return set_variable_tag_factory_instance;
}
