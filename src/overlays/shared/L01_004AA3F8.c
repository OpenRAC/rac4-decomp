#include "common.h"

extern void func_005D7740(s32 a, s32 b);
extern void *func_003CF4E8();
extern s32 func_L00_005BC980(void *p);
extern void func_L00_005BCBF0(void *, void *, s32);
extern s32 func_L00_0066D220(s32, s32, void *);
extern s32 func_L01_00626740(s32 arg0, s32 arg1);
extern s32 D_0021EBD8;
extern s32 D_0021DE10;
extern u8 D_003BBF90[];
extern u8 D_003BD1D0[];
extern void *D_3660F8[];

/* Per-object update: latches the pending flag, runs the 10-slot table pass, then the timed fade of the table entries. */
void func_L01_004AA3F8(u8 *object) {
    u8 *state;
    u8 bits;
    s32 on;
    s32 k;
    void **q;
    void *e;
    u8 *temp;
    u8 *base;
    s32 x;
    s32 c;
    s32 n;

    bits = object[0xBE];
    state = *(u8 **)(object + 0xAC);
    if (((bits ^ 1) & 1) != 0) {
        on = 1;
        object[0xBE] = bits | 1;
    } else {
        on = 0;
    }
    if (on != 0) {
        k = 0;
        e = D_3660F8[0];
        q = &D_3660F8[0];
        do {
            if (e != NULL) {
                func_005D7740(k, -1);
            }
            q += 1;
            k += 1;
            e = *q;
        } while (k < 10);
    }
    if (func_L01_00626740(0, (s32)object) == 0) {
        func_L00_0066D220(0, 4, object);
    }
    temp = func_003CF4E8();
    if (temp != NULL) {
        u8 *sub = *(u8 **)(temp + 0xAC);
        if (sub != NULL) {
            sub[8] = 0x11;
        }
        base = D_003BD1D0;
        func_L00_005BCBF0(base, base - 0x36C, 0x124);
        x = D_0021DE10;
        if ((x == 1 || x == 0x15) && D_0021EBD8 == 0x24) {
            u8 *tp = base - 0x1240;
            tp[0x1294] = 0x80;
            tp[0x1295] = 0;
        } else {
            u8 *tq = D_003BBF90;
            s32 kc = 0x80;
            tq[0x1295] = kc;
            tq[0x1294] = 0;
        }
        D_003BBF90[0x1296] = 0;
        D_003BBF90[0x1297] = 0x30;
    }
    c = *(s32 *)(state + 0xC);
    if (c == -1) {
        *(s32 *)(state + 0xC) = *(s32 *)(state + 0x0);
        return;
    }
    if (func_L00_005BC980(state + 0xC) != 0) {
        *(s32 *)(state + 0xC) = -1;
        {
            void **q2;
            n = 9;
            e = D_3660F8[0];
            q2 = &D_3660F8[0];
            do {
                if (e != NULL) {
                    if (*(s32 *)(state + 0x4) > 0) {
                        *(f32 *)((u8 *)e + 0x2E20) = *(f32 *)((u8 *)e + 0x2E20) - (f32)*(s32 *)(state + 0x4);
                    } else if (*(s32 *)(state + 0x8) > 0) {
                        *(f32 *)((u8 *)e + 0x2E20) = *(f32 *)((u8 *)e + 0x2E20) - ((f32)*(s32 *)(state + 0x8) * 0.01f * *(f32 *)((u8 *)e + 0x2F24));
                    }
                }
                q2 += 1;
                n -= 1;
                e = *q2;
            } while (n >= 0);
        }
    }
}
