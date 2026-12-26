/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 ERR_put_error(s32, s32, s32, s32, s32);

typedef struct {
    s32 type;
    s64 value;
    s32 length;
} NameEntryRecord __attribute__((aligned(16)));

extern s64 (*ssl_method_unpack_name_entry)(void *, NameEntryRecord *, NameEntryRecord *);

/* Asks the installed method for the two records of a name entry and copies their type, value and
   flag fields to the outputs that are not null. Returns the method result, or 0 with an SSL
   error when none is installed. */
s64 ssl_unpack_name_entry(void *entry, s32 *out_first_type, s32 *out_first_length, s64 *out_first_value, s32 *out_second_type, s32 *out_second_length, s64 *out_second_value) {
    NameEntryRecord first;
    NameEntryRecord second;
    s64 result;

    if (ssl_method_unpack_name_entry == 0) {
        ERR_put_error(26, 123, 14, 0, 0);
        return 0;
    }

    result = ssl_method_unpack_name_entry(entry, &first, &second);
    if (result == 1) {
        if (out_first_type != 0) {
            *out_first_type = first.type;
        }
        if (out_first_length != 0) {
            *out_first_length = first.length;
        }
        if (out_first_value != 0) {
            *out_first_value = first.value;
        }
        if (out_second_type != 0) {
            *out_second_type = second.type;
        }
        if (out_second_length != 0) {
            *out_second_length = second.length;
        }
        if (out_second_value != 0) {
            *out_second_value = second.value;
        }
    }

    return result;
}
