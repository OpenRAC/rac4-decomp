/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q r[4];
} Matrix;

typedef struct {
    vu0_q position;
    f32 angles[4];
    u8 *items[2];
    u8 pad28[0x12];
    u8 loose;
    u8 pad3B[0x15];
} Slot;

typedef struct {
    u8 pad0[0x660];
    Matrix matrices[5];
    u8 pad7A0[0x1B90 - 0x7A0];
    Matrix held;
    Matrix other;
    u8 pad1C10[0x22D0 - 0x1C10];
    Slot slots[1];
} Low;

#define S32_AT(o) (*(s32 *)(hero + (o)))
#define PTR_AT(o) (*(u8 **)(hero + (o)))

static __inline__ void copy_rows(vu0_q *to, const vu0_q *from)
{
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

#define ROW3(k) (*(vu0_q *)(hero + (k) * 0x40 + 0x690))

static __inline__ void hold_item(Matrix *to, const u8 *item)
{
    vu0_q *rows = to->r;

    copy_rows(rows, (const vu0_q *)(item + 0xC0));
    vu0_store_axis3(rows);
    rows[3] = *(const vu0_q *)(item + 0x10);
}

static __inline__ void hold_slot(Matrix *to, u8 *const *item)
{
    vu0_q *rows = to->r;

    copy_rows(rows, (const vu0_q *)(*item + 0xC0));
    vu0_store_axis3(rows);
    rows[3] = *(const vu0_q *)(*item + 0x10);
}

static __inline__ vu0_q *spot(Low *low, s32 index)
{
    return &low->matrices[index].r[3];
}

static __inline__ s32 carried_state(u8 *hero)
{
    if (*(s32 *)(hero + 0x2314) != 2) {
        return -1;
    }
    return *(s32 *)(hero + 0x2318);
}

extern s32 D_0021DDB4;
extern s32 func_L00_006B6F10(u8 *, s32);
extern void func_00476D60(vu0_q *, f32 *);
extern void func_0046E728(void *);
extern void func_004706F0(void *);
extern void func_0046EDD8(void *);
extern void func_00479820(void *, void *, s32, s32);
extern void *func_00548D28(s32, s32);
extern void func_0046C880(void *, s32, vu0_q *);
extern void func_L00_006F5400(void *, void *);

/* Puts the items in the hero's hands and on his body at their joints, and keeps their matrices. */
void func_L00_006B9780(Low *low)
{
    s32 i;
    s32 part;
    s32 next;
    u8 *hero = (u8 *)low;

    /* FAKEMATCH: a read whose value nobody uses. Flow deletes the load, and the test left without an arm only goes in the last jump
     * pass, behind the second scheduler: until then it ends the first block, so that the saves are not mixed with the code behind them. */
    if (hero != 0) {
        next = S32_AT(0x2318);
    }

    for (i = 0; i < 6; i++) {
        s32 mode = D_0021DDB4;

        if ((mode == 2 || mode == 6) && i != 2 && i != 1 && i != 4) {
            continue;
        }
        for (part = 0; part < 2 && (part < 1 || (i == 0 && S32_AT(0x2318) == 2) || i == 1 || i == 3 || i == 4);
             part = next) {
            Low *at = (Low *)(hero + i * 0x50);
            u8 *item = at->slots[0].items[0];
            s32 index;
            vu0_q matrix[4];

            if (part == 1) {
                item = at->slots[0].items[1];
            }
            next = part + 1;
            if (item == 0) {
                continue;
            }
            *(s64 *)(item + 0x38) = *(s64 *)(PTR_AT(0x2EF0) + 0x38);
            index = 0;
            if (i != 0) {
                index = next;
            }
            if (i == 3) {
                index = 4;
            }
            if (i == 0 && part == 1) {
                index = 3;
            }
            if (at->slots[0].loose != 0) {
                at->slots[0].position = ROW3(index);
                func_00476D60(&low->matrices[index].r[0], low->slots[i].angles);
                func_0046E728(item);
                func_004706F0(item);
                *(u16 *)(item + 0x34) &= 0xFEFB;
            } else {
                *(vu0_q *)(item + 0x10) = ROW3(index);
                {
                    s32 posed = func_L00_006B6F10(hero, i);

                    if (S32_AT(0x2318) != 0xF) {
                        *(u16 *)(item + 0x34) |= 0x106;
                    } else {
                        *(u16 *)(item + 0x34) |= 0x104;
                    }
                    if (posed == 0 && 0.0f < *(f32 *)(item + 0x48)) {
                        func_0046E728(item);
                        if (*(s32 *)(item + 0x58) != 0) {
                            func_0046EDD8(item);
                        }
                    }
                }
                copy_rows((vu0_q *)(item + 0xC0), low->matrices[index].r);
                if (part == 1 && i == 0) {
                    *(vu0_q *)(item + 0xD0) = vu0_scale_lit(*(vu0_q *)(item + 0xD0), -1.0f);
                }
                func_004706F0(item);
                if ((u8)(PTR_AT(0x2EF0)[0x54] - 0x35) < 2) {
                    *(f32 *)(item + 0xC) += 1800.0f;
                }
                if (*(s16 *)(item + 0xBC) == 0x262D) {
                    if (part != 0) {
                        func_00479820(PTR_AT(0x2EF0), item, 0xF, 0);
                    } else {
                        func_00479820(PTR_AT(0x2EF0), item, 0x10, 0);
                    }
                }
                if (PTR_AT(0x2EE8) != 0) {
                    if (i != 0) {
                        continue;
                    }
                    if (part == 0) {
                        if (PTR_AT(0x2EF4) == 0) {
                            if (carried_state(hero) == 1) {
                                *(vu0_q *)(PTR_AT(0x2EE8) + 0x10) = *spot(low, index);
                                copy_rows((vu0_q *)(PTR_AT(0x2EE8) + 0xC0), low->matrices[index].r);
                                *(u16 *)(item + 0x34) |= 1;
                            } else {
                                if (carried_state(hero) == 0xE) {
                                    func_0046C880(PTR_AT(0x2EF0), *(s8 *)((u8 *)func_00548D28(1, 0) + 0x2D), matrix);
                                    *(vu0_q *)(PTR_AT(0x2EE8) + 0x10) = matrix[3];
                                    copy_rows((vu0_q *)(PTR_AT(0x2EE8) + 0xC0), matrix);
                                }
                            }
                            if (S32_AT(0x25CC) == 0x2B) {
                                *(u16 *)(PTR_AT(0x2EE8) + 0x34) |= 0x41;
                            } else {
                                *(u16 *)(PTR_AT(0x2EE8) + 0x34) &= 0xFFBE;
                            }
                        } else {
                            *(u16 *)(PTR_AT(0x2EE8) + 0x34) &= 0xFFBE;
                            func_L00_006F5400(PTR_AT(0x2EF4), PTR_AT(0x2EE8));
                        }
                        {
                            s32 state = S32_AT(0x2318);

                            if (state != 1 && state != 0xE && state != -1) {
                                hero[0x2666] = 1;
                            }
                        }
                    }
                }
            }
            if (i == 0) {
                hold_item(&low->held, item);
                if (S32_AT(0x2318) == 2) {
                    hold_slot(&low->held, &low->slots[0].items[0]);
                    if (low->slots[0].items[1] != 0) {
                        hold_slot(&low->other, &low->slots[0].items[1]);
                    }
                }
            }
        }
    }
}
