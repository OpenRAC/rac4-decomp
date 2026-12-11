#include "common.h"

typedef struct Type1 Type1;

struct Type1 {
    u32 f0;
    s32 f4;
    s32 f8;
    Type1 *fC;
    Type1 *f10;
};

extern void func_L00_006AAD78(void *);
extern s32 D_223E04;
extern Type1 *D_36613C[];

u32 D_00220620 = 0;
u32 D_00220628 = 0;

/* Marks node arg0 as freed, unlinks it from its active list, pushes it onto its free list, and returns its next node. */
Type1 *func_L01_00666D98(Type1 *arg0)
{
    u32 bucket;
    Type1 *next;
    Type1 **free_head;
    Type1 **active_head;

    bucket = (arg0->f0 & D_00220628) >> D_00220620;
    *(s32 *)((u8 *)arg0 + 8) = 2;
    next = arg0->fC;
    free_head = &D_36613C[bucket];
    active_head = &(D_36613C - 7)[bucket];
    if (D_223E04 != -1 && arg0->f4 == D_223E04) {
        func_L00_006AAD78(arg0);
    }
    if (arg0->f10 != 0) {
        arg0->f10->fC = arg0->fC;
    }
    if (arg0->fC != 0) {
        arg0->fC->f10 = arg0->f10;
    }
    if (*active_head == arg0) {
        *active_head = arg0->fC;
    }
    arg0->f10 = 0;
    arg0->fC = *free_head;
    if (*free_head != 0) {
        (*free_head)->f10 = arg0;
    }
    *free_head = arg0;
    return next;
}
