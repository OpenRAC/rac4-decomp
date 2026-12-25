#include "common.h"

typedef struct Type1 Type1;
extern void func_L00_00775140(s32 *arg0);
extern void *func_L00_007756B0(Type1 *arg0, u32 arg1);

struct Type1 {
    char _p0[8];
    u32 f8;
};

typedef struct Type2 {
    u8 _p0[4];
    s32 f4;
    Type1 *f8;
    u32 fC;
} Type2;

/* Clears flagged entries, optionally marks them, and records command completion. */
void func_L00_00776560(s32 unused0, s32 unused1, s32 flag, Type2 *ctx)
{
    if (flag == 0) {
        u32 i = 0;
        s32 *rowFlags;

        if (ctx->f8->f8 != 0) {
            do {
                rowFlags = func_L00_007756B0(ctx->f8, i);
                if (*rowFlags & 4) {
                    func_L00_00775140(rowFlags);
                }
                i += 1;
            } while (i < ctx->f8->f8);
        }
    } else {
        u32 j = 0;
        s32 *rowFlags;

        if (j < ctx->f8->f8) {
            do {
                rowFlags = func_L00_007756B0(ctx->f8, j);
                if (*rowFlags & 4) {
                    func_L00_00775140(rowFlags);
                    *rowFlags |= 2;
                }
                j += 1;
            } while (j < ctx->f8->f8);
        }
    }
    ctx->f4 = 6;
    ctx->fC = 0xFFFFFFFFU;
}
