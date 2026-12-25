/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

void **func_01EF3654(s32);
extern void **radio_input_tag_module;
extern s32 D_00170790[];

/* Returns the single radio input tag module, creating it on first use. */
void **radio_input_tag_module_get(void) {
    void **module;

    if (radio_input_tag_module == NULL) {
        module = func_01EF3654(4);
        *module = D_00170790;
        radio_input_tag_module = module;
    }
    return radio_input_tag_module;
}
