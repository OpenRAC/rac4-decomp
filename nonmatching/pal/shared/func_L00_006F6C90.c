/* Not matching yet: BYTES 28/268 (11 words differ). Scheduling of the temporary position and two dispatch calls differs.
 * Reproduce with python tools/check_func.py --version pal func_L00_006F6C90 nonmatching/pal/shared/func_L00_006F6C90.c --diff
 */
/* cflags: -fno-gcse */
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0xBC];
    s16 kind;
} ActorModel;

typedef struct {
    u8 pad00[0xA0];
    Quadword fA0;
    Quadword fB0;
    u8 padC0[0x25CC - 0xC0];
    s32 f25CC;
    u8 pad25D0[0x2F00 - 0x25D0];
    u8 *f2F00;
    u8 pad2F04[0xE6];
    u8 f2FEA;
} ActorTarget;

typedef struct {
    u8 pad00[0x2B0];
    ActorModel *f2B0;
    u8 pad2B4[4];
    ActorTarget *f2B8, *f2BC;
    u8 pad2C0[0x18];
    u32 f2D8;
    u8 pad2DC[0x2C];
    s32 f308;
} ActorEntry;

extern u8 D_00222360[];
extern void func_0053E800(ActorEntry *, ActorTarget *, s32, s32);
extern void func_0053E310(ActorEntry *, ActorTarget *, s32, s32);
extern void func_0048F7E0(u8 *);
extern Quadword func_L00_006F4A38(ActorEntry *, s32);
extern void func_0044E708(void *, ActorTarget *, Quadword, s32);
extern void func_00520F80(ActorTarget *, Quadword *, Quadword *, s32, s32, s32, s32, s32);

void func_L00_006F6C90(ActorEntry *entry, ActorTarget *target) {
    Quadword position;

    if (entry->f2B8 == target) {
        entry->f2D8 |= 2;
        func_0053E800(entry, target, 1, 0);
    } else if (entry->f2BC == target) {
        func_0053E310(entry, target, 1, 0);
    }

    func_0048F7E0(target->f2F00);
    entry->f308 = target->f2FEA + 1;
    if (!(entry->f2D8 & 0x10000000)) {
        position = func_L00_006F4A38(entry, 1);
        if (entry->f2B0->kind == 0x2054) {
            func_0044E708(D_00222360, target, target->fA0, 0);
        }
        func_00520F80(target, &position, &target->fB0, target->f25CC, 1, 0, 0, 1);
        func_0044E708(D_00222360, target, position, 1);
    }
}
