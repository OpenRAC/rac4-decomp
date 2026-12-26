/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
extern int ui_factory_registry_add(s32 *, s32);
extern s32 ui_factory_registry_get_instance(void);
extern void ** text_tag_module_get(void);
extern void ** button_tag_module_get(void);
extern void ** rectangle_tag_module_get(void);
extern void ** line_tag_module_get(void);
extern void ** quick_link_tag_module_get(void);
extern void ** select_tag_module_get(void);
extern void ** grid_tag_module_get(void);
extern void ** text_area_tag_module_get(void);
extern void ** text_input_tag_module_get(void);
extern void ** password_input_tag_module_get(void);
extern void ** radio_input_tag_module_get(void);
extern void ** checkbox_input_tag_module_get(void);
extern void ** submit_input_tag_module_get(void);
extern void ** hidden_input_tag_module_get(void);
extern void ** form_tag_module_get(void);
extern void ** page_id_tag_module_get(void);
extern void ** logout_tag_module_get(void);
extern void ** popup_tag_module_get(void);
extern void ** redirect_tag_module_get(void);
extern void ** data_tag_module_get(void);
extern void ** list_box_tag_module_get(void);
extern s32 login_tag_module_get(void);
extern void ** image_tag_module_get(void);
extern void ** static_image_tag_module_get(void);
extern s32 ui_form_handler_get(void);
extern void ** ui_list_box_factory_get(void);
extern void ** set_variable_tag_module_get(void);
extern void ** ticker_tag_module_get(void);
extern void ** browser_init_tag_module_get(void);
/* Adds every widget type's factory to the factory registry. */
void ui_register_widget_factories(void)
{
    s32 *registry = (s32 *)ui_factory_registry_get_instance();
    ui_factory_registry_add(registry, (s32)text_tag_module_get());
    ui_factory_registry_add(registry, (s32)button_tag_module_get());
    ui_factory_registry_add(registry, (s32)rectangle_tag_module_get());
    ui_factory_registry_add(registry, (s32)line_tag_module_get());
    ui_factory_registry_add(registry, (s32)quick_link_tag_module_get());
    ui_factory_registry_add(registry, (s32)select_tag_module_get());
    ui_factory_registry_add(registry, (s32)grid_tag_module_get());
    ui_factory_registry_add(registry, (s32)text_area_tag_module_get());
    ui_factory_registry_add(registry, (s32)text_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)password_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)radio_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)checkbox_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)submit_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)hidden_input_tag_module_get());
    ui_factory_registry_add(registry, (s32)form_tag_module_get());
    ui_factory_registry_add(registry, (s32)page_id_tag_module_get());
    ui_factory_registry_add(registry, (s32)logout_tag_module_get());
    ui_factory_registry_add(registry, (s32)popup_tag_module_get());
    ui_factory_registry_add(registry, (s32)redirect_tag_module_get());
    ui_factory_registry_add(registry, (s32)data_tag_module_get());
    ui_factory_registry_add(registry, (s32)list_box_tag_module_get());
    ui_factory_registry_add(registry, login_tag_module_get());
    ui_factory_registry_add(registry, (s32)image_tag_module_get());
    ui_factory_registry_add(registry, (s32)static_image_tag_module_get());
    ui_factory_registry_add(registry, ui_form_handler_get());
    ui_factory_registry_add(registry, (s32)ui_list_box_factory_get());
    ui_factory_registry_add(registry, (s32)set_variable_tag_module_get());
    ui_factory_registry_add(registry, (s32)ticker_tag_module_get());
    if (!ui_factory_registry_add(registry, (s32)browser_init_tag_module_get())) return;
}
