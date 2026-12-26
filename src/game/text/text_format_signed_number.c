#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern char text_signed_number_format[];
extern char text_signed_thousands_format[];
extern char text_signed_millions_format[];
extern char signed_number_billions_format[];
extern s32 libc_sprintf(char *, const char *, ...);

/* Writes value as a sign (a space or + when not negative) and digits in groups of three. */
void text_format_signed_number(char *buf, s32 value, s32 show_plus)
{
    s32 sign;

    if (value >= 0) {
        sign = show_plus ? '+' : ' ';
    } else {
        sign = '-';
    }
    value = abs_asm(value);
    if (value < 1000) {
        libc_sprintf(buf, text_signed_number_format, sign, value);
    } else if (value < 1000000) {
        libc_sprintf(buf, text_signed_thousands_format, sign, value / 1000, value % 1000);
    } else if (value < 1000000000) {
        libc_sprintf(buf, text_signed_millions_format, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
    } else {
        libc_sprintf(buf, signed_number_billions_format, sign, value / 1000000000, value % 1000000000 / 1000000,
                      value % 1000000 / 1000, value % 1000);
    }
}
