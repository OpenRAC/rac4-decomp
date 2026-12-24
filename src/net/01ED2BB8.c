/* cflags: @ee296 -O2 -G0 */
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
extern Ops *D_00167F3C;
extern void *func_0011A518(void *, s32, u32);
extern s32 func_01EA0048(Context *, u8 *);
extern s32 func_01EA1270(Request *, u8 *, s32);

/* Asks the other side to send or stop, by whether its id is unset or is the one given. */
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
    D_00167F3C->get(c->handle, &v);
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
