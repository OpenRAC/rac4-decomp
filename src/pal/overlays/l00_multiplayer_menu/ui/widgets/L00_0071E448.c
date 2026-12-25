#include "common.h"
#include "names/pal/levels.h"
typedef struct Obj Obj;
typedef struct {u8 a[32]; void (*mode)(Obj*,int,int); u8 b[196]; void (*set)(Obj*,void*); u8 c[80]; void (*refresh)(Obj*);} Ops;
struct Obj {u8 a[88]; Ops *ops; u8 b[76]; u8 x,y; u8 c[422]; int p,q; u8 d[12]; u8 flag; u8 e[235]; int value;};
typedef struct {u8 a[168]; u8 x,y; u8 b[6]; Obj *w[4]; u8 c[384]; int id; u8 d[28]; f32 px,py; Obj *o; u8 ox,oy; int p,q; u8 flag,kind; u8 e[10]; u8 ready; u8 f[7]; u8 data[204]; int value;} Panel;
extern struct {u8 pad[180]; Obj *o;} *D_L00_00220DD4;
extern void func_L00_00741750(Obj*,int),func_L00_0071BAF8(Panel*),gui_element_get_position_level(int,f32*,f32*),func_L00_0069F6B8(int,f32,f32),func_L00_00741020(Obj*,f32,f32),func_00506000(int,int),func_L00_0071F230(Panel*),func_L00_0071F750(void*,int,int),func_L00_007416D8(Obj*,void*);
/* Enters the text entry screen: takes the menu's keyboard, applies type, length, position and
   limits (keeping the old values), hides unused elements, loads the text and marks the screen
   ready. */
void func_L00_0071E448(Panel *screen){
 f32 x,y,a,b,c,d,e,f,dx,dy;
 screen->o=D_L00_00220DD4->o;
 screen->o->flag=screen->flag;
 func_L00_00741750(screen->o,screen->kind);
 { int unbounded = screen->value, clamped;
    if (unbounded >= 200) clamped = 199;
    else clamped = unbounded;
    screen->o->value = clamped; }
 screen->ox=screen->o->x; screen->oy=screen->o->y;
 screen->p=screen->o->p; screen->q=screen->o->q;
 screen->o->x=screen->x; { u8 byteValue = screen->y; screen->o->y = byteValue; }
 func_L00_0071BAF8(screen);
 screen->o->ops->refresh(screen->o);
 if(screen->px!=-1.0f){
 gui_element_get_position_level(screen->id|7,&x,&y);
 dx=screen->px-x; dy=screen->py-y;
 gui_element_get_position_level(screen->id,&a,&b);
 a+=dx; b+=dy;
 func_L00_0069F6B8(screen->id,a,b);
 gui_element_get_position_level(screen->id|3,&c,&d);
 func_L00_00741020(screen->o,c+dx,d+dy);
 }else{
 gui_element_get_position_level(screen->id|3,&e,&f);
 func_L00_00741020(screen->o,e,f);
 }
 func_00506000(screen->id|16,0);
 func_00506000(screen->id|14,0);
 func_00506000(screen->id|13,0);
 func_00506000(screen->id|12,0);
 func_00506000(screen->id|11,0);
 func_00506000(screen->id|10,0);
 func_00506000(screen->id|9,0);
 screen->w[0]->ops->mode(screen->w[0],2,0);
 screen->w[1]->ops->mode(screen->w[1],2,0);
 screen->w[2]->ops->mode(screen->w[2],4,0);
 screen->w[3]->ops->mode(screen->w[3],2,0);
 func_L00_0071F230(screen);
 func_L00_0071F750(screen,3,0);
 func_L00_007416D8(screen->o,screen->data);
 { int unbounded = screen->value, clamped;
    if (unbounded >= 200) clamped = 199;
    else clamped = unbounded;
    screen->o->value = clamped; }
 screen->w[1]->ops->set(screen->w[1],screen->data);
 screen->ready=1;
}
