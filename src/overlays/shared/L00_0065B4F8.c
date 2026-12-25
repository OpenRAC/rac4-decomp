#include "common.h"
#include "names/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *D_0021DDCC;
extern u8 D_0021E6FA;
extern u8 D_0021DD2C;
s32 D_0021F3F8 = 0;
u8 D_0021F428 = 0;

extern void func_001634F0(f32 fparg0);
extern s32 func_005D6FC8(void);
extern void func_L00_0061E178(void);
extern void func_L00_0061E1C0(s32 arg0);
extern s32 func_L00_0061F220(s32 arg0);
extern s32 func_L00_0061F240(s32 arg0);
extern void func_L00_0061F928(s32 arg0);
extern void func_L00_00626838(s32 arg0);
extern u8 func_L00_006268E8(s32 arg0);
extern void func_L00_0066B1A8(void);

/* Per-frame update: updates the GUI for each player, counts down 1800 frames since the last
   button press (D_0021E6FA is set when it runs out) and, once func_005D6FC8 has returned 3,
   waits for player 0 to settle before closing the open slots and setting D_0021DD2C. */
void func_L00_0065B4F8(void) {
    s32 i;
    s32 value;
    s32 slot;

    i = 0;
    func_L00_0061E178();
    if (*hero_count_ptr > 0) {
        do {
            func_L00_0061E1C0(i);
            i++;
        } while (i < *hero_count_ptr);
    }
    func_L00_0061E1C0(4);
    func_L00_0066B1A8();
    func_001634F0(0.0f);
    if (*(s32 *)(D_0021DDCC + 0x1A0) != 0) {
        D_0021F3F8 = 0x708;
    }
    if (--D_0021F3F8 <= 0) {
        D_0021F3F8 = 0;
        D_0021E6FA = 1;
    } else {
        D_0021E6FA = 0;
    }
    if (func_005D6FC8() == 3) {
        D_0021F428 = 1;
    }
    if (D_0021F428 != 0) {
        value = func_L00_0061F220(0);
        if (value == func_L00_0061F240(0)) {
            func_L00_0061F928(0);
            for (slot = 0; slot < 5; slot++) {
                if (func_L00_006268E8(slot) != 0) {
                    func_L00_00626838(slot);
                }
            }
            D_0021F428 = 0;
            D_0021DD2C = 1;
        }
    }
}
