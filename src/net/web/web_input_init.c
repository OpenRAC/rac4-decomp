/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[8]; s32 default_codes[26]; s32 active_codes[26]; void *methods; } WebInput;
extern char web_input_vtable[];
/* Constructs an input mapping: clears its two tables of 26 button codes. */
void web_input_init(WebInput *input) {
    u32 i;
    input->methods = web_input_vtable;
    for (i = 0; i < 26; i++) {
        input->active_codes[i] = 0;
        input->default_codes[i] = 0;
    }
}
