/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 ui_widget_alloc(s32);
extern void button_tag_init(void *, s32, s32);
/* Factory creation: allocates a 0x15C-byte widget, constructs it and stores it through the third
   argument. */
void button_tag_module_create(s32 a, s32 element, void **out_widget, s32 d, s32 context)
{
 void *widget=(void *)ui_widget_alloc(0x15c); button_tag_init(widget,element,context); *out_widget=widget;
}
