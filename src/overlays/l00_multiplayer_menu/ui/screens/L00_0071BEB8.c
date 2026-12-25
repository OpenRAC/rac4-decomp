#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad[0x240]; s32 f240; } MultiplayerMenu;

extern void *image_unpacker_get(s32);
extern s32 func_004A2D90(void *, s32, s32);
extern s32 gui_element_find_level(u32);
extern void func_0050DDC0(void *, s32);
extern s32 gui_element_set_image_index_level(s32, u32);
extern s32 gui_element_set_visible(s32, s32);
extern u8 D_0036DED0[];
extern u8 D_003846D0[];
extern u8 D_0039AED0[];
extern s32 D_004D6DE8[];

/* Submit one menu message in the mode selected by the caller. */
void func_L00_0071BEB8(void *menu, s32 message, s32 mode, s32 flags, u32 extra) {
    u8 *data;
    void *handle;
    s32 *slot;
    s32 temp;
    u8 *vt;
    void (*fn)(void *, s32);
    s32 field;

    if (mode == 1) {
        goto mode1;
    }
    if (mode < 2) {
        return;
    }
    if (mode == 2) {
        goto mode2;
    }
    if (mode == 3) {
        goto mode3;
    }
    return;
mode1:
    data = D_0036DED0;
    goto join;
mode2:
    data = D_003846D0;
    goto join;
mode3:
    data = D_0039AED0;
join:
    handle = image_unpacker_get(mode);
    slot = D_004D6DE8 + message;
    func_004A2D90(handle, *slot, (s32)data);
    handle = image_unpacker_get(mode);
    vt = *(u8 **)((u8 *)handle + 4);
    fn = *(void (**)(void *, s32))(vt + 8);
    fn(handle, 0);
    field = ((MultiplayerMenu *)menu)->f240;
    temp = gui_element_find_level(field | flags);
    handle = image_unpacker_get(mode);
    func_0050DDC0((void *)temp, (s32)handle);
    field = ((MultiplayerMenu *)menu)->f240;
    gui_element_set_image_index_level(field | flags, mode);
    field = ((MultiplayerMenu *)menu)->f240;
    gui_element_set_visible(field | flags, 1);
    if (extra != 0xFFFFFFFF) {
        field = ((MultiplayerMenu *)menu)->f240;
        gui_element_set_visible(field | (s32)extra, 0);
    }
}
