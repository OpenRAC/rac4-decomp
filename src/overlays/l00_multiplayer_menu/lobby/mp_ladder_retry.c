#include "common.h"
#include "names/core.h"
#include "names/levels.h"

s64 timer_get_ticks(void);
long func_0012FEB0(s64, long);
void mp_ladder_request_page(void *, s32, s32, s32);
extern s64 timer_get_ticks(void);
extern long func_0012FEB0(s64, long);

/* Times out a pending ladder page request after 15001 ticks and sends it again; returns 0 when
   that happens. From rac3-decomp's func_L39_006D66B8. */
s32 mp_ladder_retry(void *ladder) {
    s32 ok;
    s32 now;
    ok = 1;
    if (*(u8 *)ladder != 0) {
        if (*(u8 *)((u8 *)ladder + 0x8) != 0) {
            s64 temp_a0;
            temp_a0 = timer_get_ticks();
            now = (s32) func_0012FEB0(temp_a0, 0x24000);
            if ((now - *(s32 *)((u8 *)ladder + 0xC)) >= 0x3A99) {
                *(u8 *)((u8 *)ladder + 0x8) = 0;
                ok = 0;
                mp_ladder_request_page(ladder, *(s32 *)((u8 *)ladder + 0x5C), *(s32 *)((u8 *)ladder + 0x60), 1);
            }
        }
    }
    return ok;
}
