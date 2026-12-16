/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 state;
    u8 pad04[0x14C];
    u8 first[0x60], second[0x60];
} Context;
extern s32 func_01EE0190(Context *, u8 *, u32);
extern s32 func_01EE0430(Context *, u8 *, u32);
extern s32 func_01EE0340(Context *, u8 *, u32);
extern s32 func_01EE03B8(void *, u8 *, u32);
extern void func_0011EAA0(char *, s32, char *);
extern void func_01EB1C60(void *, u8 *, u32);
extern void func_01EAEA48(u8 *, u8 *, u32);
extern char D_00199FA8__pal[], D_0019A188__pal[], D_0019A190__pal[], D_0019A1A8__pal[];

/* Dispatch a sequence of framed records and update both running digests. */
s32 func_01EDFE90__pal(Context *ctx, u8 *p, u32 size)
{
    u32 total = 0;
    if (size < 4)
        return -2;
    while (total < size) {
        u8 *record = p;
        u32 length, used;
        u32 type = record[0];
        p = record + 4;
        total += 4;
        length = record[1];
        length <<= 8;
        length += record[2];
        length <<= 8;
        length += record[3];
        if (total + length > size)
            return -2;
        used = length;
        switch (type) {
        case 2:
            used = func_01EE0190(ctx, p, length);
            break;
        case 11:
            used = func_01EE0430(ctx, p, length);
            break;
        case 14:
            used = func_01EE0340(ctx, p, length);
            break;
        case 20:
            if (!func_01EE03B8(ctx, p, length)) {
                if (ctx->state == 17)
                    ctx->state = 19;
                else if (ctx->state == 20)
                    ctx->state = 21;
                else
                    func_0011EAA0(D_00199FA8__pal, 0x35E, D_0019A188__pal);
            } else
                func_0011EAA0(D_00199FA8__pal, 0x364, D_0019A188__pal);
            break;
        case 0:
        case 1:
        case 12:
        case 13:
        case 16:
        default:
            break;
        }
        if (used != length)
            func_0011EAA0(D_00199FA8__pal, 0x369, D_0019A190__pal);
        p += used;
        total += used;
        func_01EB1C60(ctx->second, record, p - record);
        func_01EAEA48(ctx->first, record, p - record);
    }
    if (total != size)
        func_0011EAA0(D_00199FA8__pal, 0x377, D_0019A1A8__pal);
    return total;
}
