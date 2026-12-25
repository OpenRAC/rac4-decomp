#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(u64, s64);
extern void mp_news_request(void *, u8);
/* Resends the announcement request if it has been pending for 15000 ms or more. Returns 0 when
   it does, otherwise 1. */
s32 mp_news_retry(void *news) {
    s32 result = 1;
    s32 var_v0;
    if (*((u8 *)news + 0x2F88) != 0) {
        var_v0 = 1;
        if (*((u8 *)news + 0x2F89) != 0) {
            var_v0 = 1;
            if (((s32)func_0012FEB0(timer_get_ticks(), 0x24000) - *(s32 *)((u8 *)news + 0x2F8C)) >= 0x3A99) {
                *((u8 *)news + 0x2F89) = 0;
                result = 0;
                mp_news_request(news, *((u8 *)news + 0x2F8A));
                goto block_4;
            }
        }
    } else {
block_4:
        var_v0 = result;
    }
    return var_v0;
}
