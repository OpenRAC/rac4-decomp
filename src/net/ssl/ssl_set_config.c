/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 ssl_allocate_callback;
extern s32 ssl_free_callback;
extern s32 ssl_random_word_callback;
extern s32 ssl_input_buffer_size;
extern s32 ssl_output_buffer_size;
extern s32 ssl_default_alloc();
extern s32 ssl_default_free();
extern s32 dme_random_word();

/* Sets the library's allocation functions and two of its sizes. 0 stands for the library's own function, and a size
 * that is not above 0 leaves the old one. */
s32 ssl_set_config(s32 (*allocate)(), s32 (*release)(), s32 (*resize)(), s32 input_buffer_size, s32 output_buffer_size) {
    ssl_allocate_callback = (s32)allocate;
    ssl_free_callback = (s32)release;
    ssl_random_word_callback = (s32)resize;
    if (allocate == 0) {
        ssl_allocate_callback = (s32)ssl_default_alloc;
    }
    if (release == 0) {
        ssl_free_callback = (s32)ssl_default_free;
    }
    if (resize == 0) {
        ssl_random_word_callback = (s32)dme_random_word;
    }
    if (input_buffer_size > 0) {
        ssl_input_buffer_size = input_buffer_size;
    }
    if (output_buffer_size > 0) {
        ssl_output_buffer_size = output_buffer_size;
    }
    return 0;
}
