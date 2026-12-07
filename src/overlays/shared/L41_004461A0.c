#include "common.h"

typedef struct Type2 {
    char _p0[0x8];
    s32 f8;
    s32 fC;
    char _p1[0x74 - 0x10];
    u8 f74;
    char _p2[0x7C - 0x75];
    s32 f7C;
} Type2;

typedef struct Type1 {
    char _p0[0x36];
    u16 f36;
    char _p1[0xAC - 0x38];
    Type2 *fAC;
} Type1;

typedef struct {
    s32 a;
    s32 b;
} Pair;

extern Pair D_003980C8[];

void func_L41_004461A0(Type1 *arg0, s32 arg1)
{
  Type2 *p = arg0->fAC;
  int new_var;
  new_var = 11;
  if (p->f74 != arg1)
  {
    p->f74 = arg1;
    p->f7C = 0;
    p->f8 = D_003980C8[p->f74].a;
    p->fC = D_003980C8[p->f74].b;
    arg0->f36 = (arg0->f36 & 0x87FF) | (p->f74 << new_var);
  }
}
