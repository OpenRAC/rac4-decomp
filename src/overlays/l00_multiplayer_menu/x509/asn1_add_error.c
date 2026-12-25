/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void err_add_error_data(s32, s8 *, s8 *, s8 *, s8 *);
extern s8 asn1_error_address_format[];
extern s8 asn1_error_offset_format[];
extern s8 asn1_error_address_label[];
extern s8 asn1_error_offset_label[];

/* Adds two numbers (a buffer address and an offset) to the error queue as labeled text. */
void asn1_add_error(s32 address, s32 offset) {
    s8 address_text[16];
    s8 offset_text[16];

    libc_sprintf(address_text, asn1_error_address_format, address);
    libc_sprintf(offset_text, asn1_error_offset_format, offset);
    err_add_error_data(4, asn1_error_address_label, address_text, asn1_error_offset_label, offset_text);
}
