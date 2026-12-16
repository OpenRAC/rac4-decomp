/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 2/660 (2 words differ).
 * First differing words at +0x1C4, +0x1C8.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_01EEF414 nonmatching/pal/net/func_01EEF414.c --diff
 */
#include "common.h"
typedef struct {
    u8 pad[0x3A30];
    int ready;
} Entry;
typedef struct {
    u8 pad[0x18];
    int enabled;
    u8 gap[8];
    int notify;
    u8 gap2[0x54];
    void (***listener)(void *);
    u8 gap3[0x24];
    Entry *a, *b;
    void *ctx;
    u8 gap4[0x301C];
    int active;
    void *manager;
} State;
typedef struct {
    u8 pad[16];
    void (**ops)(void *, int);
} Handler;
extern int func_01EED598(void);
extern u8 D_0019C480[];
extern void func_01F0C090(u8 *, int);
extern void *func_01EEE13C(void);
extern int func_01EF072C();
extern int func_01EEF164(void *);
extern int func_01EE635C(Entry *);
extern void *func_01F07C34(void);
extern int func_01F07BCC(void *, int *);
extern Handler *func_01EEE45C(void);
extern int func_01EEFD40(State *);
extern void func_01EEF25C(State *);
extern void func_01EEF28C(State *, Entry **, int);
extern int func_01F09218(void *);
extern void func_01EEF358(State *, Entry *);
extern void func_01F04C74(void *, int);
extern void func_01EEF3F8(State *, Entry *);
int func_01EEF414(State *s, int mode) {
    struct {
        Entry *e;
        int value;
    } tmp;
    int a, b, r;
    Handler *h;
    r = func_01EED598();
    if (r)
        return r;
    if (!s->a || !s->b)
        func_01F0C090(D_0019C480, 0x4E6);
    func_01EF072C(func_01EEE13C());
    if (func_01EEF164(s)) {
        tmp.e = NULL;
        b = func_01EE635C(s->b);
        a = func_01EE635C(s->a);
        if (!b && !a) {
            tmp.value = 1;
            if (func_01F07BCC(func_01F07C34(), &tmp.value)) {
                if ((u32)tmp.value >= 2)
                    func_01F0C090(D_0019C480, 0x508);
                h = func_01EEE45C();
                h->ops[7](h, tmp.value);
            }
        }
        if (s->active)
            func_01EEFD40(s);
        func_01EEF25C(s);
        switch (mode) {
        case 0:
            func_01EEF28C(s, &tmp.e, 1);
            if (s->enabled && *(s32 *)&tmp.e && (!s->active || func_01F09218(s->ctx)))
                func_01EEF358(s, tmp.e);
            func_01F04C74(s->manager, 0);
            if (s->notify)
                (*s->listener)[25](s->listener);
            break;
        case 1:
            func_01EEF28C(s, &tmp.e, 1);
            func_01F04C74(s->manager, 1);
            if (s->notify)
                (*s->listener)[25](s->listener);
            break;
        case 2:
            if (s->a->ready)
                tmp.e = s->a;
            else
                tmp.e = s->b->ready ? s->b : tmp.e;
            if (s->enabled && *(s32 *)&tmp.e && (!s->active || func_01F09218(s->ctx)))
                func_01EEF358(s, tmp.e);
            func_01F04C74(s->manager, 2);
            break;
        }
        if (s->a)
            func_01EEF3F8(s, s->a);
        if (s->b)
            func_01EEF3F8(s, s->b);
    }
    return func_01EF072C(func_01EEE13C());
}
