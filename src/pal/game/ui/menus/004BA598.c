#include "common.h"
#include "pal/menu_context.h"
#include "ui_object.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void func_00502670(s32 *);
extern s32 func_00431308(u32);
extern s32 func_005052D0(s32, f32, f32);
extern s32 func_00506978(s32, f32, f32);
extern s32 func_00506E68(s32, s32);
extern s32 func_004A1720(s32);
extern s32 gui_element_set_shadow(s32, s32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00505F00(s32, s32, s32);
extern s32 func_005062D0(u32, const char *);
extern const char *func_0045E850(s32);
extern void func_004BA498(void);
extern s32 func_00506C08(s32, s32);

/* Creates the controls page and places its picture, title and footer elements, then sets their
   texts. */
void func_004BA598(void)
{
    s32 page;

    func_00502670(&controls_page);
    func_00506B70(controls_page);

    func_00431308(ui_id_offset(&controls_page, 1));
    func_005052D0(ui_id_offset(&controls_page, 1), 0.5f, 0.39f);
    func_00506978(ui_id_offset(&controls_page, 1), 0.9f, 0.48f);
    page = controls_page;
    func_00506E68(page, ui_id_offset(&controls_page, 1));

    func_004A1720(ui_id_offset(&controls_page, 100));
    func_005052D0(ui_id_offset(&controls_page, 100), 0.5f, 0.18f);
    func_00506978(ui_id_offset(&controls_page, 100), 1.2f, 1.2f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 100), 1);
    func_005063C0(ui_id_offset(&controls_page, 100), 0x80D0D0D0);
    func_00505F00(ui_id_offset(&controls_page, 100), 3, 3);
    func_005062D0(ui_id_offset(&controls_page, 100), NULL);
    page = controls_page;
    func_00506E68(page, ui_id_offset(&controls_page, 100));

    func_004A1720(ui_id_offset(&controls_page, 19));
    func_005052D0(ui_id_offset(&controls_page, 19), 0.5f, 0.6f);
    func_00506978(ui_id_offset(&controls_page, 19), 1.0f, 1.0f);
    gui_element_set_shadow(ui_id_offset(&controls_page, 19), 1);
    func_005063C0(ui_id_offset(&controls_page, 19), 0x80D0D0D0);
    func_00505F00(ui_id_offset(&controls_page, 19), 3, 3);
    func_005062D0(ui_id_offset(&controls_page, 19), func_0045E850(0x2F12));
    page = controls_page;
    func_00506E68(page, ui_id_offset(&controls_page, 19));

    func_004BA498();
    func_00506C08(15, controls_page);
}
