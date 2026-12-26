#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct MenuManager MenuManager;
typedef struct MpStartMenu MpStartMenu;
struct MenuManager {
    char _p0[0x114];
    u8 f114;
};
struct MpStartMenu {
    char _p0[0x260];
    u8 f260;
};

s32 func_0071BE80(void *);
s32 mp_screen_close_widgets();
extern MenuManager *mp_menu_manager;

/* Closes the start menu: restores the context byte saved at open and runs the base close. */
void mp_start_menu_close(MpStartMenu *menu) {
    mp_menu_manager->f114 = (u8) menu->f260;
    mp_screen_close_widgets();
    func_0071BE80(menu);
}
