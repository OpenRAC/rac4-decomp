#include "common.h"
#include "names/levels.h"


/* Clears flag 0x200 of the entry and sets flag 0x400. */
void mp_mail_entry_begin_delete(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFDFF) | 0x400;
}
