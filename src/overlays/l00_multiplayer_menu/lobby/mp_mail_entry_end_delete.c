#include "common.h"
#include "names/levels.h"


/* Clears flag 0x400 of the entry. */
void mp_mail_entry_end_delete(s32 *entry_flags) {
    *entry_flags &= 0xFFFFFBFF;
}
