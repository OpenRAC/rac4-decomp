/* cflags: -Os -mno-split-addresses -fno-schedule-insns2 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void ui_widget_init(void *,s32,s32);
extern void *web_copy_string(void *,const void *,s32);
extern s32 xml_node_attribute(s32, void *);
extern char popup_tag_vtable[],str_popup_tag[],str_class_12[];
/* Initializes a record and looks up a named value. */
void popup_tag_init(u8 *p,s32 a,s32 b)
{
 ui_widget_init(p,a,b); *(void**)(p+0xb0)=popup_tag_vtable; web_copy_string(p+0x38,str_popup_tag,0x40); *(void**)(p+0xa0)=(void *)xml_node_attribute(*(s32 *)p,str_class_12);
}
