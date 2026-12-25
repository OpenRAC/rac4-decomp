#include "common.h"
#include "names/level_00.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0x114];
    u8 f114;
};
struct Type2 {
    char _p0[0x260];
    u8 f260;
};

s32 func_0071BE80(void *);
s32 func_L00_0071B478();
extern Type1 *mp_menu_manager;

/* Closes the start menu: restores the context byte saved at open and runs the base close. */
void func_L00_0074A3C8(Type2 *menu) {
    mp_menu_manager->f114 = (u8) menu->f260;
    func_L00_0071B478();
    func_0071BE80(menu);
}
