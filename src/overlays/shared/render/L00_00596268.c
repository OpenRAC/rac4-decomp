#include "common.h"
#include "names/level_00.h"

extern s32 D_0021E730;
extern u8 *hero_by_player[];
extern void func_00490878(void);
extern void func_L00_00607228(u8 *);
extern void func_L00_00676090(void);
extern void func_L00_0059A0B0(void);

/* Ends a frame's draw: when a global flag is set it makes one call, otherwise it makes a call
   for the object at +0x2F00 of each of ten records; then it makes a last draw call and updates
   rumble. */
void func_L00_00596268(void) {
    if (D_0021E730 != 0) {
        func_00490878();
    } else {
        u8 **slot = hero_by_player;
        u8 *record = hero_by_player[0];
        s32 i;

        for (i = 9; i >= 0; i--) {
            if (record != 0) {
                record = *(u8 **)(record + 0x2F00);
                if (record != 0) {
                    func_L00_00607228(record);
                }
            }
            record = *++slot;
        }
    }
    func_L00_00676090();
    func_L00_0059A0B0();
}
