#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char *libc_strncpy(char *, char *, s32);
extern char mp_unread_message_label_saved_text[];
void *mp_unread_message_label = 0;

/* Swaps the global owner for arg0, calling the old owner's hook and copying the new owner's value into `mp_unread_message_label_saved_text`. */
void *mp_unread_message_label_set(void *arg0) {
    void *temp;

    temp = mp_unread_message_label;
    if (temp != 0) {
        (*(void (**)(void *, char *))((u8 *)*(void **)((u8 *)temp + 0x58) + 0xE8))(temp, mp_unread_message_label_saved_text);
    }
    if (arg0 != 0) {
        libc_strncpy(mp_unread_message_label_saved_text, (*(char *(**)(void *))((u8 *)*(void **)((u8 *)arg0 + 0x58) + 0xF4))(arg0), 0xC8);
        mp_unread_message_label_saved_text[0xC7] = 0;
    }
    mp_unread_message_label = arg0;
    return temp;
}
