#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
s32 libc_strlen(void *);
void *libc_strncpy(void *, void *, s32);
void func_005C17B0(void *, void *, s32);
extern void *mp_session;
/* Reply callback for a license part: appends the decoded text and ends the wait on the last
   part, or clears the text on an error status. */
void mp_news_license_part(void *reply) {
    u8 *news = *(u8 **)((u8 *)mp_session + 0x68);
    s32 status = *(s32 *)((u8 *)reply + 0x18);
    *(s32 *)(news + 0x64) = status;
    if (status != 0) {
        news[0x6C] = 0;
    } else {
        u8 text[0x200];
        s32 text_length;
        s32 offset;
        func_005C17B0(text, (u8 *)reply + 0x1C, 0x100);
        text_length = libc_strlen(text);
        offset = *(s32 *)(news + 0x68) + 0x6C;
        libc_strncpy(news + offset, text, text_length);
        if (*((u8 *)reply + 0x11C) == 0) {
            *(s32 *)(news + 0x68) += text_length;
            return;
        }
    }
    news[0x60] = 0;
}
