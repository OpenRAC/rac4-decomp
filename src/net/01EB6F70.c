/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EA95C0(s32 *arg0);
extern void func_01EBE4D8();
extern s32 func_01EC24C0(u16 id);

// Releases the sub-objects of arg0 (the table counted at 0x1D8, the slots at 0x184 and the list counted at 0x19C) and clears its first word.
void func_01EB6F70(s32 *sp0) {
    s32 *cur;
    s32 *cur2;
    s32 *t;
    s32 s0;
    u32 s1;

    cur = sp0;
    if (sp0 == 0) {
        return;
    }
    if (*(s32 *)((u8 *)sp0 + 0x188) != 0) {
        s1 = 0;
        if (*(s32 *)((u8 *)sp0 + 0x1D8) != 0) {
            s0 = 0;
            do {
                u8 *p = *(u8 **)((u8 *)cur + 0x188) + s0;
                s1 += 1;
                s0 += 0x18;
                func_01EA95C0((s32 *)p);
                t = sp0;
                cur = t;
            } while (s1 < *(u32 *)((u8 *)t + 0x1D8));
        }
        func_01EA95C0((s32 *)((u8 *)sp0 + 0x188));
        func_01EA95C0((s32 *)((u8 *)sp0 + 0x198));
    }
    s1 = 0;
    s0 = 0;
    do {
        if (*(s32 *)((u8 *)sp0 + s0 + 4) != 0) {
            func_01EBE4D8(*sp0, *(s32 *)((u8 *)sp0 + s0 + 4));
            *(s32 *)((u8 *)sp0 + s0 + 4) = 0;
        }
        s1 += 1;
        s0 += 0xC;
    } while (s1 < 0x20);
    cur2 = sp0;
    s1 = 0;
    if (*(u16 *)((u8 *)sp0 + 0x19C) != 0) {
        s0 = 0;
        do {
            if (*(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)cur2 + 0x184)) + 4) != 0) {
                func_01EBE4D8(*cur2, *(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)cur2 + 0x184)) + 4), cur2);
            }
            if (*(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)sp0 + 0x184)) + 8) != 0) {
                func_01EBE4D8(*sp0, *(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)sp0 + 0x184)) + 8));
            }
            s1 += 1;
            func_01EA95C0((s32 *)(*(u8 **)((u8 *)sp0 + 0x184) + s0 + 0x4C));
            s0 += 0x50;
            cur2 = sp0;
        } while (s1 < *(u16 *)((u8 *)sp0 + 0x19C));
    }
    func_01EC24C0(*(u16 *)((u8 *)sp0 + 0x1CC));
    *sp0 = 0;
    func_01EA95C0((s32 *)((u8 *)sp0 + 0x190));
    func_01EA95C0((s32 *)((u8 *)sp0 + 0x194));
    func_01EA95C0((s32 *)((u8 *)sp0 + 0x184));
    func_01EA95C0((s32 *)&sp0);
}
