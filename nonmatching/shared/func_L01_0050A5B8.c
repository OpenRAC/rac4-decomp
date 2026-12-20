/* Not matching yet: BYTES 0/596 in the US probe only, uses inline li.s for GPR constants and a dummy FPR dependency for the VU0 accumulator (tools/try_func.py func_L01_0050A5B8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"

/* The local li.s macros are experimental and cannot be used in src/. */
/* rt operand first in retail: li rt; li rs; pextlw d,rs,rt (rt output listed first) */
#define PXB(a, b) ({ vu0_q _r; s32 _a, _b; __asm__("li.s %1, %4\n\tli.s %2, %3\n\tpextlw %0, %2, %1" : "=r"(_r), "=&r"(_b), "=&r"(_a) : "F"(a), "F"(b)); _r; })
/* pextlw d,$zero,rt */
#define PX0(b) ({ vu0_q _r; s32 _b; __asm__("li.s %1, %2\n\tpextlw %0, $0, %1" : "=r"(_r), "=&r"(_b) : "F"(b)); _r; })

#define XS -4.33012486f

typedef struct { s32 a[7]; } Seven;
extern Seven D_003B3660[];
extern u8 *func_L01_0050E388(u8 *, vu0_q, s32, s32, s32);

typedef struct {
    Seven ids;
    vu0_q table[8]; /* [7] holds the last transformed offset */
} Work;

/* table[n] by the matrix at m, also kept in table[7] */
static __inline__ vu0_q xform(Work *w, u8 *m, s32 n)
{
    vu0_q v = *(w->table + n);
    vu0_q r;
    f32 acc; /* dummy: orders the ACC steps without taking a GPR */

    __asm__("vmulax.xyzw ACC, %1, %2x" : "=f"(acc) : "j"(*(vu0_q *)m), "j"(v));
    __asm__("vmadday.xyzw ACC, %1, %2y" : "=f"(acc) : "j"(*(vu0_q *)(m + 0x10)), "j"(v), "0"(acc));
    __asm__("vmaddaz.xyzw ACC, %1, %2z" : "=f"(acc) : "j"(*(vu0_q *)(m + 0x20)), "j"(v), "0"(acc));
    __asm__("vmaddw.xyzw %0, %0, %1w" : "=j"(r) : "j"(v), "0"(*(vu0_q *)(m + 0x30)), "f"(acc));
    w->table[7] = r;
    return r;
}

static __inline__ vu0_q add_xyz(vu0_q v, vu0_q d)
{
    vu0_q r;

    __asm__("vadd.xyz %0, %0, %1" : "=j"(r) : "j"(d), "0"(v));
    return r;
}

void func_L01_0050A5B8(u8 *object, s32 skip)
{
    u8 *state;
    Work l;
    vu0_q zero;
    u8 **slots;
    s32 i;
    s32 n;

    state = *(u8 **)(object + 0xAC);
    l.ids = D_003B3660[0];
    for (n = 6; n != -1; n--) {
    }
    zero = PX0(0.0f);
    l.table[0] = pcpyld_asm(zero, PXB(-7.5f, XS));
    l.table[1] = pcpyld_asm(zero, PXB(-5.0f, 0.0f));
    l.table[2] = pcpyld_asm(zero, PXB(-2.5f, XS));
    l.table[3] = pcpyld_asm(zero, PXB(0.0f, 0.0f));
    l.table[4] = pcpyld_asm(zero, PXB(2.5f, XS));
    l.table[5] = pcpyld_asm(zero, PXB(5.0f, 0.0f));
    l.table[6] = pcpyld_asm(zero, PXB(7.5f, XS));
    *(vu0_q *)(object + 0x10) = add_xyz(xform(&l, state + 0x7B0, skip),
                                        *(vu0_q *)(state + 0x7F0));
    for (i = 0; i < 6; i++) {
        slots = (u8 **)(state + 0x6B0);
        if (i != skip) {
            if (*(s32 *)(state + 0x800) == l.ids.a[i]) {
                s32 k = i - (skip < i);
                vu0_q t;
                t = add_xyz(xform(&l, state + 0x7B0, i),
                            *(vu0_q *)(state + 0x7F0));
                {
                    u8 *spawned = func_L01_0050E388(object, t, 0, i - 3, state[0x289]);
                    u8 **slot = slots + k;

                    *slot = spawned;
                }
                *(s32 *)(state + 0x800) = *(s32 *)(state + 0x800) + 1;
            }
        }
    }
}
