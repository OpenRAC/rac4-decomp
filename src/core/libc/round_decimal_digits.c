#include "common.h"
#include "names/core.h"

/* Rounds a string of decimal digits to length - 1 digits using its last digit, propagating the
   carry through nines. Returns 0 if the carry runs out of digits (overflow), otherwise 1. */
s32 round_decimal_digits(s8 *digits, s32 length) {
    s8 *p;
    if (length > 0) {
        length--;
        p = digits + length;
        if (*p >= '5') {
            do {
                *p = '0';
                length--;
                p--;
            } while (length > 0 && *p == '9');
            digits += length;
            if (*digits == '9') return 0;
            *digits = (u8)*digits + 1;
        }
    }
    return 1;
}
