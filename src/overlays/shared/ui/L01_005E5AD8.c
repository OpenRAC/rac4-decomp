#include "common.h"
#include "names/levels.h"

extern u8 D_32FB70[];
extern void func_00659E90(s32, s32);
extern void func_00659F80(s32, s32);
extern void func_0065A238(s32, s32);
extern void func_0065A538(s32, f32, f32);
extern s32 gui_element_set_color_by_id_level(s32 handle, u32 value);
extern s32 func_L00_0069D028(s32, s32);
extern void func_L00_0069DC48(s32);
extern s32 func_L00_0069DC90(void);

/* When a text is given, sets up HUD element 0xE0001 with that text, color and scale and marks
   its timer block active; the previous level selection is restored afterwards. */
void func_L01_005E5AD8(s32 text, s32 color, f32 scale) {
    s32 saved_level = func_L00_0069DC90();

    func_L00_0069DC48(4);
    if (text != 0) {
        u8 *message;

        func_L00_0069D028(0xE0001, 1);
        message = D_32FB70;
        *(f32 *)(message + 0x8) = 2.0f;
        *(f32 *)(message + 0xC) = scale;
        *(s32 *)(message + 0x4) = color;
        *(s32 *)(message + 0x24) = *(s32 *)(message + 0x24) | 1;
        func_00659E90(0xE0001, text);
        func_0065A238(0xE0001, 1);
        func_00659F80(0xE0001, color);
        gui_element_set_color_by_id_level(0xE0001, 0x40000000);
        func_0065A538(0xE0001, scale, scale);
    }
    func_L00_0069DC48(saved_level);
}
