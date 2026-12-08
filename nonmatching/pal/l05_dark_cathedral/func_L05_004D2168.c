/*
 * PAL L05 0x004D2168 uses the default compiler flags and produces 244/244
 * bytes with eight verified relocation operands. Keep this archive outside
 * src until the callback contract and the level-local stub are represented.
 * func_L05_004D0AE8 currently defines a signed integer parameter, while the
 * queue supplies an object pointer. The L05 call to 0x004D2CB0 prepares an
 * object pointer, two quadwords and a float, while its coalesced L00 symbol
 * func_L00_006875E0 is a void(void) routine. A retail byte and target match
 * cannot establish that these source declarations agree with their owners.
 *
 * From the clone root, with the PAL dump and toolchain configured:
 * python tools/check_func.py --version pal func_L05_004D2168 nonmatching/pal/l05_dark_cathedral/func_L05_004D2168.c --diff
 */
#include "common.h"
#include "pal/l01_callback_head.h"
#include "pal/object_callback.h"
#include "vu0.h"

struct Obj;

extern void func_L05_004D11C8(void *);
extern void func_00473A88(struct Obj *, u8, s32);
extern s32 func_L05_004D2458(u8 *, s32, vu0_q *, vu0_q *, f32 *);
extern void func_L05_004D2260(u8 *, vu0_q, vu0_q, f32);
extern void func_L00_006875E0(u8 *, vu0_q, vu0_q, f32);
extern void func_L05_004D0AE8(void *);

/* State 0 arms the moby. State 1 emits four shots and queues the owner callback. */
void func_L05_004D2168(u8 *arg0)
{
    s32 state;
    s32 i;
    vu0_q pos;
    vu0_q dir;
    f32 scale;

    state = arg0[0x20];
    if (state == 1)
        goto emit;
    if (state < 2 && (u8)state == 0) {
        func_L05_004D11C8(arg0);
        func_00473A88((struct Obj *)arg0, 1, -1);
    }
    return;

emit:
    for (i = 0; i < 4; i++) {
        if (func_L05_004D2458(arg0, i, &pos, &dir, &scale) != 0) {
            func_L05_004D2260(arg0, pos, dir, scale);
            func_L00_006875E0(arg0, pos, dir, scale);
        }
    }
    func_004493E8(&D_00222B9C, func_L05_004D0AE8, arg0);
}
