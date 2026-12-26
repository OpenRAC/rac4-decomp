/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

s32 login_tag_module_construct(s32);
s32 login_tag_module_alloc(s32);
extern s32 login_tag_factory_instance[];

/* Returns the single 8-byte object in `login_tag_factory_instance`, allocating it on first use. */
s32 login_tag_module_get(void) {
    s32 temp_v0;

    if (login_tag_factory_instance[0] == 0) {
        temp_v0 = login_tag_module_alloc(8);
        login_tag_module_construct(temp_v0);
        login_tag_factory_instance[0] = temp_v0;
    }
    return login_tag_factory_instance[0];
}
