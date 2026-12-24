/* Not matching yet: SIZE ours 696 / disc 704 (tools/try_func.py func_L00_0060C9C8 --diff). Not part of the build. */
#include "vu0.h"
extern s32 func_00453508(u8 *);
extern void func_00490AC8(u8 *);
extern void func_004EDD90(void *, void *);

void func_L00_0060C9C8(u8 *particle) {
 extern void func_004EDD90(void *,void *);
 extern s32 func_00453508(u8 *);
 extern void func_00490AC8(u8 *);
 u8 *vars=particle+0x20;
 f32 fade;
 s32 elapsed;
 particle[8]+=vars[8];
 vec_add_ab(particle+0x10,particle+0x10,particle+0x10);
 if(*(f32 *)(particle+0x1c)!=0.0f) {
  if(*(f32 *)(particle+0x1c)==2.0f) func_004EDD90(particle+0x10,particle+0x10);
  *(f32 *)(particle+0x1c)=2.0f;
 }
 *(f32 *)(particle+0xc)*=(*(f32 *)(vars+0xc)-1.0f)*9.60000038f+1.0f;
 if(*(s32 *)(vars+4)==0) {
  if(func_00453508(particle+0xa)) {
   *(s32 *)(vars+4)=1;
   *(s16 *)(particle+0xa)=17;
   *(s32 *)(particle+4)=*(s32 *)vars|0x7f000000;
  } else {
   *(s32 *)(particle+4)=(((s32)((8-*(s16 *)(particle+0xa))*12.0f)+32)<<24)|*(s32 *)vars;
  }
 } else if(*(s32 *)(vars+4)==2) {
  if(func_00453508(particle+0xa)) {
   func_00490AC8(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(vars[10]*((f32)*(s16 *)(particle+0xa)/vars[11])+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  }
 } else if(*(s32 *)(vars+4)==3) {
  func_00453508(particle+0xa);
  elapsed=vars[11]-*(s16 *)(particle+0xa);
  fade=(f32)elapsed / *(f32 *)(vars+0x1c);
  if(fade>1.0f) fade=1.0f;
  *(s32 *)(particle+4)=((s32)(vars[10]*fade+0.0f)<<24)|(*(s32 *)vars&0xffffff);
  if(vars[11]-*(s16 *)(particle+0xa)>=(s32)*(f32 *)(vars+0x1c)) {
   vars[11]-=(s32)*(f32 *)(vars+0x1c);
   *(s32 *)(vars+4)=2;
  }
 } else {
  if(func_00453508(particle+0xa)) {
   func_00490AC8(particle);
  } else {
   *(s32 *)(particle+4)=((s32)(*(s16 *)(particle+0xa)*6.34558821f)<<24)|*(s32 *)vars;
  }
 }
}
