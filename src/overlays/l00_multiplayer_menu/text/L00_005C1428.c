#include "common.h"
#include "names/levels.h"

extern void charset_setup_mp(void);
extern s32 func_005BD768(u8 *p, s32 off, s32 *out);
extern s32 charset_to_ucs2_char_mp(s32 v);
extern void func_L00_005C1428(u8 *, u8 *);

/* from rac3-decomp's func_L39_00595570 */
void func_L00_005C1428(u8 *src, u8 *dst) {
    s32 tmp = 0;
    s32 i = 0;
    s32 o = 0;
    s32 r;
    charset_setup_mp();
    if (src[0] != 0) {
        do {
            i += func_005BD768(src, i, &tmp);
            i++;
            r = charset_to_ucs2_char_mp(tmp);
            dst[o] = r >> 8;
            o++;
            dst[o] = r;
            o++;
        } while (src[i] != 0);
    }
    dst[o] = 0;
    o++;
    dst[o] = 0;
}
