#include "common.h"
#include "names/level_00.h"

void func_L00_0071B478(void);
void func_L00_0071BB58(void *);
void func_L00_007647B0(s32);
extern void *mp_menu_manager;

// Run the two update calls and clear `mp_menu_manager`'s +0x114 byte. When the +0x269
// flag is clear, call func_L00_007647B0 with 9 for the modes 1, 4, 8 and 0x40,
// or with 8 for the modes 2, 0x10 and 0x80.
void func_L00_00729D38(void *object) {
    s32 mode;
    func_L00_0071B478();
    func_L00_0071BB58(object);
    *(u8 *)((u8 *)mp_menu_manager + 0x114) = 0;
    if (*(u8 *)((u8 *)object + 0x269) == 0) {
        mode = *(s32 *)((u8 *)object + 0x260);
        if (mode == 4 || mode == 1 || mode == 8 || mode == 0x40) {
            func_L00_007647B0(9);
        } else if (mode == 0x10 || mode == 2 || mode == 0x80) {
            func_L00_007647B0(8);
        }
    }
}
