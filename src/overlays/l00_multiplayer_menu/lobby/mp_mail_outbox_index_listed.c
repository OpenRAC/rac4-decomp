#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sscanf(void *, const char *, ...);
extern u8 str_msgs_u_out_idx[];
/* Read callback for the two index files: keeps the one with the newer sequence number at +0x98.
   With no more files it moves the command to state 1 if none was found, else 3. */
void mp_mail_outbox_index_listed(s32 unused0, u8 *file, s32 unused2, u8 *command) {
    u32 a;
    u32 slot;
    s32 v;
    (void)unused0;
    (void)unused2;
    if (file != 0) {
        if ((libc_sscanf(file, (const char *)str_msgs_u_out_idx, &a, &slot) ^ 2) == 0 && slot < 2 &&
            (*((u8 *)command + 0x10) == 0 || *(u32 *)(file + 0x98) > *(u32 *)(command + 0x30))) {
            *(u32 *)(command + 0x14) = slot;
            *((u8 *)command + 0x10) = 1;
            *(u32 *)(command + 0x30) = *(u32 *)(file + 0x98);
        }
    } else {
        if (*(s32 *)(command + 0x14) == -1) {
            *(s32 *)(command + 0x1C) = 1;
        } else {
            *(s32 *)(command + 0x1C) = 3;
        }
    }
}
