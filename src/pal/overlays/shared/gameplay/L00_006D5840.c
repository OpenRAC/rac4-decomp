#include "common.h"
typedef struct {
    u8 pad[8];
    s32 total;
    u8 pC[8];
    f32 snapshot;
    u8 p18[0x18];
    s32 base, pad34, amount;
} State;
typedef struct {
    u8 pad[0x2fb8];
    u8 flag;
    s32 value;
} Object;
typedef struct {
    s16 cost, pad;
} Tier;
extern State D_00171BC0;
extern Tier D_L00_004C4958[];
void func_L00_006D5840(Object *obj) {
    s32 sum, i, high, mid;
    Tier *tier;
    if (!D_00171BC0.base || !D_00171BC0.amount)
        D_00171BC0.snapshot = D_00171BC0.total;
    obj->flag = 0;
    obj->value = 0;
    tier = D_L00_004C4958;
    sum = 0;
    i = 0;
    do {
        if (i < 40)
            sum += tier->cost;
        else if (i < 90)
            sum += (i + 35) * 40;
        else
            sum += (i - 40) * 100;
        if (sum > D_00171BC0.total)
            break;
        D_00171BC0.amount = sum;
        i++;
        tier++;
    } while (i < 999);
    D_00171BC0.amount = sum - D_00171BC0.amount;
    D_00171BC0.base = (s32)D_00171BC0.snapshot;
}
