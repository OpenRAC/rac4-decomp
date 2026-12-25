#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 D_002232D0;
extern s32 mp_session;
extern s32 libc_strlen(u8 *);
extern void *mp_news_get_license(s32, s32);

/* Pick a valid object pointer or a default and store it at +0x260. */
void func_L00_00748DA0(u8 *obj) {
    u8 *p;
    s32 v;

    p = mp_news_get_license(*(s32 *)((u8 *)mp_session + 0x68), 0);
    if (p == 0) {
        v = D_002232D0;
    } else {
        if ((u32)libc_strlen(p) >= 0x2801) {
            v = D_002232D0;
        } else {
            *(s32 *)(obj + 0x260) = (s32)p;
            return;
        }
    }
    *(s32 *)(obj + 0x260) = v;
}
