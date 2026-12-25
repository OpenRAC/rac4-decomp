/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
extern int func_01EF2D88(s32 *, s32);
extern s32 func_01EF2CC4(void);
extern void ** func_01EF2C14(void);
extern void ** func_01EF6048(void);
extern void ** func_01EF6BE8(void);
extern void ** func_01EF6470(void);
extern void ** func_01EF72C8(void);
extern void ** select_tag_module_get(void);
extern void ** func_01F03530(void);
extern void ** text_area_tag_module_get(void);
extern void ** text_input_tag_module_get(void);
extern void ** password_input_tag_module_get(void);
extern void ** radio_input_tag_module_get(void);
extern void ** checkbox_input_tag_module_get(void);
extern void ** func_01F001EC(void);
extern void ** func_01F03C88(void);
extern void ** form_tag_module_get(void);
extern void ** func_01F06654(void);
extern void ** func_01F0044C(void);
extern void ** func_01F0379C(void);
extern void ** func_01F04024(void);
extern void ** func_01F04B70(void);
extern void ** func_01F064F4(void);
extern s32 func_01F07C34(void);
extern void ** image_tag_module_get(void);
extern void ** static_image_tag_module_get(void);
extern s32 func_01F0A5F0(void);
extern void ** ui_list_box_factory_get(void);
extern void ** func_01EF6A88(void);
extern void ** func_01F0BB78(void);
extern void ** func_01F0C390(void);
/* Adds every widget type's factory to the factory registry. */
void func_01EF2E24__pal(void)
{
    s32 *registry = (s32 *)func_01EF2CC4();
    func_01EF2D88(registry, (s32)func_01EF2C14());
    func_01EF2D88(registry, (s32)func_01EF6048());
    func_01EF2D88(registry, (s32)func_01EF6BE8());
    func_01EF2D88(registry, (s32)func_01EF6470());
    func_01EF2D88(registry, (s32)func_01EF72C8());
    func_01EF2D88(registry, (s32)select_tag_module_get());
    func_01EF2D88(registry, (s32)func_01F03530());
    func_01EF2D88(registry, (s32)text_area_tag_module_get());
    func_01EF2D88(registry, (s32)text_input_tag_module_get());
    func_01EF2D88(registry, (s32)password_input_tag_module_get());
    func_01EF2D88(registry, (s32)radio_input_tag_module_get());
    func_01EF2D88(registry, (s32)checkbox_input_tag_module_get());
    func_01EF2D88(registry, (s32)func_01F001EC());
    func_01EF2D88(registry, (s32)func_01F03C88());
    func_01EF2D88(registry, (s32)form_tag_module_get());
    func_01EF2D88(registry, (s32)func_01F06654());
    func_01EF2D88(registry, (s32)func_01F0044C());
    func_01EF2D88(registry, (s32)func_01F0379C());
    func_01EF2D88(registry, (s32)func_01F04024());
    func_01EF2D88(registry, (s32)func_01F04B70());
    func_01EF2D88(registry, (s32)func_01F064F4());
    func_01EF2D88(registry, func_01F07C34());
    func_01EF2D88(registry, (s32)image_tag_module_get());
    func_01EF2D88(registry, (s32)static_image_tag_module_get());
    func_01EF2D88(registry, func_01F0A5F0());
    func_01EF2D88(registry, (s32)ui_list_box_factory_get());
    func_01EF2D88(registry, (s32)func_01EF6A88());
    func_01EF2D88(registry, (s32)func_01F0BB78());
    if (!func_01EF2D88(registry, (s32)func_01F0C390())) return;
}
