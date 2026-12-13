/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 0/232 after relocation masking. Interface or input assumptions under review.
 * Resolve the result type with the direct caller and stored callback. The current declarations disagree.
 * Reproduce with python3 tools/check_func.py --version pal func_01ED2BB8 nonmatching/pal/net/func_01ED2BB8.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x474];
    void *handle;
} Context;
typedef struct {
    Context *ctx;
    u8 type;
    s32 code;
    u8 data[44];
    s32 size;
    u32 ptr;
} Request;
typedef struct {
    u8 pad[20];
    s32 (*get)(void *, u16 *);
} Ops;
extern Ops *D_00167FBC;
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA0048(Context *, u8 *);
extern s32 func_01EA1270(Request *, u8 *, s32);
s32 func_01ED2BB8(Context *c, u16 id) {
    Request r;
    u8 buf[48];
    u16 v;
    u8 flag[1];
    s32 result;
    v = 0xfffe;
    func_0011A518(&r, 0, sizeof(r));
    r.ctx = c;
    r.type = 80;
    func_01EA0048(c, r.data);
    r.ptr = (u32)flag;
    r.code = 35;
    r.size = 1;
    D_00167FBC->get(c->handle, &v);
    if (v != 0xfffe && v == id) {
        flag[0] = 0;
        result = func_01EA1270(&r, buf, 0);
        if (result)
            return result;
    } else if (v == 0xfffe) {
        flag[0] = 1;
        result = func_01EA1270(&r, buf, 0);
        if (result)
            return result;
    }
    return 0;
}
