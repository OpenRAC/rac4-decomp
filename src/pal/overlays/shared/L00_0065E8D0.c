/* PAL version of func_L00_0065B4F8: frame counts for 50 Hz. */
#include "common.h"
#include "names/pal/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *D_0021DE54;
extern u8 D_L00_0021E77A;
extern u8 D_L00_0021DDB4;
s32 D_0021F4A0 = 0;
u8 D_0021F4D0 = 0;
extern void func_001634F0(f32 fparg0);
extern s32 func_L00_005D6FC8(void);
extern void func_L00_0061E178(void);
extern void func_00497580__pal(s32 arg0);
extern s32 func_004985B0(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void func_00498D80__pal(s32 arg0);
extern void func_0049FC68(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void func_004E17B8(void);

/* Per-frame update: updates the GUI for each player, counts down 1500 frames since the last
   button press (D_L00_0021E77A is set when it runs out) and, once func_L00_005D6FC8 has returned
   3, waits for player 0 to settle before closing the open slots and setting D_L00_0021DDB4. */
void func_L00_0065E8D0(void) {
    s32 i;
    s32 value;
    s32 slot;

    i = 0;
    func_L00_0061E178();
    if (*hero_count_ptr > 0) {
        do {
            func_00497580__pal(i);
            i++;
        } while (i < *hero_count_ptr);
    }
    func_00497580__pal(4);
    func_004E17B8();
    func_001634F0(0.0f);
    if (*(s32 *)(D_0021DE54 + 0x1A0) != 0) {
        D_0021F4A0 = 0x5DC;
    }
    if (--D_0021F4A0 <= 0) {
        D_0021F4A0 = 0;
        D_L00_0021E77A = 1;
    } else {
        D_L00_0021E77A = 0;
    }
    if (func_L00_005D6FC8() == 3) {
        D_0021F4D0 = 1;
    }
    if (D_0021F4D0 != 0) {
        value = func_004985B0(0);
        if (value == func_L00_0061F240(0)) {
            func_00498D80__pal(0);
            for (slot = 0; slot < 5; slot++) {
                if (func_L00_006268E8(slot) != 0) {
                    func_0049FC68(slot);
                }
            }
            D_0021F4D0 = 0;
            D_L00_0021DDB4 = 1;
        }
    }
}
