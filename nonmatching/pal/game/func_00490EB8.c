/* PAL SCES_532.85 near miss. BYTES 0/1188 after relocation masking. Link unverified.
 * All 79 jump table entries match main .data at 0x003D1060. Four calls land eight bytes inside the catalogue entries at 0x0013BD48 and 0x0013BC28. Resolve both function boundaries before promotion.
 * Reproduce with python3 tools/check_func.py --version pal func_00490EB8 nonmatching/pal/game/func_00490EB8.c --diff
 */
#include "common.h"
typedef struct Pad Pad;
struct Pad {
    u8 pad0[0x188], motors[16];
    s32 step, state, clear;
    u8 pad1[8];
    s32 prior, current;
    u8 pad2[8];
    s32 old;
    u8 pad3[0x1c];
    s32 type;
    u8 pad4[0x168];
    s32 sample;
    u8 pad5[0x200];
    u8 port, gap[3], status, lost, align[6], slot, ready, gap2[2];
    s32 last, id, extended, unused;
    void (*callback)(Pad *, u8 *, s32, void *);
    void *arg;
    u8 data[32];
};
extern s32 D_0021EE54, D_0021EE58;
extern Pad *D_0021DE54;
extern u8 D_0021DAE0, D_003D8CF0[];
extern s32 func_0013B0F8(s32);
extern s32 func_0013BA98(s32, s32);
extern void func_00490628(Pad *, u8 *, s32);
extern s32 func_0013BD50(s32, s32, s32, s32);
extern int func_0013BE88(int, int, int, int);
extern u8 func_0013BBD0(s32, s32);
extern s32 func_0013BC30(s32, s32, s32, s32);
extern s32 func_0013C008(s32, s32, u8 *);
extern s32 func_0013C190(s32, s32);
extern s32 func_0013C210(s32, s32);
extern s32 func_0013BA20(s32, s32, void *);
extern s32 func_0013BF40(s32, s32, u8 *);

void func_00490EB8(Pad *p) {
    s32 a = p->port, b = p->slot, i, n;
    if (!p->port && !p->slot)
        p->status = func_0013B0F8(a);
    p->prior = p->sample;
    p->old = p->current;
    p->clear = 0;
    p->current = 0;
    p->state = func_0013BA98(a, b);
    if (!p->state) {
        p->step = 0;
        p->lost = 1;
    }
    if (!D_0021EE54 && !D_0021EE58 && p == D_0021DE54)
        D_0021DAE0 = 0;
    switch (p->step) {
    case 0:
        if (!D_0021EE54 && !D_0021EE58 && p == D_0021DE54)
            D_0021DAE0 = 1;
        if (p->state != 6 && p->state != 2) {
            if (p->callback)
                p->callback(p, D_003D8CF0, 32, p->arg);
            func_00490628(p, D_003D8CF0, 32);
            p->ready = 0;
            break;
        }
        p->id = func_0013BD50(a, b, 1, 0);
        if (!p->id)
            break;
        p->extended = func_0013BD50(a, b, 2, 0);
        if (p->extended > 0)
            p->id = p->extended;
        p->last = 0;
        switch (p->id) {
        case 4:
            p->step = 40;
            break;
        case 7:
            p->step = 70;
            break;
        default:
            p->step = 99;
        }
        break;
    case 40:
        if (!func_0013BD50(a, b, 2, 0)) {
            p->step = 99;
            break;
        }
        p->step++;
    case 41:
        if (func_0013BE88(a, b, 1, 3) == 1)
            p->step++;
        break;
    case 42:
        if (func_0013BBD0(a, b) == 1)
            p->step--;
        if (!func_0013BBD0(a, b))
            p->step = 0;
        break;
    case 70:
        if (!func_0013BC30(a, b, -1, 0))
            p->step = 99;
        p->align[1] = 1;
        p->align[0] = 0;
        for (i = 2; i < 6; i++)
            p->align[i] = 255;
        if (func_0013C008(a, b, p->align))
            p->step++;
        break;
    case 72:
        if (!func_0013C190(a, b)) {
            p->last = 0;
            p->step = 99;
        } else
            p->step = 76;
        break;
    case 76:
        if (func_0013C210(a, b))
            p->step++;
        else
            p->step = 72;
        break;
    case 71:
    case 77:
        if (func_0013BBD0(a, b) == 1)
            p->step--;
        if (!func_0013BBD0(a, b))
            p->step++;
        break;
    case 78:
        p->step = 99;
        break;
    default:
        if (!p->ready && (p->port || p->slot))
            p->status = func_0013B0F8(p->port);
        p->ready = 1;
        if (p->state != 6 && p->state != 2)
            break;
        if (!func_0013BA20(a, b, p->data))
            break;
        p->lost = 0;
        if (!p->data[0]) {
            n = 2 * (p->data[1] & 15) + 2;
            if (n > 20)
                n = 20;
            if (p->callback)
                p->callback(p, p->data, n, p->arg);
            func_00490628(p, p->data, n);
            p->type = p->data[1];
        }
        if (p->type > 0) {
            if (p->last && p->type != p->last) {
                p->last = 0;
                p->step = 0;
            } else if (p->type > 0)
                p->last = p->type;
        }
        func_0013BF40(a, b, p->motors);
        p->motors[0] = 0;
        p->motors[1] = 0;
    }
}
