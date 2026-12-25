/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_01.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    u8 fA;
    u8 pad;
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0xBC - 0x20];
    s16 fBC;
} Type2;

typedef struct {
    u8 pad0[0x30];
    u128 f30;
    u8 pad40[0x40];
} Type3;

typedef s32 (*ActionCallback)(Type2 *, u128);

extern Type1 *func_005A3780(void);
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern s32 D_0021E824[];
extern s32 D_0021E828[];
extern Type3 *level_cuboids[];
/* Sets the active flag of the object's record and returns whether it was already set. Under some
   game settings, a mode 2 record with no handle yet also gets one from a class 0x272F hook. */
s32 func_L01_005A4680(Type2 *moby) {
    Type1 *record;
    ActionCallback *hook;
    s32 was_active;
    s32 result;
    u128 position;

    record = func_005A3780();
    result = 0;
    if (record != NULL) {
        was_active = record->fA != 0;
        record->fA = 1;
        if (D_0021E824[0] == 0 && D_0021E828[0] == 1 && record->f8 == 2 && record->f4 == 0) {
            hook = func_L00_005DEBD0(0x272F, 0, 4);
            if (hook != NULL) {
                if (moby->fBC == 0x26EB) {
                    position = moby->f10;
                } else {
                    position = level_cuboids[0][record->fC].f30;
                }
                record->f4 = (*hook)(moby, position);
            }
        }
        result = was_active;
    }
    return result;
}
