#include "common.h"
#include "names/game.h"

extern u32 func_00499CA0(void *descriptor, s32 sectorBase);
extern s32 ui_id_offset(s32 *arg0, s32 arg1);
extern void func_004B57C0(void);
extern s32 func_00504338(u32 id, f32 value);
extern s32 func_005043F0(u32 id, f32 value);
extern s32 gui_element_set_image_index(u32 id, s32 amount);
extern s32 func_00506120(u32 id, u32 value);
extern u8 D_00171DEB[];
extern s32 D_001CE368[];
extern s32 D_00221768;
extern s32 D_0022176C;

/* Creates the banner, loads its picture and places its two halves off screen to the left and
   right. */
void func_004B55B0(void) {
    func_004B57C0();
    D_0022176C = func_00499CA0(D_001CE368, -1);
    gui_element_set_image_index(ui_id_offset(&D_00221768, 0x15), 1);
    func_00506120(ui_id_offset(&D_00221768, 0x15), D_0022176C);
    func_00504338(ui_id_offset(&D_00221768, 1), -0.5f);
    func_00504338(ui_id_offset(&D_00221768, 0xB), 1.5f);
    if (D_00171DEB[0] != 0) {
        func_005043F0(ui_id_offset(&D_00221768, 1), 0.405f);
        func_005043F0(ui_id_offset(&D_00221768, 0xB), 0.61f);
    }
}
