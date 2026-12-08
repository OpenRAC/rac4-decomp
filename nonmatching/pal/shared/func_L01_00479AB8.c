/* Not matched: PAL SCES_532.85.
 * BYTES 6/412 (2 words differ).
 * The qzero() asm has no function unit, so it dual-issues with the f1C store; retail schedules its sq
 * after addiu $a1 and the f28 store, like a real memory store. Also needs func_00548478 to return f32
 * (src/game/00548478.c defines it as s32).
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00479AB8 nonmatching/pal/shared/func_L01_00479AB8.c --diff
 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x26E4];
    u8 *f26E4;
    u8 pad26E8[0x2FB0 - 0x26E8];
    f32 f2FB0;
} Ctx;

typedef struct {
    u8 pad0[0xF0];
    Ctx *fF0;
} Owner;

typedef struct {
    u8 pad0[0xAC];
    Owner *fAC;
    u8 padB0[0x8];
    s32 fB8;
    u16 fBC;
} Actor;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
    u16 f1A;
    f32 f1C;
    s32 f20;
    s32 pad24;
    s32 f28;
} Effect;

extern void *func_00548D28(s32 arg0, s32 arg1);
extern f32 func_00548478(u8 *p0, s32 p1, s32 p2, s32 p3);
extern s16 func_0054BD48(u8 *a0, s32 a1);
extern s32 func_0054BCF0(const u8 *inventory, s32 slot, s32 kind);

/* Fills an effect record from the actor and sets its flags from the owner's slot-3 inventory entries. */
void func_L01_00479AB8(Actor *actor, Effect *out)
{
    Owner *owner;
    s32 extra;

    owner = actor->fAC;
    out->f10 = actor->fB8;
    out->f14 = 0x801;
    out->f18 = out->f20 = 1;
    out->f19 = ((u8 *)func_00548D28(3, 0))[0x2F];
    out->f1A = actor->fBC;
    out->f1C = func_00548478(owner->fF0->f26E4, 3, 0, (s32)owner->fF0->f2FB0);
    out->f28 = 0;
    qzero(out);
    if (func_0054BD48(owner->fF0->f26E4, 3) == 3)
        out->f14 |= 0x800000;
    if (func_0054BD48(owner->fF0->f26E4, 3) == 7)
        out->f14 |= 0x80;
    if (func_0054BD48(owner->fF0->f26E4, 3) == 8)
        out->f14 |= 0x40;
    if (func_0054BD48(owner->fF0->f26E4, 3) == 6)
        out->f14 |= 0x100;
    if (func_0054BD48(owner->fF0->f26E4, 3) == 5)
        out->f14 |= 0x400;
    extra = func_0054BCF0(owner->fF0->f26E4, 3, 4);
    if (extra > 0) {
        out->f14 |= 0x20;
        out->f19 += extra;
    }
}
