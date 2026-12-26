/* cflags: -O2 -G8 -Wa,-G0 */
#include "names/pal/game.h"
typedef unsigned int u128 __attribute__((mode(TI)));
typedef unsigned long u64;
typedef struct MobyD1bPvars { u128 a; u128 b; u128 c; char p30[4]; int x34,x38; float x3c; char p40[4]; float x44; } MobyD1bPvars;
extern void *moby_spawn_pal(int, int);
void *func_L01_004AC708__pal(char *owner, u128 first, u128 second, float x, float y) {
 char *moby = moby_spawn_pal(0xd1b, 0x80);
 if (moby) {
  MobyD1bPvars *vars;
  *(unsigned char *)(moby+0x30)=255; *(unsigned short *)(moby+0x32)=255; *(unsigned char *)(moby+0x31)=1; moby[0x20]=0; *(char **)(moby+0xb8)=owner;
  vars = *(MobyD1bPvars **)(moby+0xac); *(u64 *)(moby+0x38)=*(u64 *)(owner+0x38); *(u128 *)(moby+0x10)=vars->a;
  vars->x44=y*0.020000001f; vars->a=first; vars->c=second; vars->x3c=x; vars->x38=0; vars->x34=0;
 }
 return moby;
}
