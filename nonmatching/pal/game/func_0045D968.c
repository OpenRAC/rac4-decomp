/* PAL SCES_532.85 near miss. SIZE ours 1616 / disc 1620. BYTES 221/1620 including the unmatched tail.
 * First differing words at +0x48, +0x50, +0x68, +0x9C.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_0045D968 nonmatching/pal/game/func_0045D968.c --diff
 */
#include "common.h"
typedef struct {
    s32 mode, time, id, index, alt, stat, pad;
    u32 handle;
    s16 start, duration, end;
    u8 ready, stop;
} State;
typedef struct {
    s16 id;
    signed int stat : 14;
    unsigned int flags : 2;
    s32 source;
    f32 a, b, c, d;
} Item;
typedef struct {
    s16 pad[4];
    Item items[1];
} Queue;
typedef struct {
    void *text;
    s16 key, a, b, c;
    u16 sound, pad;
} Entry;
typedef struct {
    u16 count;
    u32 time, bits;
} Stat;
typedef struct {
    u8 pad[0x2f10];
    s32 slot;
} Player;
typedef struct {
    s32 kind, pad[6];
} Info;
extern State D_0023F380[];
extern Queue D_0023F3A8;
extern Entry *D_00221484;
extern Stat D_001F1480[];
extern Player *D_003367B8[];
extern Info D_003D7DC8[];
extern s32 D_0021DE3C, D_0021EE54, D_0021EE58, D_0021DE98, D_002215D0;
extern u32 D_0021DAF0;
extern u8 D_00171DB8[];
extern int func_00453D20(s16 *);
extern void func_0045EA10(void), func_0045EF28(void), func_0045E650(void), func_0045E6F8(void);
extern void func_0045E9F8(int);
extern int func_0045EF60(void), func_0045EF98(void), func_0045E8E8(void), func_0045E978(void);
extern int func_0045EB78(int), func_0045E838(int), func_0045EA68(int), func_0047C138(int, int, int);
extern u32 func_0011AB04(void *);
extern void func_0048B778(s32, s32, s32, s32 *, s32 *, s32);
extern u32 func_0048ABD8(s32, int, int, int, int);
extern void func_0048AE78(s32, u32, f32, f32), func_0048AEE8(s32, u32, f32, f32);
void func_0045D968(void) {

    int n, i, x, y, src, id, flag;
    u32 sound;
    Player *p;
    Stat *st;
    if (!D_0023F380[0].ready) {
        if (func_00453D20(&D_0023F380[0].start))
            D_0023F380[0].ready = 1;
        return;
    }
    if (D_0021DE3C && D_0021DE3C != 4)
        return;
    if (!D_00171DB8[4])
        func_0045EA10();
    D_0023F380[0].time++;
    switch (D_0023F380[0].mode) {
    case 0:
        if (D_0023F380[0].stop) {
            func_0045E9F8(2);
            break;
        }
        while (!func_0045EF98()) {
            n = func_0045EF60();
            if (D_0023F3A8.items[n].id == -1 ||
                (D_0023F380[0].index = func_0045EB78(D_0023F3A8.items[n].id)) == -1) {
                func_0045EF28();
                continue;
            }
            D_0023F380[0].id = D_0023F3A8.items[n].id;
            D_0023F380[0].stat = D_0023F3A8.items[n].stat;
            D_0023F380[0].alt = -1;
            if (!D_00171DB8[0xa8] && D_00221484[D_0023F380[0].index].b != -1) {
                D_0023F380[0].alt = func_0045EB78(D_00221484[D_0023F380[0].index].b);
                if (func_0045E838(D_0023F3A8.items[n].id))
                    func_0045EA68(D_0023F3A8.items[n].id);
                else if (D_0023F380[0].alt != -1)
                    func_0045EA68(D_00221484[D_0023F380[0].index].b);
            }
            if (D_0023F380[0].alt == -1 && !D_0021EE54 && D_0021EE58 == 1 &&
                D_00221484[D_0023F380[0].index].c != -1) {
                D_0023F380[0].alt = func_0045EB78(D_00221484[D_0023F380[0].index].c);
                if (func_0045E838(D_0023F3A8.items[n].id))
                    func_0045EA68(D_0023F3A8.items[n].id);
                else if (D_0023F380[0].alt != -1)
                    func_0045EA68(D_00221484[D_0023F380[0].index].c);
            }
            if (D_0023F380[0].alt == -1 && D_00221484[D_0023F380[0].index].a != -1) {
                D_0023F380[0].alt = func_0045EB78(D_00221484[D_0023F380[0].index].a);
                if (func_0045E838(D_0023F3A8.items[n].id))
                    func_0045EA68(D_0023F3A8.items[n].id);
                else if (D_0023F380[0].alt != -1)
                    func_0045EA68(D_00221484[D_0023F380[0].index].a);
            }
            if (D_0023F380[0].alt != -1) {
                for (i = 0, p = D_003367B8[0]; i < 10; p = D_003367B8[++i])
                    if (p && D_003D7DC8[p->slot].kind && D_003D7DC8[p->slot].kind != 17)
                        break;
            }
            func_0045EA10();
            if (D_00171DB8[4] && (s16)(sound = D_00221484[D_0023F380[0].index].sound) != -1 &&
                (D_00221484[D_0023F380[0].index].key != 0x3337 || D_00171DB8[0xa8])) {
                src = D_0023F3A8.items[n].source;
                id = sound & 0x7fff;
                flag = (sound << 16) >> 31;
                func_0048B778((s32)&D_002215D0, id, 2, &x, &y, 0);
                if (x) {
                    D_0023F380[0].handle = func_0048ABD8((s32)&D_002215D0, id, 2, src, flag);
                    if (D_0023F380[0].handle != 0xffffffffu && src) {
                        func_0048AE78((s32)&D_002215D0, D_0023F380[0].handle, D_0023F3A8.items[n].a,
                                      D_0023F3A8.items[n].b);
                        func_0048AEE8((s32)&D_002215D0, D_0023F380[0].handle, D_0023F3A8.items[n].c,
                                      D_0023F3A8.items[n].d);
                    }
                }
            }
            if (D_0023F380[0].stat >= 0) {
                st = &D_001F1480[D_0023F380[0].stat];
                if (st->count < 65535)
                    st->count++;
                if (st->time < D_0021DAF0)
                    st->time = D_0021DAF0;
                st->bits |= 1 << ((D_0021DE98 - 1) % 20);
                st->bits |= 0x80000000;
            }
            func_0045EF28();
            if ((D_00171DB8[5] && D_0023F380[0].alt != -1) || D_0023F380[0].handle != 0xffffffffu) {
                if (D_0023F380[0].alt != -1)
                    D_0023F380[0].duration = (func_0011AB04(D_00221484[D_0023F380[0].alt].text) * 40 + 2) / 6;
                func_0045E9F8(1);
                break;
            }
        }
        break;
    case 1:
        if (D_0023F380[0].alt != -1)
            func_0047C138(0, 17, 0);
        if (func_0045E8E8() || func_0045E978())
            func_0045E650();
        break;
    case 2:
        if (!D_0023F380[0].stop || func_00453D20(&D_0023F380[0].end)) {
            func_0045E9F8(0);
            func_0045E6F8();
        }
        break;
    }
}
