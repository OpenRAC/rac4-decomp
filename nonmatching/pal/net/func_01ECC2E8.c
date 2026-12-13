/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 1/292 (1 words differ).
 * First differing word at +0x44.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01ECC2E8 nonmatching/pal/net/func_01ECC2E8.c --diff
 */
#include "common.h"
typedef struct { u8 pad[3]; u8 group; } Ent;
typedef struct { u8 pad[0x100]; u32 count; u8 rest[0x74]; s32 *groups; } Table;
typedef struct { u8 pad[0x404]; s32 id; s32 f408; u8 rest[0x54]; s32 f460; } NetGroupIndexContext;
typedef struct {
    NetGroupIndexContext *obj;
    u8 f4, pad[3];
    s32 sub, id;
    u8 rest[0x24];
    s32 f34, f38;
    u8 *data;
} Req_40;
typedef struct { u8 data[0x30]; } Res_30;
extern Table *D_00167FB8;
extern NetGroupIndexContext *D_001B7410;
extern Ent *func_01EC9A08(u32);
extern int func_01EC9B08(s32 *, NetGroupIndexContext *);
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);

void func_01ECC2E8(s32 id, u32 index) {
    Req_40 q;
    Res_30 res;
    s32 group;
    u8 data[1];
    Ent *entry;
    NetGroupIndexContext *ctx;
    if (index >= D_00167FB8->count) return;
    ctx = D_001B7410;
    if (!ctx) return;
    entry = func_01EC9A08(index);
    if (!entry) return;
    if (func_01EC9B08(&group, ctx)) return;
    if ((u32)group >= 256) return;
    if (D_00167FB8->groups[entry->group] && ctx->id != group && id == -1) id = group;
    data[0] = index;
    func_0011A518(&q, 0, sizeof(q));
    q.obj = ctx;
    q.f4 = 80;
    q.id = id;
    q.f34 = ctx->f460;
    q.data = data;
    q.sub = 5;
    q.f38 = 1;
    func_01EA1270(&q, &res, 0);
}
