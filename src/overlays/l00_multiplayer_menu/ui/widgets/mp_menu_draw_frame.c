#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
void play_time_tick_with_pad_idle(void);
void func_L00_005C4BB0(s32);
void func_L00_005AD3A0(void);
void func_L00_00679210(s32, u64, s32);
void func_L00_005AF8B8(s32);
void func_0061E2A0(void);
void func_L00_0061E310(s32);
void func_0061E2D8(void);
void disable_interrupts(void);
void func_L00_005DF160(void);
void enable_interrupts(void);
void func_L00_005DF3A0(void);
void func_L00_005AF9E8(void);
extern void *mp_menu_manager;
/* Runs one draw pass of the multiplayer menu, setting GS register 0x47 and calling the draw
   method of the menu manager when one exists. */
void mp_menu_draw_frame(void) {
    void *object;
    play_time_tick_with_pad_idle();
    func_L00_005C4BB0(0);
    func_L00_005AD3A0();
    func_L00_00679210(0x47, 0x33001, 0);
    func_L00_005AF8B8(0);
    object = mp_menu_manager;
    if (object != 0) (*(void (**)(void *))((u8 *)*(void **)((u8 *)object + 0x58) + 0x1C))(object);
    func_0061E2A0();
    func_L00_0061E310(0);
    func_0061E2D8();
    disable_interrupts();
    func_L00_005DF160();
    enable_interrupts();
    func_L00_005DF3A0();
    func_L00_005AF9E8();
}
