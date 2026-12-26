/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 libc_ctype_table_short[];

typedef struct {
    s32 number;
    s32 digit_limit;
    s8 separator;
} TimeField;

// Parses the digits of str into up to max table entries (f0 value, f4 digit limit, f8 key), returning how many were filled.
s32 crypto_time_parse_fields(s8 *str, s32 len, TimeField *table, s32 max) {
    s32 count = 0;
    s32 pos = 0;
    s32 c;
    s32 k;
    s32 sum;

    while (count < max && pos < len && (c = str[pos++]) != 0) {
        if (!(libc_ctype_table_short[c] & 4)) {
            if (table[count].separator == 0 || table[count].separator == c) {
                table[count].separator = c;
                k = 0;
                table[count].number = 0;
            } else {
                goto done;
            }
        } else {
            k = 1;
            table[count].number = c - 0x30;
        }
        while (k < table[count].digit_limit) {
            if (pos >= len) {
                goto done;
            }
            c = str[pos++];
            if (c == 0) {
                goto done;
            }
            if (!(libc_ctype_table_short[c] & 4)) {
                goto done;
            }
            k++;
            sum = table[count].number * 10 - 0x30;
            table[count].number = sum + c;
        }
        count++;
    }
done:
    return count;
}
