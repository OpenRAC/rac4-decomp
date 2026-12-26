#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_00775190(void *);
extern void mp_mail_entry_download_done(void);
extern s32 func_L00_0076CE28(s32, void *, s32, s32, s32, void *, void *);
extern void mp_mail_entry_format_path(void *, void *);
extern s32 *mp_session;

// Prepare a callback context and dispatch it when the handler accepts it.
s32 mp_mail_entry_start_download(void *arg0) {
    u8 buffer[0x80];
    s32 result = 0;
    s32 temp = mp_session[0x40 / 4];
    mp_mail_entry_format_path(arg0, buffer);
    if ((u32)func_L00_0076CE28(temp, buffer, *(s32 *)((u8 *)arg0 + 8),
                               *(s32 *)((u8 *)arg0 + 0x14), 0x7C,
                               (void *)mp_mail_entry_download_done, arg0) != 0xFFFFFFFFU) {
        result = 1;
        func_00775190(arg0);
    }
    return result;
}
