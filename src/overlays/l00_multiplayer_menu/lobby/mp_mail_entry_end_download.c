#include "common.h"
#include "names/levels.h"


/* Clears flag 0x10 of the entry. */
void mp_mail_entry_end_download(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFFEF;
}
