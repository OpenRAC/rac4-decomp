/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_004F9C00. */
#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    s32 length;
    s32 type;
    char *data;
} Asn1String;

extern s32 asn1_utctime_field_min[8];
extern s32 asn1_utctime_field_max[8];

/* Returns 1 when the string is a valid UTCTime (type 0x17, two-digit fields in range, optional
   seconds, Z or +/-HHMM), else 0. */
s32 ASN1_UTCTIME_check(s32 utc_time) {
    Asn1String *time = (Asn1String *)utc_time;
    char *text;
    s32 value, i, length, offset;

    if (time->type != 0x17) {
        return 0;
    }
    length = time->length;
    text = time->data;
    offset = 0;
    if (length < 11) {
        goto err;
    }
    for (i = 0; i < 6; i++) {
        if ((i == 5) && ((text[offset] == 'Z') || (text[offset] == '+') || (text[offset] == '-'))) {
            i++;
            break;
        }
        if ((text[offset] < '0') || (text[offset] > '9')) {
            goto err;
        }
        value = text[offset] - '0';
        if (++offset > length) {
            goto err;
        }
        if ((text[offset] < '0') || (text[offset] > '9')) {
            goto err;
        }
        value = (value * 10) + text[offset] - '0';
        if (++offset > length) {
            goto err;
        }
        if ((value < asn1_utctime_field_min[i]) || (value > asn1_utctime_field_max[i])) {
            goto err;
        }
    }
    if (text[offset] == 'Z') {
        offset++;
    } else if ((text[offset] == '+') || (text[offset] == '-')) {
        offset++;
        if (offset + 4 > length) {
            goto err;
        }
        for (i = 6; i < 8; i++) {
            if ((text[offset] < '0') || (text[offset] > '9')) {
                goto err;
            }
            value = text[offset] - '0';
            offset++;
            if ((text[offset] < '0') || (text[offset] > '9')) {
                goto err;
            }
            value = (value * 10) + text[offset] - '0';
            if ((value < asn1_utctime_field_min[i]) || (value > asn1_utctime_field_max[i])) {
                goto err;
            }
            offset++;
        }
    }
    return (offset == length);
err:
    return 0;
}
