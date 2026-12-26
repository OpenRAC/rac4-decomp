#include "common.h"
#include "names/levels.h"


/* Clears flag 8 of the entry and sets flag 0x10. */
void mp_mail_entry_begin_download(s32 *entry_flags) {
    *entry_flags = (*entry_flags & 0xFFFFFFF7) | 0x10;
}
