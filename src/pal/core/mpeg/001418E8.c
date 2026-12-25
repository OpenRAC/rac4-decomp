/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    s32 f0;
    u8 pad4[0xA8 - 0x4];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    u8 padC0[0xE8 - 0xC0];
    s32 fE8;
    u32 fEC;
    u8 padF0[0x184 - 0xF0];
    s32 f184;
    u8 pad188[0x834 - 0x188];
    s32 f834;
    u8 pad838[0x858 - 0x838];
    s32 f858;
    u8 pad85C[0x878 - 0x85C];
    s32 f878;
} X;
typedef struct {
    u8 pad0[0x40];
    X *f40;
} Obj;

extern char D_00195610[];
extern char D_00195650[];
extern char D_00195690[];
extern void mpeg_error_format(void *s, char *fmt, int x);
extern void kprintf(char *fmt, ...);
extern s32 mpeg_read_headers_until_picture(X *p);
extern s32 mpeg_output_held_picture(u8 *arg0);
/* Both dispatch targets pass a status back through v0. */
extern s32 mpeg_decode_or_skip(Obj *p, s32 b, s32 c);

/* Runs `mpeg_read_headers_until_picture` on o->f40 and dispatches each result until done; -1 on error, 1 when finished. */
s32 func_001418E8__pal(Obj *o)
{
    X *x = o->f40;
    s32 r = 1;
    s32 res = 0;

    x->f0 = 0;
    if (x->fEC & 0x3F) {
        mpeg_error_format(x, D_00195610, x->fEC);
        return -1;
    }
    if (x->f878 != 0) {
        kprintf(D_00195650);
        return -1;
    }
    x->f834 = 0;
    do {
        if (res != -1) {
            do {
                r = mpeg_read_headers_until_picture(x);
                if (r < 0) {
                    return -1;
                }
                if (r == 0) {
                    break;
                }
                if (x->f184 == x->fE8) {
                    break;
                }
            } while (x->f858 != 0);
        }
        switch (r) {
        case 0:
            mpeg_output_held_picture((u8 *)o);
            x->f0 = 1;
            break;
        case 1:
            x->fBC = 0;
            x->fB8 = 0;
            x->fB4 = 0;
            res = mpeg_decode_or_skip(o, 0, x->fA8);
            x->fB4++;
            break;
        case 2:
            res = mpeg_decode_or_skip(o, x->fB8, x->fAC);
            x->fB8++;
            break;
        case 3:
        case 4:
            res = mpeg_decode_or_skip(o, x->fBC, x->fB0);
            x->fBC++;
            break;
        }
        if (x->f878 != 0) {
            kprintf(D_00195690);
            return -1;
        }
        if (x->f834 != 0) {
            return 1;
        }
    } while (x->f0 == 0);
    return 1;
}
