#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006D7838 (src/levels/39_multiplayer_menu/L39_006D4ED8.c, GPL-3.0), the same code in both games. */

s32 timer_get_ticks(void);
long func_0012FEB0(s32, long);
void func_L00_00772C60(void *);
/* Times out a pending city list request after 15001 ticks and sends it again; returns 0 when
   that happens. */
s32 mp_cities_retry(u8 *cities) {
    s32 ok = 1;
    if (cities[0] != 0) {
        s32 now = func_0012FEB0(timer_get_ticks(), 0x24000);
        if (now - *(s32 *)(cities + 4) >= 0x3A99) {
            cities[0] = 0;
            func_L00_00772C60(cities);
            ok = 0;
        }
    }
    return ok;
}
extern s32 timer_get_ticks(void);
extern long func_0012FEB0(s32, long);
s32 mp_cities_retry(u8 *);
