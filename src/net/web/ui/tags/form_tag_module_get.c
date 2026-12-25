/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **form_tag_module;
extern s32 D_001708B0[];

/* Returns the single form tag module, creating it on first use. */
void **form_tag_module_get(void) {
    void **module;

    if (form_tag_module == NULL) {
        module = func_01EF3654(8);
        *module = D_001708B0;
        form_tag_module = module;
    }
    return form_tag_module;
}
