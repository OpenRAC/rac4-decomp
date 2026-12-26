/* cflags: -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern u8 libc_locale_conv_record[];

/* Returns the address of a fixed table, probably the locale's formatting information. */
void *libc_localeconv_r(void) {
    return libc_locale_conv_record;
}
