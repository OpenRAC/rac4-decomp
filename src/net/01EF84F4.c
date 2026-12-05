/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_01EF382C(void *);
extern void func_01EF83AC(u8 *p);
extern s32 func_01EF89D8(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 func_01EF308C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F06988(s8 *arg0);
extern char D_00170420[];
extern char D_0019D100[];
extern char D_0019D108[];
extern char D_0019D110[];
extern char D_0019D118[];
extern char D_0019D120[];
extern char D_0019D128[];
extern char D_0019D130[];

typedef struct {
    u8 b[0x80];
} __attribute__((packed)) Blk80;

// Sets up the record, reads its eight table entries, and copies the 0x80-byte block that the last one names.
void func_01EF84F4(u8 *arg0, s32 arg1) {
    s32 sp0;
    s32 sp4;

    func_01EF382C(arg0);
    *(char **)(arg0 + 0xB0) = D_00170420;
    func_01EF83AC(arg0);
    func_01EF89D8((s32)arg0, *(s32 *)arg0, (s32)D_0019D100, (s32 *)(arg0 + 0x13C));
    func_01EF308C(arg1, (s32)D_0019D108, &sp0);
    func_01EF308C(arg1, (s32)D_0019D110, (s32 *)(arg0 + 0x154));
    func_01EF308C(arg1, (s32)D_0019D118, (s32 *)(arg0 + 0x158));
    func_01EF308C(arg1, (s32)D_0019D120, (s32 *)(arg0 + 0x15C));
    func_01EF308C(arg1, (s32)D_0019D128, (s32 *)(arg0 + 0x160));
    func_01EF339C(arg1, D_0019D130, &sp4);
    if (sp4 != 0) {
        *(Blk80 *)(arg0 + 0xBC) = *(Blk80 *)sp4;
    } else {
        *(s8 *)(arg0 + 0xBC) = 0;
    }
    *(s32 *)(arg0 + 0x4) = sp0;
    *(s32 *)(arg0 + 0x140) = sp0;
    if (*(s8 *)(arg0 + 0xBC) != 0) {
        *(s32 *)(arg0 + 0x10) = 1;
        func_01F06988((s8 *)(arg0 + 0xBC));
        return;
    }
    *(s32 *)(arg0 + 0x10) = 0;
}
