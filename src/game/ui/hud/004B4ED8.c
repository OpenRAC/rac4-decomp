#include "common.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
void func_0049A6B0(s32, s32);
void func_004B5450(void);

// Run func_004B5450, then func_0049A6B0 with the mask 0x400 for every active
// slot.
void func_004B4ED8(void) {
    s32 i = 0;
    s32 count;
    func_004B5450();
    count = *hero_count_ptr;
    if (count > 0) {
        do {
            func_0049A6B0(i, 0x400);
            i++;
        } while (i < *hero_count_ptr);
    }
}
