/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* C adapted from rac3-decomp func_L39_004CB8D0 */

typedef struct Type2 Type2;

typedef struct {
    u8 pad0[0x1C];
    Type2 *f1C;
    u8 pad20[0xC];
    void *f2C;
    u8 pad30[0x3C];
    s32 f6C;
} Type1;

extern char D_004ACE68[];
extern void *func_L00_004F8A38(Type2 *table, void *key);
extern s32 func_L00_004FAAC0(s32, s32, s32, s32);
extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern s32 func_L00_004FFD68(Type1 *, s32, s32, void *);
extern s32 func_L00_005078A8(void *, void *);
extern void func_L00_00507938(void *);
extern void func_L00_00507CE0(void *, void *);

/* Adds a session and removes old entries if the cache exceeds its limit. */
s32 func_L00_005076D0(Type1 *ctx, u8 *c)
{
    s32 ret = 0;
    void *s;

    func_L00_004FAAF0(c + 0x98, 1, 0xE, D_004ACE68, 0x119);
    func_L00_004FAAC0(9, 0xC, (s32)D_004ACE68, 0x11B);
    s = func_L00_004F8A38(ctx->f1C, c);
    if (s == 0) {
        func_L00_00507CE0(ctx, c);
    }
    if (s != 0) {
        func_L00_00507938(s);
        ret = 0;
    } else {
        ret = 1;
        if (func_L00_004FFD68(ctx, 0x2B, 0, 0) > 0) {
            while (func_L00_004FFD68(ctx, 0x14, 0, 0) > func_L00_004FFD68(ctx, 0x2B, 0, 0)) {
                void *t = ctx->f2C;
                if (t != 0) {
                    if (!func_L00_005078A8(ctx, t)) {
                        break;
                    }
                    ctx->f6C++;
                }
            }
        }
    }
    func_L00_004FAAC0(0xA, 0xC, (s32)D_004ACE68, 0x13F);
    return ret;
}
