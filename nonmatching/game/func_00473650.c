/* cflags: -mvu0-use-vf0-vf2 */
/* Not matching yet: SIZE ours 304 / disc 296. Loop setup and VU0 scale scheduling differ.
 * Check: venv/Scripts/python.exe -B tools/check_func.py --version us func_00473650 nonmatching/game/func_00473650.c --diff
 */
#include "vu0.h"

typedef struct { s32 amount; s16 type; s16 pad; } Entry;
extern Entry D_003D8460[];
extern void func_00429ED0(s32, s32, vu0_q);

/* Convert the position and distribute the amount over the requested items. */
s32 func_00473650(const vu0_q *pos, s32 amount, s32 remaining)
{
    vu0_q scale;
    vu0_q value = *pos;
    const Entry *entry = D_003D8460;
    s32 i = 0;
    s32 fallbackAmount, fallbackType;

    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(0x3A800000));
    __asm__("vmulx.xyz %0, %1, %2x" : "=j"(value) : "0"(value), "j"(scale));

    while (remaining && amount > 0 && i < 10) {
        if (entry->amount < amount || (entry->amount == amount && remaining == 1 && i != 9)) {
            amount -= entry->amount;
            --remaining;
            func_00429ED0(entry->amount, entry->type, value);
        } else {
            ++entry;
            ++i;
        }
    }
    fallbackAmount = D_003D8460[9].amount;
    fallbackType = D_003D8460[9].type;
    while (remaining) {
        amount -= fallbackAmount;
        func_00429ED0(fallbackAmount, fallbackType, value);
        --remaining;
    }
    return amount;
}
