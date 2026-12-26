/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
extern void libc_memset(void *, s32, s32);
extern void *web_copy_string(void *, const void *, s32);
extern void form_tag_reset_radio_groups(void *);
extern char str_form_tag[];

/* Sets a form tag's defaults: its tag name, empty strings and empty lists of controls. */
void form_tag_set_defaults(u8 *form) {
    web_copy_string(form + 0x38, str_form_tag, 0x40);
    libc_memset(form + 0xD0, 0, 0x100);
    libc_memset(form + 0x1D0, 0, 0x100);
    libc_memset(form + 0x2E4, 0, 0x6100);
    libc_memset(form + 0x63E4, 0, 0x100);
    libc_memset(form + 0x64E4, 0, 0x100);
    libc_memset(form + 0x65E4, 0, 0x100);
    libc_memset(form + 0x66E8, 0, 0x100);
    libc_memset(form + 0x67E8, 0, 0x100);
    libc_memset(form + 0x68E8, 0, 0x100);
    *(s32 *)(form + 0x66E4) = 0;
    *(s32 *)(form + 0xB4) = 0;
    *(s32 *)(form + 0x2DC) = 1;
    *(s32 *)(form + 0xB8) = 0;
    *(s32 *)(form + 0xBC) = 0;
    *(s32 *)(form + 0xC0) = 0;
    *(s32 *)(form + 0xC4) = 0;
    *(s32 *)(form + 0xC8) = 0;
    *(s32 *)(form + 0xCC) = 0;
    *(s32 *)(form + 0x10) = 0;
    *(s32 *)(form + 0x8) = 0;
    *(s32 *)(form + 0x2D0) = 0;
    *(s32 *)(form + 0x2D4) = 0;
    *(s32 *)(form + 0x2D8) = 0;
    *(s32 *)(form + 0x2E0) = 0;
    *(s32 *)(form + 0x69E8) = 0;
    form_tag_reset_radio_groups(form);
}
