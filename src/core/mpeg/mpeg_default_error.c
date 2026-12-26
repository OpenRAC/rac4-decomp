/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

s32 kprintf(void *, s32);
extern s32 str_mpeg_error[];

/* Prints message `message` through kprintf using the format at `str_mpeg_error`. */
void mpeg_default_error(s32 message) {
    kprintf(str_mpeg_error, message);
}
