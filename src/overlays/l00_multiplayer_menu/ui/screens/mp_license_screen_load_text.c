#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 mp_license_default_text;
extern s32 mp_session;
extern s32 libc_strlen(u8 *);
extern void *mp_news_get_license(s32, s32);

/* Pick a valid object pointer or a default and store it at +0x260. */
void mp_license_screen_load_text(u8 *obj) {
    u8 *p;
    s32 v;

    p = mp_news_get_license(*(s32 *)((u8 *)mp_session + 0x68), 0);
    if (p == 0) {
        v = mp_license_default_text;
    } else {
        if ((u32)libc_strlen(p) >= 0x2801) {
            v = mp_license_default_text;
        } else {
            *(s32 *)(obj + 0x260) = (s32)p;
            return;
        }
    }
    *(s32 *)(obj + 0x260) = v;
}
