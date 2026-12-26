/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void mpeg_error(void *, void *);
extern u8 str_unknown_extension[];

/* Reports the decoder error message at `str_unknown_extension`. */
void mpeg_unknown_extension(void *arg0) {
    mpeg_error(arg0, str_unknown_extension);
}
