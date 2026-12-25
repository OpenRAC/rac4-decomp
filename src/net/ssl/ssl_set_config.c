/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 D_0016A934;
extern s32 D_0016A938;
extern s32 D_0016A93C;
extern s32 D_0016A940;
extern s32 D_0016A944;
extern s32 func_01EDF418();
extern s32 func_01EDF448();
extern s32 dme_random_word();

/* Sets the library's allocation functions and two of its sizes. 0 stands for the library's own function, and a size
 * that is not above 0 leaves the old one. */
s32 ssl_set_config(s32 (*allocate)(), s32 (*release)(), s32 (*resize)(), s32 input_buffer_size, s32 output_buffer_size) {
    D_0016A934 = (s32)allocate;
    D_0016A938 = (s32)release;
    D_0016A93C = (s32)resize;
    if (allocate == 0) {
        D_0016A934 = (s32)func_01EDF418;
    }
    if (release == 0) {
        D_0016A938 = (s32)func_01EDF448;
    }
    if (resize == 0) {
        D_0016A93C = (s32)dme_random_word;
    }
    if (input_buffer_size > 0) {
        D_0016A940 = input_buffer_size;
    }
    if (output_buffer_size > 0) {
        D_0016A944 = output_buffer_size;
    }
    return 0;
}
