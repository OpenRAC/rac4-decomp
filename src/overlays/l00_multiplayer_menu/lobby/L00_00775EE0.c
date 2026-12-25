#include "common.h"

typedef struct {
    u8 pad0[8];
    u32 f8;
} Type1;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[4];
    s32 f1C;
    Type1 *f20;
    u32 f24;
} Type2;

extern void func_L00_00775140(s32 *arg0);
extern void *func_L00_007756B0(Type1 *arg0, u32 arg1);

// Clear pending row flags, optionally mark the cleared rows, and finish the command.
void func_L00_00775EE0(s32 unused0, s32 unused1, s32 flag, Type2 *ctx)
{
    if (flag == 0) {
        u32 i = 0;
        s32 *rowFlags;

        if (ctx->f20->f8 != 0) {
            do {
                rowFlags = func_L00_007756B0(ctx->f20, i);
                if (*rowFlags & 4) {
                    func_L00_00775140(rowFlags);
                }
                i += 1;
            } while (i < ctx->f20->f8);
        }
        ctx->f1C = 6;
    } else {
        u32 j = 0;
        s32 *rowFlags;

        if (j < ctx->f20->f8) {
            do {
                rowFlags = func_L00_007756B0(ctx->f20, j);
                if (*rowFlags & 4) {
                    func_L00_00775140(rowFlags);
                    *rowFlags |= 2;
                }
                j += 1;
            } while (j < ctx->f20->f8);
        }
        ctx->f1C = 6;
        ctx->f14 ^= 1;
    }
    ctx->f24 = 0xFFFFFFFFU;
}
