/* cflags: -O2 -G8 -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
extern int func_0045E850(int);
extern void func_L00_00713698(int);
extern void func_L00_007144E0(void);
extern int func_0011D9A8(void *, void *, void *, void *);
extern char *func_0011A9EC(char *, char *);
extern int func_00161138(void);
extern int func_L00_0070FA00(int, int, char *, int);
#include "pal/dialog_71d890.h"
struct Obj { char pad[168]; unsigned char type; };
struct Context { char pad[264]; struct Obj *obj; };
extern struct Context *D_00220DD4;
extern int D_003B1738[];
extern char D_00220C60[];
extern char D_002234B8;
int D_00220BD8 = 0;
int D_00220BE0 = 0;
int D_00220BE4 = 0;
/* Stored as a byte here (sb through $gp); src/pal/game/0050D870.c defines and reads it as a u32. */
u8 D_L00_00220BE8 = 1;

int func_L00_00713B40(int a0, unsigned char *a1) {
 int result = 1;
 struct Context *ctx = D_00220DD4;
 func_L00_007144E0();
 if (a0 == 2) {
  struct Obj *p = ctx->obj;
  struct Obj *q = 0;
  if (p) { if (p->type != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (D_003B1738[0] != -1) ok = result;

   if (ok) {
    if (func_0011D9A8(a1 + 0x1B, D_00220C60, &D_00220BE0, &D_00220BE4) == a0) {
     int busy;
     char *buf;
     D_L00_00220BE8 = 0;
     buf = &D_002234B8;
     D_002234B8 = 0;
     if (a1[0x2C] == 0x3A) {
      D_L00_00220BE8 = result;
      func_0011A9EC(buf, (char *)a1 + 0x2D);
     }
     if (!~func_00161138()) busy = func_L00_0070FA00(D_00220BE0, D_00220BE4, buf, 0);
     else busy = 1;
     if (busy) {
      D_00220BD8 = 2;
     } else {
      int x = func_0045E850(0x33F0);
      int y = func_0045E850(0x3401);
      func_L00_0071D890(ctx,x,y,4,func_L00_0071DD50,0,0.6f,0);
      func_L00_00713698(1);
     }
    }
   }
   result = 2;
  }
 }
 return result;
}
