/* cflags: -O2 -G8 -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
extern int func_0045E850(int);
extern void func_L00_00713698(int);
extern void func_L00_007144E0(void);
extern s32 func_0011D9A8(void *, const char *, ...);
extern int func_00161138(void);
extern void func_L00_00774290(void *);
extern int func_L00_0077CB80(void *, int, char *, int);
#include "pal/dialog_71d890.h"
struct VTable { char pad[0x144]; int (*kind)(void *); };
struct Obj { char pad[0x58]; struct VTable *vt; char pad5C[0xA8 - 0x5C]; unsigned char type; };
struct Context { char pad[0x108]; struct Obj *obj; char pad10C[0x118 - 0x10C]; int f118; };
struct Session { char pad[0x48]; void *f48; char pad4C[0x60 - 0x4C]; unsigned char *f60; };
extern struct Context *D_00220DD4;
extern struct Session *D_002234A4;
extern int D_003B1738[];
extern char D_00220BF0[];
extern char D_00220C70[];
extern u8 D_00220AE0;
int D_00220AE4 = 0;
int D_00220BD8[1] = {0};
int D_00220BDC = 0;

int func_L00_00713CB0(int a0, unsigned char *a1) {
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
    unsigned char *flags = D_002234A4->f60;
    void *arg = D_002234A4->f48;
    if (func_0011D9A8(a1 + 0x1B, D_00220BF0, &D_00220BDC) == result) {
     int retry;
     if (ctx->obj->vt->kind(ctx->obj) != 0x1C) flags[0x168] = 0;
     D_00220AE0 = 0;
     D_00220AE4 = 0;
     if (~func_00161138()) func_L00_00774290(arg);
     retry = 1;
     do {
      result = func_L00_0077CB80(flags, D_00220BDC, D_00220C70, 1);
      if (result != 0) break;
      {
       int x = func_0045E850(0x2ED6);
       int y = func_0045E850(0x3400);
       if (func_L00_0071D890(ctx, x, y, 0x18, func_L00_0071DD50, 0, 0.6f, 0) == 0x10) {
        result = 1;
        retry = 0;
       }
      }
     } while (result == 0);
     if (retry) {
      D_00220BD8[0] = 1;
      if (ctx->obj->vt->kind(ctx->obj) != 0x1C) ctx->f118 = 0x1C;
     } else {
      D_00220BD8[0] = 0;
      func_L00_00713698(1);
     }
    }
   }
   result = 2;
  }
 }
 return result;
}
