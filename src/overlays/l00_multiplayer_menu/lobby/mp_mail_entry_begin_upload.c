#include "common.h"
#include "names/levels.h"


/* Clears flag 0x40 of the entry and sets flag 0x80. */
void mp_mail_entry_begin_upload(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFBF) | 0x80;
}
