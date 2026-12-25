/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct {
    s32 f0;
    s64 f8;
    s32 f10;
} Type1 __attribute__((aligned(16)));

extern s64 (*ssl_method_unpack_name_entry)(void *, Type1 *, Type1 *);

/* Asks the installed method for the two records of a name entry and copies their type, value and
   flag fields to the outputs that are not null. Returns the method result, or 0 with an SSL
   error when none is installed. */
s64 func_L00_004F7D98(void *entry, s32 *out_first_type, s32 *out_first_length, s64 *out_first_value, s32 *out_second_type, s32 *out_second_length, s64 *out_second_value) {
    Type1 first;
    Type1 second;
    s64 result;

    if (ssl_method_unpack_name_entry == 0) {
        ERR_put_error(26, 123, 14, 0, 0);
        return 0;
    }

    result = ssl_method_unpack_name_entry(entry, &first, &second);
    if (result == 1) {
        if (out_first_type != 0) {
            *out_first_type = first.f0;
        }
        if (out_first_length != 0) {
            *out_first_length = first.f10;
        }
        if (out_first_value != 0) {
            *out_first_value = first.f8;
        }
        if (out_second_type != 0) {
            *out_second_type = second.f0;
        }
        if (out_second_length != 0) {
            *out_second_length = second.f10;
        }
        if (out_second_value != 0) {
            *out_second_value = second.f8;
        }
    }

    return result;
}
