/* Not matching yet: SIZE ours 380 / retail 384 (tools/try_func.py func_01EB6F70 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-loops=1 -fno-schedule-insns2 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Slot;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad[0x50 - 12];
} Entry;

typedef struct Obj {
    Slot slots[0x20];
    s32 f180;
    Entry *f184;
    s32 *f188;
    s32 f18C;
    s32 f190;
    s32 f194;
    s32 *f198;
    u16 f19C;
    u8 pad19E[0x1CC - 0x19E];
    u16 f1CC;
    u8 pad1CE[0x1D8 - 0x1CE];
    u32 f1D8;
} Obj;

extern s32 func_01EA95C0(s32 *arg0);
extern void func_01EBE4D8();
extern s32 func_01EC24C0(u16 id);

void func_01EB6F70(Obj *arg0) {
    u32 i;
    s32 off;

    if (arg0 == NULL) return;
    i = 0;
    if (arg0->f188 != 0) {
        if (arg0->f1D8 != 0) {
            off = 0;
            do {
                i++;
                func_01EA95C0((s32 *)((u8 *)arg0->f188 + off));
                off += 0x18;
            } while (i < arg0->f1D8);
        }
        func_01EA95C0(&arg0->f188);
        func_01EA95C0(&arg0->f198);
        i = 0;
    }
    off = 0;
    do {
        if (*(s32 *)((u8 *)arg0 + off + 4) != 0) {
            func_01EBE4D8(arg0->slots[0].f0, *(s32 *)((u8 *)arg0 + off + 4));
            *(s32 *)((u8 *)arg0 + off + 4) = 0;
        }
        i++;
        off += 0xC;
    } while (i < 0x20);
    if (arg0->f19C != 0) {
        i = 0;
        off = 0;
        do {
            if (*(s32 *)((off + (u32)arg0->f184) + 4) != 0) {
                func_01EBE4D8(arg0->slots[0].f0, *(s32 *)((off + (u32)arg0->f184) + 4));
            }
            if (*(s32 *)((off + (u32)arg0->f184) + 8) != 0) {
                func_01EBE4D8(arg0->slots[0].f0, *(s32 *)((off + (u32)arg0->f184) + 8));
            }
            i++;
            func_01EA95C0((s32 *)((off + (u32)arg0->f184) + 0x4C));
            off += 0x50;
        } while (i < arg0->f19C);
    }
    func_01EC24C0(arg0->f1CC);
    arg0->slots[0].f0 = 0;
    func_01EA95C0(&arg0->f190);
    func_01EA95C0(&arg0->f194);
    func_01EA95C0(&arg0->f184);
    func_01EA95C0((s32 *)&arg0);
}
