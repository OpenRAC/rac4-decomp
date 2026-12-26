#include "common.h"
#include "names/level_41.h"
#include "names/levels.h"

extern void func_L00_00607960(int);
extern void func_L00_005DD4A0(void *);
extern void *spark_glow_owner_moby;

// Release the linked object's eight words at +0x30 (each set one through
// func_L00_00607960 and cleared). Then set state 4 when the object is
// `spark_glow_owner_moby`, otherwise run func_L00_005DD4A0.
void pickup_effect_release(void *object) {
    int *entries = (int *)(*(u8 **)((u8 *)object + 0xAC) + 0x30);
    int remaining = 7;
    do {
        int value = *entries;
        remaining--;
        if (value != 0) {
            func_L00_00607960(value);
            *entries = 0;
        }
        entries++;
    } while (remaining >= 0);
    if (spark_glow_owner_moby == object) {
        *(u8 *)((u8 *)object + 0x20) = 4;
        return;
    }
    func_L00_005DD4A0(object);
}
