/* cflags: -O2 -G8 -Wa,-G0 */
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef struct { char a[0x20]; unsigned char state; char b[0x8b]; void *data; char c[0xe]; unsigned char flags; } Obj;
typedef struct { char a[0x128]; int count; float rate; float value; } Data;
extern int energy_field_start(Obj *);
extern int func_L05_003E6DC0(Obj *);
extern int energy_field_is_anyone_near(Obj *);
extern void sound_play_moby_pal(int,int,Obj *);
extern int timer_tick_pal(int *);
extern float math_lerp_cosine(float,float,float);
extern int sound_voice_is_active(int,Obj *);
extern void func_00474368(Obj *,int,int);
extern void sound_stop_by_index(int,Obj *);
extern void energy_field_queue_draw(Obj *);
static inline int enter(Obj *o) { if ((o->flags ^ 1) & 1) { o->flags |= 1; return 1; } return 0; }
void energy_field_update(Obj *o) {
 Data *d = (Data *)o->data;
 if (energy_field_start(o)) return;
 if (func_L05_003E6DC0(o)) return;
 switch(o->state) {
 case 1:
  if (enter(o)) d->value=0.0f;
  if (energy_field_is_anyone_near(o)) func_00474368(o,2,-1);
  break;
 case 2:
  if (enter(o)) { d->count=25; d->rate=0.04f; sound_play_moby_pal(0,0,o); }
  timer_tick_pal(&d->count);
  d->value=math_lerp_cosine(1.0f,0.0f,(float)d->count*d->rate);
  if (d->value>=1.0f) func_00474368(o,3,-1);
  break;
 case 3:
  if (enter(o)) { d->count=50; d->value=1.0f; }
  if (!sound_voice_is_active(2,o)) sound_play_moby_pal(2,4,o);
  if (timer_tick_pal(&d->count) && !energy_field_is_anyone_near(o)) func_00474368(o,4,-1);
  break;
 case 4:
  if (enter(o)) { d->count=25; d->rate=0.04f; sound_stop_by_index(2,o); sound_play_moby_pal(1,0,o); }
  timer_tick_pal(&d->count);
  d->value=math_lerp_cosine(0.0f,1.0f,(float)d->count*d->rate);
  if (d->value<=0.0f) func_00474368(o,1,-1);
  break;
 case 5: break;
 }
 energy_field_queue_draw(o);
}
