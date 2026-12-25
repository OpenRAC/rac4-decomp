#include "common.h"
#include "names/game.h"
typedef struct Type3 {s32 f0; s32 f4; f32 f8; f32 fC; s32 f10; s32 f14;} Type3;
typedef struct Type2 {s32 f0[104];s32 f1A0;void *f1A4;s32 f1A8;s32 f1AC;Type3 f1B0;} Type2;
typedef struct Type1 {s32 f0; s32 f4; void *f8; char fC[0x34];Type2 f40;} Type1;
extern u8 D_003D3610[];
extern void gui_element_init(Type1 *);
extern void gui_object_release(void *);
extern void gui_group_set_flag_bits(Type1 *,s32,s32);
/* Constructs an element group: an empty 104-slot child list, a content rectangle covering the
   whole group and all group flags clear. */
Type1 *gui_group_init(Type1 *group) {
 Type2 *p; Type3 *q; s32 *v; s32 i; void *obj;
 gui_element_init(group);
 p=&group->f40;
 group->f8=D_003D3610;
 v=p->f0;
 i=0x67;
 do { *v=0; --i; ++v; }while(i!=-1);
 q=&p->f1B0;
 p->f1A4=0;
 i=0x67;
 p->f1B0.f0=0;
 v=&group->f40.f0[103];
 q->f4=0;
 q->f8=1.0f;
 q->f10=0;
 q->fC=1.0f;
 q->f14=0;
 do { *v=0; --i; --v; }while(i>=0);
 obj=group->f40.f1A4;
 group->f40.f1A0=0;
 group->f40.f1B0.f4=0;
 group->f40.f1B0.fC=1.0f;
 group->f40.f1B0.f8=1.0f;
 group->f40.f1B0.f0=0;
 if(obj)gui_object_release(obj);
 group->f40.f1A4=0;
 group->f40.f1A8=0;
 gui_group_set_flag_bits(group,1,0);
 gui_group_set_flag_bits(group,2,0);
 gui_group_set_flag_bits(group,4,0);
 gui_group_set_flag_bits(group,8,0);
 return group;
}
