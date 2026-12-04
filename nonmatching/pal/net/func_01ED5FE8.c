/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss.
 * BYTES 16/176 (8 words differ). Validates the request and dispatches a typed stack record. The callback
 * store and stack initialization are scheduled differently.
 * PAL main binds D_00169CD0, D_00169CD4, D_00169D44, and D_00169D4C to 00169D50, 00169D54, 00169DC4, and
 * 00169DCC. The callback store moved, so the position-based audit cannot compare its relocation.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED5FE8 nonmatching/pal/net/func_01ED5FE8.c
 * --diff
 */
#include "common.h"

typedef s32 (*Completion)(s32, s32);
typedef struct NetObj NetObj;
struct NetObj {
    s32 f0;
    s32 f4;
    Completion f8;
};

extern s32 D_00169CD0;
extern s32 D_00169CD4;
extern Completion D_00169D44;
extern s32 D_00169D4C[];
extern void func_01ED9358(void);
extern s32 func_01E9E8C8(s32);
struct Type1;
extern void func_01ED5F90(struct Type1 *);

s32 func_01ED5FE8(NetObj *arg0, s32 arg1)
{
    struct { s32 f0; s32 f4; void (*callback)(struct Type1 *); s32 fC; } local;
    s32 v;

    if (arg0 == NULL)
        return -0x15;
    if (arg0->f0 == 0)
        return -0x15;
    if (arg0->f8 == 0)
        return -0x15;
    if (D_00169CD0 != 1)
        return -0xF;
    if (D_00169CD4 == 0)
        return -0x10;
    local.callback = func_01ED5F90;
    local.f0 = arg0->f0;
    local.f4 = arg0->f4;
    local.fC = arg1;
    D_00169D44 = arg0->f8;
    func_01ED9358();
    D_00169D4C[0] = 0;
    v = func_01E9E8C8((s32)&local);
    D_00169CD4 = 0;
    return v == 0 ? 0 : -3;
}
