/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 29/472 (9 words differ).
 * First differing words at +0x10C, +0x140, +0x144, +0x150.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EC29E8 nonmatching/pal/net/func_01EC29E8.c --diff
 */
#include "common.h"
typedef struct {
    u32 ip, extra;
} Addr;
typedef struct {
    u32 ip;
    u16 port;
} Reply;
typedef struct {
    u8 bytes[4];
} Request;
typedef struct {
    u8 *socket;
    int pad[2];
    Addr result;
    int unk, port;
    Addr remote;
    int dest, error;
    u32 timer[2], tries;
    int ready, active;
    void (*notify)(void *, int, Addr, int);
} Query;
extern s32 func_01EA7BC8(void *, s32, s32, s32, s32, s32 *);
extern s32 func_01EA7830(u8 *, Addr, s32, s32, s32, s32 *);
extern int func_01EAB288(u32 *);
extern int func_01EAB2A0(u32 *, u32 *);

s32 func_01EC29E8(void *arg) {
    struct {
        Reply reply;
        u8 a[8];
        Addr from;
        u8 b[8];
        u16 port;
        u8 c[14];
        Request req;
        u8 d[12];
    } tmp;
    s32 source, size = 0;
    u32 elapsed;
    s32 sent;
    Query *q = arg;
    int status = 0, err;
    tmp.port = 0;
    if (!func_01EA7BC8(q->socket, (int)&tmp.from, (int)&source, (int)&tmp.reply, 6, &size) && size == 6) {
        if (q->remote.ip == tmp.from.ip && source == q->dest) {
            q->result.ip = tmp.reply.ip;
            tmp.port = (tmp.reply.port << 8) | (tmp.reply.port >> 8);
            q->port = tmp.port;
            q->ready = 1;
            q->error = 0;
            func_01EAB288(q->timer);
            q->active = 0;
            q->notify(q, q->error, q->result, q->port);
        } else
            status = 0xd6df;
    }
    if (q->active) {
        err = func_01EAB2A0(q->timer, &elapsed);
        if (elapsed > 800) {
            if (q->tries < 5) {
                tmp.req.bytes[2] = 0xe4;
                sent = 0;
                err = func_01EA7830(q->socket, q->remote, q->dest, (int)&tmp.req, 4, &sent);
                if (!err && sent == 4) {
                    func_01EAB288(q->timer);
                    q->tries++;
                } else {
                    q->error = err;
                    q->active = 0;
                    q->notify(q, q->error, q->result, q->port);
                }
            } else {
                q->error = 0xd6d9;
                q->active = 0;
                q->notify(q, q->error, q->result, q->port);
            }
        }
    }
    return status;
}
