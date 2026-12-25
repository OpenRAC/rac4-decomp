/* PAL near miss. MATCH, only with an inline assembly block for ordinary instructions.
 * Check: python3 tools/check_func.py --version pal func_L01_0056DBF8 nonmatching/pal/shared/func_L01_0056DBF8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[2];
    s16 state;
    s32 first;
    s32 area;
    s32 count;
    u8 pad10[0xD0 - 0x10];
    u8 a[0x50];
    u8 b[0x60];
    vu0_q lanes[4];
    u8 f1C0;
    u8 pad1C1[0x200 - 0x1C1];
    u8 lists[3][0xA0];
    u8 f3E0;
    u8 pad3E1;
    u16 serial;
    u8 pad3E4[0x3F8 - 0x3E4];
    s32 f3F8;
    u8 pad3FC[0x405 - 0x3FC];
    u8 f405;
    u8 f406;
} Owner;

typedef struct {
    s32 used;
    u8 pad4[0x4C];
} Entry;

u8 D_L01_0021E9A0 = 0;
u16 D_L01_0021E9A8 = 0;
extern Entry D_L01_00248600[];
extern void func_L01_0056DF30(Owner *);
extern void func_L01_0056DD98(Owner *);
extern s32 func_L01_005702A8(void *);
extern void func_L01_0056D698__pal(Owner *);
extern s32 func_L01_00574EC0__pal(void *);

/* Retail keeps this count although nothing reads it: plzcw and the trapping addi do not come from the compiler. */
static __inline__ s32 bit_count(s32 value) {
    __asm__ __volatile__(".set push\n\t.set noreorder\n\tlui $9, 0x7FFF\n\tlui $8, 0x8000\n\tand $8, $8, %0\n\tand $9, $9, %0\n\t"
                         "plzcw %0, $9\n\tnop\n\tbgtzl $8, 1f\n\tnop\n\taddi %0, %0, 1\n1:\n\tnop\n\tnop\n\t.set pop"
                         : "+r"(value) : : "$8", "$9");
    return value;
}

void func_L01_0056DBF8(Owner *owner) {
    s32 i;
    s32 set;
    vu0_q *lane;

    if (owner == NULL) {
        return;
    }
    func_L01_0056DF30(owner);
    owner->state = 0;
    if ((owner->first != -1) ^ (owner->area != -1)) {
        owner->area = owner->first = -1;
    }
    func_L01_0056DD98(owner);
    owner->count = 0;
    func_L01_005702A8(owner->a);
    func_L01_005702A8(owner->b);
    lane = owner->lanes;
    for (i = 0; i < 4; i++) {
        *lane++ = 0;
    }
    owner->f1C0 = 0;
    func_L01_0056D698__pal(owner);
    func_L01_00574EC0__pal(owner->lists[0]);
    owner->lists[0][0x90] = 8;
    func_L01_00574EC0__pal(owner->lists[1]);
    owner->lists[1][0x90] = 8;
    func_L01_00574EC0__pal(owner->lists[2]);
    owner->lists[2][0x90] = 8;
    owner->f3E0 = 0;
    owner->f3F8 = 0;
    owner->serial = ++D_L01_0021E9A8;
    owner->f405 = 0;
    owner->f406 = 0;
    if (!D_L01_0021E9A0) {
        D_L01_0021E9A0 = 1;
        for (i = 0; i < 128; i++) {
            D_L01_00248600[i].used = 0;
        }
    }
    bit_count(0xFB0);
}
