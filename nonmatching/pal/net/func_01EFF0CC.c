/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
/*
 * PAL near match. Stock verdict: SIZE ours 392 / disc 384.
 * Stock positional PAL relocation audit: 2/10 references agree in both carriers.
 * Object-scoped audit with the observed addresses supplied in memory: 3/10 agree.
 * Observed address identities: D_0019DA48 -> 0x0019DAC8, D_0019DA58 -> 0x0019DAD8.
 * The member loop and callback join remain displaced, including seven references even after
 * supplying the observed PAL addresses in memory.
 * The registry must be initialized and every populated member slot must contain a live object.
 * The PAL diagnostic on a null populated slot does not guard subsequent access if the logger
 * returns.
 * The tracked 01EFD8CC caller still uses a registry address word, and the private callback
 * slot types need agreement with their providers before exact adoption.
 * From the clone root:
 * python tools/check_func.py --version pal func_01EFF0CC__pal nonmatching/pal/net/func_01EFF0CC.c --diff
 */
#include "network_registration.h"
#include "network_diagnostic.h"

typedef struct {
    char _p0[0x3C];
    char *(*f3C)(void *);
} Vtbl;

typedef struct {
    char _p0[0xC];
    void (*fC)(void *, s32, void *);
} Vtbl2;

extern s32 func_0011A8A0(const char *, const char *);
extern s32 func_01EEE39C(void);
extern void func_01EFDCD4(void *arg0, s32 arg1);
extern char D_0019D9E8[];
extern char D_0019DA48[];
extern char D_0019DA58[];

void func_01EFF0CC__pal(NetworkRegistry *registry, void *registrant) {
    u8 *arg0 = (u8 *)registry;
    u8 *arg1 = registrant;
    s32 i;
    s32 idx;
    s32 off;
    s32 q;
    s32 a1;
    u8 *entry;
    u8 *base;
    u8 *p;
    void **v;
    Vtbl *vt;
    char *name;

    idx = 0;
    i = 0;
    off = 0;
    entry = arg0 + 0x3E4;
    vt = *(Vtbl **)(arg1 + 0xB0);
    name = (char *)vt->f3C(arg1);

    do {
        if (func_0011A8A0((char *)entry, D_0019DA58) == 0)
            return;
        i++;
        if (func_0011A8A0((char *)entry, name) != 0) {
            entry += 0x184;
            idx += 0x184;
            off += 0x61;
            continue;
        }
        base = arg0 + 4;
        idx = *(s32 *)(base + 0x460 + idx);
        if (idx > 0) {
            i = 0;
            do {
                p = *(u8 **)(base + 0x2E0 + (off + i) * 4);
                if (p == NULL) {
                    func_01F0C090(D_0019D9E8, 0x17A);
                }
                i++;
                q = *(s32 *)(p + 0xB8);
                if (p == arg1) {
                    if (q == 0) {
                        func_01EFDCD4(p, 1);
                        v = (void **)func_01EEE39C();
                        a1 = 2;
                    } else {
                        v = (void **)func_01EEE39C();
                        a1 = 6;
                    }
                    ((Vtbl2 *)v[0])->fC(v, a1, D_0019DA48);
                } else if (q != 0) {
                    func_01EFDCD4(p, 0);
                }
            } while (i < idx);
        }
        return;
    } while (i < 0x40);
}
