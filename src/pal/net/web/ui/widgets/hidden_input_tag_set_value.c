/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_string.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern u32 libc_strlen(const char *);
extern char str_hidden_input_tag_cpp[];

/* Copy the property text if it fits the destination, otherwise log the error. */
void hidden_input_tag_set_value(void *owner, s32 value)
{
    char *text = (char *)value;

    if (libc_strlen(text) < 0x100) {
        web_copy_string((char *)owner + 0xB4, text, 0x100);
    } else {
        do {
            assert_fail(str_hidden_input_tag_cpp, 0x5A);
        } while (0);
    }
}
