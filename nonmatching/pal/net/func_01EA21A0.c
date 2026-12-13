/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 40/516 (16 words differ).
 * First differing words at +0x6C, +0x70, +0x7C, +0x80.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EA21A0 nonmatching/pal/net/func_01EA21A0.c --diff
 */
#include "common.h"
typedef struct Room Room;
typedef struct {
    s32 words[11];
} Peer;
typedef struct {
    Room *room;
    int flags, value, data;
} Notice;
typedef struct {
    Room *room;
    int state, arg, status, data;
} Result;
struct Room {
    Peer *peers[256], *peer;
    int id, gap[8];
    void (*finish)(Result *);
    int user, gap2[6];
    void (*notify)(Notice *);
    int data, flags, state, reserved, count, gap3[5], handle, gap4[12], ready;
};
extern struct {
    int pad[4];
    int (*start)(int, int, Peer *, int *);
} *D_00167FBC;
extern struct {
    int pad[2];
    void (*reset)(Room *);
    int gap[3];
    int (*active)(void);
} *D_00167FB0;
extern int func_01EA4810(Room *, u32, Peer **);
extern void *func_0011A518(void *, int, int);
void func_01EA21A0(Room *r, s32 id, int ok, int count, int arg) {
    Notice n;
    Result res;
    Peer *p = NULL;
    int status;
    if (!r || r->state == 1)
        return;
    if (ok) {
        if ((u32)id >= 256)
            return;
        status = func_01EA4810(r, id, &p);
        if (status || !p)
            return;
        r->id = id;
        r->peer = p;
        p->words[3] = 2;
        r->state = 1;
        p->words[4] = 0;
        p->words[5] = 0;
        p->words[8] = 1;
        r->count = count - 1;
        if (D_00167FBC->start(r->handle, 1, p, p->words + 2))
            return;
    } else {
        status = 3;
        r->id = 256;
        r->peer = NULL;
        r->state = 3;
        if (D_00167FB0 && D_00167FB0->active())
            D_00167FB0->reset(r);
    }
    if (!r->count && !(r->flags & 1) && !r->ready) {
        r->flags |= 1;
        r->ready = 1;
        if (r->notify) {
            func_0011A518(&n, 0, 16);
            n.flags = r->flags;
            n.data = r->data;
            n.room = r;
            n.value = 0;
            r->notify(&n);
        }
    }
    if (r->finish) {
        func_0011A518(&res, 0, 20);
        res.state = r->state;
        res.data = r->user;
        res.arg = arg;
        res.status = status;
        res.room = r;
        r->finish(&res);
        r->finish = NULL;
        r->user = 0;
    }
}
