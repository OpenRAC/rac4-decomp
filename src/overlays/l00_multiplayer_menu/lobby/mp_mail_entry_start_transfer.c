#include "common.h"
#include "names/levels.h"

extern s32 mp_mail_entry_start_delete(u8 *request);
extern s32 mp_mail_entry_start_download(u8 *request);
extern s32 mp_mail_entry_start_upload(u8 *request);

/* Starts the operation the entry's flags ask for (0x200, 8 or 0x40). Returns 1 only when flag 2
   is the first one set. */
s32 mp_mail_entry_start_transfer(u8 *entry)
{
    s32 result = 0;
    u32 flags = *(u32 *)entry;
    if (flags & 0x200)
        mp_mail_entry_start_delete(entry);
    else if (flags & 8)
        mp_mail_entry_start_download(entry);
    else if (flags & 2)
        result = 1;
    else if (flags & 0x40)
        mp_mail_entry_start_upload(entry);
    return result;
}
