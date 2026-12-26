/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SetVariableTag SetVariableTag;
struct SetVariableTag {
    s32 element;
    char _p4[0xAC];
    void *vtable;
    s32 refresh_delay;
    s32 ip_address;
};

s32 web_get_manager(void);
void web_manager_set_ip_address(s32, s32);
s32 ui_read_int_attribute(s32, s32, s32 *);
s32 ui_read_string_attribute(s32, void *, void *);
void ui_widget_init(void *, s32, s32);
void set_variable_tag_set_defaults(void *);
void set_variable_tag_read_throbber(void *);
void set_variable_tag_read_tty_server(void *);
void set_variable_tag_read_https_buffers(void *);
void set_variable_tag_read_send_buffer(void *);
extern s32 set_variable_tag_vtable[];
extern s32 str_auto_refresh[];
extern s32 str_ipaddress[];

/* Constructor of the page settings widget: builds the base widget, reads its attributes and
   applies the page's default settings. */
void set_variable_tag_init(SetVariableTag *widget, s32 arg1, s32 arg2) {
    ui_widget_init(widget, arg1, arg2);
    widget->vtable = set_variable_tag_vtable;
    set_variable_tag_set_defaults(widget);
    ui_read_int_attribute(widget->element, (s32)str_auto_refresh, &widget->refresh_delay);
    ui_read_string_attribute(widget->element, str_ipaddress, &widget->ip_address);
    if (widget->ip_address != 0) {
        web_manager_set_ip_address(web_get_manager(), widget->ip_address);
    }
    set_variable_tag_read_send_buffer(widget);
    set_variable_tag_read_https_buffers(widget);
    set_variable_tag_read_throbber(widget);
    set_variable_tag_read_tty_server(widget);
}
