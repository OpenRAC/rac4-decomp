#include "common.h"
typedef struct Obj Obj;
typedef struct {u8 a[32]; void (*mode)(Obj*,int,int); u8 b[196]; void (*set)(Obj*,void*); u8 c[80]; void (*refresh)(Obj*);} Ops;
struct Obj {u8 a[88]; Ops *ops; u8 b[76]; u8 x,y; u8 c[422]; int p,q; u8 d[12]; u8 flag; u8 e[235]; int value;};
typedef struct {u8 a[168]; u8 x,y; u8 b[6]; Obj *w[4]; u8 c[384]; int id; u8 d[28]; f32 px,py; Obj *o; u8 ox,oy; int p,q; u8 flag,kind; u8 e[10]; u8 ready; u8 f[7]; u8 data[204]; int value;} Panel;
extern struct {u8 pad[180]; Obj *o;} *D_L00_00220D14;
extern void func_L00_00741750(Obj*,int),func_L00_0071BAF8(Panel*),func_L00_0069C340(int,f32*,f32*),func_L00_0069BED8(int,f32,f32),func_L00_00741020(Obj*,f32,f32),func_00504F68(int,int),func_L00_0071B3C8(Panel*),func_L00_0071B8E8(void*,int,int),func_L00_007416D8(Obj*,void*);
void func_L00_0071A5E0(Panel *s){
 f32 x,y,a,b,c,d,e,f,dx,dy;
 s->o=D_L00_00220D14->o;
 s->o->flag=s->flag;
 func_L00_00741750(s->o,s->kind);
 { int unbounded = s->value, clamped;
    if (unbounded >= 200) clamped = 199;
    else clamped = unbounded;
    s->o->value = clamped; }
 s->ox=s->o->x; s->oy=s->o->y;
 s->p=s->o->p; s->q=s->o->q;
 s->o->x=s->x; { u8 byteValue = s->y; s->o->y = byteValue; }
 func_L00_0071BAF8(s);
 s->o->ops->refresh(s->o);
 if(s->px!=-1.0f){
 func_L00_0069C340(s->id|7,&x,&y);
 dx=s->px-x; dy=s->py-y;
 func_L00_0069C340(s->id,&a,&b);
 a+=dx; b+=dy;
 func_L00_0069BED8(s->id,a,b);
 func_L00_0069C340(s->id|3,&c,&d);
 func_L00_00741020(s->o,c+dx,d+dy);
 }else{
 func_L00_0069C340(s->id|3,&e,&f);
 func_L00_00741020(s->o,e,f);
 }
 func_00504F68(s->id|16,0);
 func_00504F68(s->id|14,0);
 func_00504F68(s->id|13,0);
 func_00504F68(s->id|12,0);
 func_00504F68(s->id|11,0);
 func_00504F68(s->id|10,0);
 func_00504F68(s->id|9,0);
 s->w[0]->ops->mode(s->w[0],2,0);
 s->w[1]->ops->mode(s->w[1],2,0);
 s->w[2]->ops->mode(s->w[2],4,0);
 s->w[3]->ops->mode(s->w[3],2,0);
 func_L00_0071B3C8(s);
 func_L00_0071B8E8(s,3,0);
 func_L00_007416D8(s->o,s->data);
 { int unbounded = s->value, clamped;
    if (unbounded >= 200) clamped = 199;
    else clamped = unbounded;
    s->o->value = clamped; }
 s->w[1]->ops->set(s->w[1],s->data);
 s->ready=1;
}
