/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 buttons[0x100];
    char name[0x80];
    s32 button_count;
} RadioGroup;

typedef struct {
    u8 pad0[0x2E4];
    RadioGroup entry[64];
} FormTag;

extern s32 libc_memset(void *, s32, s32);
extern char *libc_strcpy(char *, char *);
extern char str_unset[];

/* Resets the 64 entries: zeroes each one's buffer, gives it the default name and clears its value. row is obj moved on by i entries. */
void form_tag_reset_radio_groups(FormTag *obj) {
    s32 i;

    for (i = 0; i < 64; i++) {
        FormTag *row = (FormTag *)(i * sizeof(RadioGroup) + (u32)obj);

        libc_memset(row->entry[0].buttons, 0, sizeof(row->entry[0].buttons));
        libc_strcpy(row->entry[0].name, str_unset);
        obj->entry[i].button_count = 0;
    }
}
