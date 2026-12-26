#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct GuiRect {s32 x0; s32 y0; f32 x1; f32 y1; s32 f10; s32 f14;} GuiRect;
typedef struct GuiGroupData {s32 children[104];s32 f1A0;void *custom_layout;s32 child_count;s32 f1AC;GuiRect content_rect;} GuiGroupData;
typedef struct GuiGroup {s32 f0; s32 f4; void *vtable; char fC[0x34];GuiGroupData f40;} GuiGroup;
extern u8 gui_group_vtable[];
extern void gui_element_init(GuiGroup *);
extern void gui_object_release(void *);
extern void gui_group_set_flag_bits(GuiGroup *,s32,s32);
/* Constructs an element group: an empty 104-slot child list, a content rectangle covering the
   whole group and all group flags clear. */
GuiGroup *gui_group_init(GuiGroup *group) {
 GuiGroupData *p; GuiRect *q; s32 *v; s32 i; void *obj;
 gui_element_init(group);
 p=&group->f40;
 group->vtable=gui_group_vtable;
 v=p->children;
 i=0x67;
 do { *v=0; --i; ++v; }while(i!=-1);
 q=&p->content_rect;
 p->custom_layout=0;
 i=0x67;
 p->content_rect.x0=0;
 v=&group->f40.children[103];
 q->y0=0;
 q->x1=1.0f;
 q->f10=0;
 q->y1=1.0f;
 q->f14=0;
 do { *v=0; --i; --v; }while(i>=0);
 obj=group->f40.custom_layout;
 group->f40.f1A0=0;
 group->f40.content_rect.y0=0;
 group->f40.content_rect.y1=1.0f;
 group->f40.content_rect.x1=1.0f;
 group->f40.content_rect.x0=0;
 if(obj)gui_object_release(obj);
 group->f40.custom_layout=0;
 group->f40.child_count=0;
 gui_group_set_flag_bits(group,1,0);
 gui_group_set_flag_bits(group,2,0);
 gui_group_set_flag_bits(group,4,0);
 gui_group_set_flag_bits(group,8,0);
 return group;
}
