#include "common.h"
#include "names/levels.h"


/* Clears flag 0x80 of the entry. */
void mp_mail_entry_end_upload(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFF7F;
}
