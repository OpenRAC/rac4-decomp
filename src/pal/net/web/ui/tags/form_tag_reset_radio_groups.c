/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct {
    char buttons[0x100];
    char name[0x80];
    s32 button_count;
} RadioGroup;

typedef struct {
    u8 f0[0x2E4];
    RadioGroup f2E4[64];
} Type2;

extern void *libc_memset(void *, s32, u32);
extern char *libc_strcpy(char *, const char *);
extern char str_unset_pal[];

// Clear the 64 records: zero the first buffer, copy the default text into the second and reset the counter.
void form_tag_reset_radio_groups(Type2 *arg0)
{
    s32 i;

    for (i = 0; i < 64; i++) {
        libc_memset((void *)(i * 0x184 + (u32)arg0 + 0x2E4), 0, 0x100);
        libc_strcpy((char *)(i * 0x184 + (u32)arg0 + 0x3E4), str_unset_pal);
        arg0->f2E4[i].button_count = 0;
    }
}
