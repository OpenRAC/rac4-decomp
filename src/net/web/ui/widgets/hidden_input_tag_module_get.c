/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **ui_tag_module_alloc(s32);
extern void **hidden_input_tag_factory_instance;
extern s32 hidden_input_tag_module_vtable[];

/* Returns the single 4-byte factory object with the virtual table `hidden_input_tag_module_vtable`, creating it in
   `hidden_input_tag_factory_instance` on first use. */
void **hidden_input_tag_module_get(void) {
    void **factory;

    if (hidden_input_tag_factory_instance == NULL) {
        factory = ui_tag_module_alloc(4);
        *factory = hidden_input_tag_module_vtable;
        hidden_input_tag_factory_instance = factory;
    }
    return hidden_input_tag_factory_instance;
}
