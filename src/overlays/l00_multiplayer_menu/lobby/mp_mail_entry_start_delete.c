#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_00775158(s32 *);
extern u32 func_L00_0076CDB0(s32, void *, void *, s32 *);
extern void mp_mail_entry_format_path(s32 *arg0, u8 *arg1);
extern u8 *mp_session;
extern void mp_mail_entry_delete_done(void);

// Format a message into a stack buffer and submit it; return 1 when the submit did not fail.
s32 mp_mail_entry_start_delete(s32 *arg0) {
    u8 buf[0x80];
    s32 result = 0;
    s32 handle = *(s32 *)(mp_session + 0x40);
    mp_mail_entry_format_path(arg0, buf);
    if (func_L00_0076CDB0(handle, buf, mp_mail_entry_delete_done, arg0) != 0xFFFFFFFF) {
        result = 1;
        func_00775158(arg0);
    }
    return result;
}
