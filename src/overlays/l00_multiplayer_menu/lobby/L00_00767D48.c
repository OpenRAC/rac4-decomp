#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern void libc_memset(void *, s32, s32);
extern void libc_strcpy(void *, void *);
extern void func_0015B568(void);
extern void func_005C17B0(void *, void *, s32);
extern void func_L00_00767CE0(s32 dest, s32 values);
extern char D_002217F0[];
extern s32 mp_session;
extern char D_172160[];

/* Reply handler for the clan information request: when the result at +0x18 is set, clears the
   clan record and the stored clan in the network state. Otherwise copies the clan id, name,
   leader flag, three tag words and member value from the reply into both, then clears the busy
   flag. */
void func_L00_00767D48(u8 *reply) {
    u8 name[16];
    s32 value;
    s32 *account_id;
    u8 *clan;

    value = *(s32 *)(reply + 0x18);
    clan = *(u8 **)((u8 *)mp_session + 0x3C);
    account_id = *(s32 **)((u8 *)mp_session + 0x34);
    *(s32 *)(clan + 0x5C) = value;
    if (value != 0) {
        u8 *tbl = (u8 *)D_172160;
        *(s32 *)(tbl + 0xD8) = -1;
        *(s32 *)clan = -1;
        libc_strcpy(clan + 4, D_002217F0);
        libc_strcpy(tbl + 0xDC, D_002217F0);
        clan[0x30] = 0;
        tbl[0xFD] = 0;
        clan[0x31] = 0;
        libc_memset(clan + 0x24, 0, 0xC);
        *(s32 *)(clan + 0x34) = -1;
        clan[0x38] = (u8)D_002217F0[0];
        *(s32 *)(tbl + 0x184) = -1;
        tbl[0x144] = 0;
        tbl[0x181] = 0;
        func_0015B568();
    } else {
        u8 *tbl = (u8 *)D_172160;
        value = *(s32 *)(reply + 0x1C);
        *(s32 *)(tbl + 0xD8) = value;
        *(s32 *)clan = value;
        func_005C17B0(name, reply + 0x24, 0x10);
        libc_strcpy(clan + 4, name);
        libc_strcpy(tbl + 0xDC, name);
        if (*(s32 *)(reply + 0x44) == *account_id) {
            clan[0x30] = 1;
            tbl[0xFD] = 1;
        } else {
            clan[0x30] = 0;
            tbl[0xFD] = 0;
        }
        func_L00_00767CE0((s32)(reply + 0x68), (s32)(clan + 0x24));
        *(s32 *)(clan + 0x34) = *(s32 *)(reply + 0x44);
        libc_strcpy(clan + 0x38, reply + 0x48);
    }
    clan[0x58] = 0;
}
