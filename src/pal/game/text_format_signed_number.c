#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 language_setting[];
extern char D_0021F5E8[];
extern char D_0021F5F0[];
extern char text_signed_thousands_format[];
extern char text_signed_millions_format[];
extern char D_0021F620[];
extern char signed_number_billions_format[];
extern char D_003D12B8[];
extern s32 libc_sprintf(char *, const char *, ...);

/* Writes a number with its sign and groups of three digits; language 4 has its own separator. */
void text_format_signed_number(char *buf, s32 value, s32 show_plus) {
    s32 sign;

    if (value >= 0) {
        sign = show_plus ? '+' : ' ';
    } else {
        sign = '-';
    }
    value = abs_asm(value);
    if (value < 1000) {
        libc_sprintf(buf, D_0021F5E8, sign, value);
    } else if (value < 1000000) {
        if (language_setting[0] == 4) {
            libc_sprintf(buf, D_0021F5F0, sign, value / 1000, value % 1000);
        } else {
            libc_sprintf(buf, text_signed_thousands_format, sign, value / 1000, value % 1000);
        }
    } else if (value < 1000000000) {
        if (language_setting[0] == 4) {
            libc_sprintf(buf, text_signed_millions_format, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
        } else {
            libc_sprintf(buf, D_0021F620, sign, value / 1000000, value % 1000000 / 1000, value % 1000);
        }
    } else {
        if (language_setting[0] == 4) {
            libc_sprintf(buf, signed_number_billions_format, sign, value / 1000000000, value % 1000000000 / 1000000,
                          value % 1000000 / 1000, value % 1000);
        } else {
            libc_sprintf(buf, D_003D12B8, sign, value / 1000000000, value % 1000000000 / 1000000,
                          value % 1000000 / 1000, value % 1000);
        }
    }
}
