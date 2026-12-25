#include "pal/global_002215D0.h"
#include "names/pal/game.h"
typedef struct {
    s32 mode;
    u8 pad[0x4B];
    u8 active;
    s32 field50;
    s32 dispatchMode;
    s32 argument;
} State;
extern State D_003D9C48;
extern void *D_0021DE54;
u8 D_0021FBD4 = 0;
extern void func_0047F868(void), func_00489F10(s32), voice_streams_pause_all(void *, s32), func_00502508(void *), func_004E3138(u32, s32, void *), pad_reset_input(void *);
extern s32 func_00158878(s32), func_0049BE58(s32), func_00157FA8(void), func_00506BB8(void), gui_context_select(s32), func_00506D28(void *);
extern void *func_004D45F0(void);
/* Opens the pause menu: suspends HUD, sound and input handling, records the requested page
   unless one is active, and registers its screen under context 4. */
void func_004D3F70(s32 page)
{
    s32 old;
    func_0047F868();
    func_00158878(0xCD);
    if (func_0049BE58(0) != 24)
        func_00489F10(0);
    voice_streams_pause_all(&D_002215D0__pal, 1);
    func_00157FA8();
    if (!D_003D9C48.active)
        D_003D9C48.mode = page;
    old = func_00506BB8();
    gui_context_select(4);
    func_00502508(func_004D45F0());
    func_00506D28(func_004D45F0());
    gui_context_select(old);
    if (D_0021FBD4) {
        D_0021FBD4 = 0;
        func_004E3138(0xFFFFFFFFU, 0, 0);
    }
    if (D_0021DE54)
        pad_reset_input(D_0021DE54);
}
