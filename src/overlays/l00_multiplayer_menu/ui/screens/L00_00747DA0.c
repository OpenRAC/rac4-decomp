#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 _p0[0x1A4];
    u32 flags;
} Pad_001EE680;

typedef struct {
    u8 _p0[0xA8];
    u8 active;
} Menu_0074C950;

typedef struct {
    u8 _p0[0x108];
    Menu_0074C950 *menu;
    u8 _p10C[0xC];
    s32 state;
} Ctx_0074C950;

typedef struct {
    u8 _p0[0x294];
    u8 x294;
    u8 _p295[3];
    u8 x298;
} Self_0074C950;

extern Pad_001EE680 main_pad;
extern Ctx_0074C950 *mp_menu_manager;

extern void func_L00_007647B0(s32 id);
extern void func_L00_00747D90(Self_0074C950 *);
extern void func_L00_005FED90(s32, s32, s32);
extern void func_L00_00747638(Self_0074C950 *);
extern void func_L00_00747908(Self_0074C950 *);
extern void func_L00_00747798(Self_0074C950 *);
extern void func_L00_00747890(Self_0074C950 *);
extern void func_L00_00747A58(Self_0074C950 *);
extern void func_L00_007473D0(Self_0074C950 *);
extern void func_L00_00747C60(Self_0074C950 *);
extern s32 func_L00_007479D0(Self_0074C950 *);
extern void func_L00_00747F28(Self_0074C950 *);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(Ctx_0074C950 *a0, s32 a1, s32 text, s32 a3, f32 scale, s32 t0, s32 t1, s32 t2);

/* Updates the player join screen each frame: handles back, adds and removes players, updates
   their choices, and when everyone is ready asks for confirmation before starting. Returns 1. */
s32 func_L00_00747DA0(Self_0074C950 *menu) {
    Menu_0074C950 *dialog;
    Menu_0074C950 *popup;
    Ctx_0074C950 *context;
    s32 title;
    s32 message;

    if (main_pad.flags & 0x40) {
        menu->x298 = 1;
    }
    dialog = mp_menu_manager->menu;
    popup = 0;
    if (dialog != 0 && dialog->active == 1) {
        popup = dialog;
    }
    if (popup != 0) {
        return 1;
    }
    if (main_pad.flags & 0x10) {
        func_L00_007647B0(0x12);
        func_L00_00747D90(menu);
        mp_menu_manager->state = 0x17;
        func_L00_005FED90(0, 0, 0x400);
    }
    func_L00_00747638(menu);
    func_L00_00747908(menu);
    func_L00_00747798(menu);
    func_L00_00747890(menu);
    func_L00_00747A58(menu);
    func_L00_007473D0(menu);
    func_L00_00747C60(menu);
    if (func_L00_007479D0(menu) != 0) {
        context = mp_menu_manager;
        title = text_get(0xFDD);
        message = text_get(0x305C);
        if (mp_menu_show_message_box(context, title, message, 0x14, 0.6f, 0, 0, 0) == 4) {
            func_L00_00747F28(menu);
            return 1;
        }
        menu->x294 = 0;
    }
    return 1;
}
