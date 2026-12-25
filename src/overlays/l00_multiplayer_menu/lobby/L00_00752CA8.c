#include "common.h"
#include "names/level_00.h"

typedef void (*Fn)(u8 *);
extern u8 mp_profile_records[];
extern s32 D_0021DE80;
extern void func_L00_00751B48(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern void func_L00_007647B0(s32);
s32 mp_edited_profile_index = 0;
u8 D_0021F464 = 0;
s32 D_002213D4 = 0;

/* Marks the edited profile as saved, clears its password when bit 0 of its flags is off, updates
   the saved copy, requests a memory card save and closes the screen. */
void func_L00_00752CA8(u8 *screen) {
    u8 *profile = mp_profile_records + mp_edited_profile_index * 0x1E0;

    profile[0xDC] = 1;
    if ((profile[0x40] & 1) == 0) {
        profile[0x2D] = 0;
    }
    func_L00_00751B48();
    D_0021F464 = 0;
    func_0047F568(0x10, 1, 1, 0, 0);
    D_0021DE80 = 6;
    (*(Fn *)(*(u8 **)(screen + 0x58) + 0x140))(screen);
    func_L00_007647B0(0x72);
    D_002213D4 = 0;
}
