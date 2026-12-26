/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_00516660, func_L39_00516960, func_L39_00516BB8, func_L39_00516DC8. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct N_00516660 {
    s64 count;
    s32 depth;
    u8 _pC[0x18 - 0xC];
    struct N_00516660 *f18;
    struct N_00516660 *f1C;
    struct N_00516660 *f20;
    u8 _p24[0x28 - 0x24];
} N_00516660;

typedef struct {
    u8 _p0[0x10];
    N_00516660 *f10;
    u8 _p14[0x3C - 0x14];
    s32 *f3C;
    u8 _p40[0x48 - 0x40];
    s64 regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
} T_00516660;

/* Script instruction for navigation: stores the current node under a label (op 0), sets the flag
   and jumps (ops 1 to 3), or steps along the next, previous or child links a repeat count (ops 8
   to 10). Returns 0, 2 if a node is missing or 3 for an unknown op. */
s32 script_vm_op_navigate(T_00516660 *a0, s32 op, s32 target, s32 count_operand, s32 label_high)
{
    s64 count = 0;
    s64 start = 0;
    N_00516660 *n = 0;

    if (op & 8) {
        count = (count_operand & 0x80) ? *(a0->regs + (count_operand & 0xF)) : count_operand;
        start = count;
        if (a0->fD0 < 0) {
            return 2;
        }
        n = a0->f10 + a0->fD0;
    }
    switch (op) {
    case 0:
        a0->f3C[count_operand | (label_high << 8)] = a0->fD0;
        return 0;
    case 1:
        a0->fD4 = 1;
        goto jump;
    case 2:
        a0->fD4 = 0;
        goto jump;
    case 3:
        goto jump;
    case 8:
        while (count > 0 && n->f20 != 0) {
            count--;
            n = n->f20;
        }
        break;
    case 9:
        while (count > 0 && n->f18 != 0) {
            count--;
            n = n->f18;
        }
        break;
    case 10:
        while (count > 0 && n->f1C != 0) {
            count--;
            n = n->f1C;
        }
        break;
    default:
        return 3;
    }
    if (target & 0x80) {
        *(a0->regs + (target & 0xF)) = start - count;
    } else if (count != 0) {
        return 2;
    }
    a0->fD0 = n - a0->f10;
    return 0;

jump:
    if (target != 0) {
        a0->fD0 = a0->f3C[target];
    }
    return 0;
}

typedef struct {
    s64 f0;
    s64 f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} E_00516960;

typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    s64 regs[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
} T_00516960;

extern s32 ber_node_get_integer(void *, s64 *);

/* Script instruction that reads the current node: op 0 stores its class bits, tag and flag bits
   in registers, op 1 reads its integer value (of a copy retagged as INTEGER when asked). Returns
   0 or 2. */
s32 script_vm_op_node_value(T_00516960 *a0, s32 op, s32 a2, s32 a3, s32 a4)
{
    E_00516960 *e;
    E_00516960 tmp;
    E_00516960 *p;

    if (a0->fD0 < 0) {
        return 2;
    }
    e = (E_00516960 *)(a0->f10 + a0->fD0 * 0x28);
    if (op == 0) {
        if (a2 & 0x80) {
            *(a0->regs + (a2 & 0xF)) = e->f14 & 0xC0;
        }
        if (a3 & 0x80) {
            *(a0->regs + (a3 & 0xF)) = e->f10;
        }
        if (a4 & 0x80) {
            *(a0->regs + (a4 & 0xF)) = e->f14 & 0x2F;
        }
        return 0;
    }
    if (op != 1) {
        return 2;
    }
    if (a2 & 0x80) {
        if (a3 & 0x80) {
            a3 = *(a0->regs + (a3 & 0xF));
        }
        if (a3 != 0) {
            tmp = *e;
            e->f10 = 2;
            p = &tmp;
        } else {
            p = e;
        }
        return ber_node_get_integer(p, a0->regs + (a2 & 0xF));
    }
    return 2;
}

typedef struct {
    u8 _p0[0x20];
    s32 f20;
    u8 _p24[4];
    s32 f28;
    u8 _p2C[0x40 - 0x2C];
    s32 *f40;
    s64 regs[16];
} T_00516BB8;

/* Script instruction for branches: jumps to a label on a zero, nonzero, negative or positive
   value, calls with a saved return position, or jumps to a given position. */
s32 script_vm_op_branch(T_00516BB8 *a0, s32 a1, s32 a2, s32 a3, s32 a4)
{
    s64 x;
    s32 gt, eq, neg;
    s32 r;

    a3 = a3 | (a4 << 8);
    x = (a2 & 0x80) ? *(a0->regs + (a2 & 0xF)) : a2;
    gt = x > 0;
    eq = x == 0;
    neg = (u64)x >> 63;
    r = 0;
    switch (a1) {
    case 0:
        r = eq;
        break;
    case 1:
        r = !eq;
        break;
    case 2:
        r = eq;
    case 4:
        r |= neg;
        break;
    case 3:
        r = eq;
    case 5:
        r |= gt;
        break;
    case 6:
        r = 1;
        if (!(a2 & 0x80)) {
            return 2;
        }
        *(a0->regs + (a2 & 0xF)) = a0->f20;
        break;
    case 7:
        a0->f20 = x;
        r = 0;
        break;
    default:
        return 2;
    }
    if (r != 0) {
        if (a3 >= a0->f28) {
            return 2;
        }
        a0->f20 = a0->f40[a3];
    }
    return 0;
}

typedef struct {
    u8 _p0[0x1C];
    s64 *f1C;
    s32 f20;
    u8 _p24[0x48 - 0x24];
    s64 regs[16];
} T_00516DC8;

/* Script instruction that loads a register: op 0 sets a 16 bit immediate, op 1 adds a high half,
   op 2 reads the next program word. Returns 0 or 2. */
s32 script_vm_op_load(T_00516DC8 *a0, s32 op, s32 a2, s32 a3, s32 a4)
{
    s64 *dst;

    if (!(a2 & 0x80)) {
        return 2;
    }
    dst = a0->regs + (a2 & 0xF);
    switch (op) {
    case 0:
        *dst = a3 | (a4 << 8);
        break;
    case 1:
        *dst = *(u16 *)dst | ((s64)(a3 | (a4 << 8)) << 16);
        break;
    case 2:
        *dst = a0->f1C[a0->f20++];
        break;
    default:
        return 2;
    }
    return 0;
}
