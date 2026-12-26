/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

/* Clears flag 2 of the entry and sets flag 4. */
void mp_mail_entry_begin_save(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFFD) | 4;
}
