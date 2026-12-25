/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/levels.h"

typedef struct Moby Moby;
typedef struct Body {
    char _p0[0x74];
    s32 f74;
} Body;
typedef struct Contact {
    vu0_q f0;
    vu0_q *f10;
    u16 f14;
    u16 f16;
    u16 f18;
    char _p1A[2];
    u16 f1C;
    u16 f1E;
    char _p20[0x1D];
    u8 f3D;
    char _p3E[0x12];
    void *f50[8];
    s32 f70[8];
} Contact;

extern Contact *func_0047BBD8(Moby *);
extern s16 func_0047BC10(void *);
extern Body *func_00476690(void *);
extern void func_L00_005F1430(Moby *);
extern void func_L01_005A2D10(Moby *);
extern vu0_q moby_random_volume_point(void *, s32);

/* v with 1 in its w lane. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

// Fastens a moby to another one: finds or takes the target's slot in the contact's list, stores the target and the kind, and places the contact at the target.
void func_L01_005A2388(Moby *moby, void *target, s32 kind) {
    if (target != 0) {
        Contact *contact = func_0047BBD8(moby);

        if (contact != 0) {
            s32 slot;
            s32 i;

            func_L00_005F1430(moby);
            slot = 0;
            for (i = 0; i < 8; i++) {
                if (contact->f50[i] == target) {
                    slot = i;
                    break;
                }
                if (contact->f50[i] == 0) {
                    slot = i;
                }
            }
            if (contact->f50[slot] != target) {
                contact->f50[slot] = target;
                contact->f70[slot] = 0;
            }
            contact->f10 = contact->f50[slot];
            contact->f16 = 1;
            contact->f18 = 0;
            contact->f14 = func_0047BC10(contact->f10);
            contact->f1E = kind;
            contact->f3D = slot;
            func_L01_005A2D10(moby);
            if (contact->f1C & 0x80) {
                contact->f0 = vu0_scale_xyz(*contact->f10, vu0_const_x(0x3A800000));
                contact->f0 = set_w1(contact->f0);
            } else {
                contact->f0 = moby_random_volume_point(contact->f10, func_00476690(contact->f10)->f74);
            }
        }
    }
}
