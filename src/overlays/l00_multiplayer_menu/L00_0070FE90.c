/* cflags: -O2 -G8 -fno-cse-follow-jumps -fno-cse-skip-blocks */
#include "common.h"
extern int func_0045E038(int);
extern void func_L00_0070F878(int);
extern void func_L00_007106C0(void);
extern s32 func_0011D9A8(void *, const char *, ...);
extern int func_00161128(void);
extern void func_L00_0076F280(void *);
extern int func_L00_007777A8(void *, int, char *, int);
typedef s32 (*DialogPredicate)(void);
s32 func_L00_00719EE8(void);
s32 func_L00_00719A28(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
struct VTable { char pad[0x144]; int (*kind)(void *); };
struct Obj { char pad[0x58]; struct VTable *vt; char pad5C[0xA8 - 0x5C]; unsigned char type; };
struct Context { char pad[0x108]; struct Obj *obj; char pad10C[0x118 - 0x10C]; int f118; };
struct Session { char pad[0x48]; void *f48; char pad4C[0x60 - 0x4C]; unsigned char *f60; };
extern struct Context *D_00220D14;
extern struct Session *D_002233A4;
extern int D_003B1738[];
extern char D_00220B30[];
extern char D_00220BB0[];
extern u8 D_00220A30;
int D_00220A34 = 0;
int D_00220B18[1] = {0};
int D_00220B1C = 0;

int func_L00_0070FE90(int a0, unsigned char *a1) {
 int result = 1;
 struct Context *ctx = D_00220D14;
 func_L00_007106C0();
 if (a0 == 2) {
  struct Obj *p = ctx->obj;
  struct Obj *q = 0;
  if (p) { if (p->type != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (D_003B1738[0] != -1) ok = result;

   if (ok) {
    unsigned char *flags = D_002233A4->f60;
    void *arg = D_002233A4->f48;
    if (func_0011D9A8(a1 + 0x1B, D_00220B30, &D_00220B1C) == result) {
     int retry;
     if (ctx->obj->vt->kind(ctx->obj) != 0x1C) flags[0x168] = 0;
     D_00220A30 = 0;
     D_00220A34 = 0;
     if (~func_00161128()) func_L00_0076F280(arg);
     retry = 1;
     do {
      result = func_L00_007777A8(flags, D_00220B1C, D_00220BB0, 1);
      if (result != 0) break;
      {
       int x = func_0045E038(0x2ED6);
       int y = func_0045E038(0x3400);
       if (func_L00_00719A28(ctx, x, y, 0x18, func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
        result = 1;
        retry = 0;
       }
      }
     } while (result == 0);
     if (retry) {
      D_00220B18[0] = 1;
      if (ctx->obj->vt->kind(ctx->obj) != 0x1C) ctx->f118 = 0x1C;
     } else {
      D_00220B18[0] = 0;
      func_L00_0070F878(1);
     }
    }
   }
   result = 2;
  }
 }
 return result;
}
