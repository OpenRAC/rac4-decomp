/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"

typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, f32 *, f32 *);
    void (*fn38)(void *, f32 *, f32 *);
} WidgetVtable_716DA0;

typedef struct {
    u8 pad0[0x4];
    s32 unk4;
    u8 pad8[0xC];
    void *unk14;
    char unk18[0x40];
    WidgetVtable_716DA0 *vtable;
    void *unk5C;
    char unk60[0xCC];
    void *unk12C;
    void *unk130;
    void *unk134;
    void *unk138;
    void *unk13C;
    u8 pad140[0x20];
    u8 unk160;
    u8 unk161[0xCB];
    s32 unk22C;
    s32 unk230;
    s32 unk234;
    s32 unk238;
    u8 pad23C[0x4];
    u8 unk240;
    char unk241[0xC8];
    char unk309[2];
    char unk30B[0xC8];
    u8 unk3D3;
    char unk3D4[0xC8];
} Widget_716DA0;

extern char D_00220C88[];
extern char D_00220CC8[];
extern char D_00220CD0[];
extern char D_00220CD8[];

void func_11A518(void *, s32, s32);
s32 func_11AB04(void *);
void func_11A5D0(void *, char *);
void func_69CC48(void *, s32, s32);
u32 func_5E6358(u32, u32, s32, s32, s32, s32);
void func_69D318(void *, char *);
void func_69D408(void *, u32);
void func_69E7A8(void *, s32);
void func_69BED8(void *, f32, f32);
void func_69D2F0(void *, f32 *);
void func_11AFC8(void *, void *, s32);
void func_11D920(void *, ...);
void func_11A9EC(void *, void *);
void func_69CE38(void *, s32, s32);

static inline u32 get_color_716DA0(Widget_716DA0 *s1) {
    s32 v1 = s1->unk4;
    if (v1 == 3) {
        return 0x80808080;
    }
    if (v1 == 4) {
        return 0x80D6CBBE;
    }
    if (v1 == 5) {
        return func_5E6358(0x80D6CBBE, 0x66A6BEFA, 0x2D, 1, 0, 1);
    }
    if (v1 == 6) {
        return 0x66A6BEFA;
    }
    return 0x80D6CBBE;
}

void func_L00_00716DA0(Widget_716DA0 *s1)
{
  f32 sp0[4];
  f32 sp10;
  f32 sp14;
  void *new_var;
  f32 sp18;
  f32 sp1C;
  u32 s2;
  if (s1->unk4 == 0)
  {
    return;
  }
  if (s1->unk3D3 != 0)
  {
    s32 len;
    s32 i;
    func_11A518(s1->unk3D4, 0, 0xC8);
    len = func_11AB04(s1->unk60);
    for (i = 0; i < len; i++)
    {
      func_11A5D0(s1->unk3D4, D_00220C88);
    }

  }
  if ((s1->unk14 != ((void *) 0)) || (s1->unk5C != ((void *) 0)))
  {
    if (s1->unk4 == 1)
    {
      if (s1->unk14 != ((void *) 0))
      {
        func_69CC48(s1->unk14, 1, 0);
      }
      if (s1->unk5C != ((void *) 0))
      {
        func_69CC48(s1->unk5C, 1, 0);
      }
      return;
    }
    if (s1->unk14 != ((void *) 0))
    {
      func_69CC48(s1->unk14, 1, 1);
    }
    if (s1->unk5C != ((void *) 0))
    {
      func_69CC48(s1->unk5C, 1, 1);
    }
    s2 = get_color_716DA0(s1);
    if (s1->unk14 != ((void *) 0))
    {
      func_69D318(s1->unk14, s1->unk18);
      func_69D408(s1->unk14, s2);
    }
    if (s1->unk5C != ((void *) 0))
    {
      if (s1->unk238 == 0)
      {
        if (s1->unk240 != 0)
        {
          func_69E7A8(s1->unk5C, 1);
        }
        else
        {
          func_69E7A8(s1->unk5C, 0);
        }
      }
      if (s1->unk160 != 0)
      {
        func_69D318(s1->unk5C, s1->unk161);
      }
      else
      {
        new_var = s1->unk5C;
        if (s1->unk3D3 != 0)
        {
          func_69D318(new_var, s1->unk3D4);
        }
        else
        {
          func_69D318(s1->unk5C, s1->unk60);
        }
      }
      func_69D408(s1->unk5C, s2);
    }
    return;
  }
  if (((s32) s1->unk12C) == (-1))
  {
    return;
  }
  if (s1->unk4 == 1)
  {
    func_69CC48(s1->unk12C, 1, 0);
    func_69CC48(s1->unk130, 1, 0);
    func_69CC48(s1->unk134, 1, 0);
    func_69CC48(s1->unk138, 1, 0);
    func_69CC48(s1->unk13C, 1, 0);
    return;
  }
  func_69CC48(s1->unk12C, 1, 1);
  func_69CC48(s1->unk130, 1, 1);
  s2 = get_color_716DA0(s1);
  s1->vtable->fn34(s1, &sp10, &sp14);
  s1->vtable->fn38(s1, &sp18, &sp1C);
  if (s1->unk160 != 0)
  {
    f32 f20 = 0.005f;
    func_69D318(s1->unk12C, s1->unk18);
    func_69BED8(s1->unk12C, sp10, sp14);
    func_69D408(s1->unk12C, s2);
    func_69D2F0(s1->unk12C, sp0);
    sp10 = sp0[2] + f20;
    func_69BED8(s1->unk130, sp10, sp14);
    func_69D2F0(s1->unk130, sp0);
    sp10 = sp0[2] + f20;
    if (s1->unk230 > 0)
    {
      func_11AFC8(s1->unk241, s1->unk161, s1->unk230);
      s1->unk241[s1->unk230] = 0;
      s1->vtable->fn34(s1, &sp10, &sp14);
      func_69D318(s1->unk134, s1->unk241);
      func_69D408(s1->unk134, s2);
      func_69CC48(s1->unk134, 1, 1);
      func_69D2F0(s1->unk134, sp0);
      sp10 = sp0[2];
    }
    else
    {
      func_69CC48(s1->unk134, 1, 0);
    }
    if (s1->unk230 >= 0)
    {
      if (s1->unk161[s1->unk230] != ' ')
      {
        func_11D920(s1->unk309, D_00220CC8, s1->unk161[s1->unk230]);
      }
      else
      {
        s1->unk234 = (s1->unk234 + 1) % 20;
        if (s1->unk234 >= 10)
        {
          func_11D920(s1->unk309, D_00220CD0);
        }
        else
        {
          func_11D920(s1->unk309, D_00220CD8);
        }
      }
      func_69D318(s1->unk138, s1->unk309);
      func_69BED8(s1->unk138, sp10, sp14);
      func_69D408(s1->unk138, 0x80DDDDDD);
      func_69CC48(s1->unk138, 1, 1);
      func_69D2F0(s1->unk138, sp0);
      sp10 = sp0[2];
    }
    else
    {
      func_69CC48(s1->unk138, 1, 0);
    }
    if (s1->unk230 < (s1->unk22C - 1))
    {
      do
      {
        if (s1->unk230 >= 0)
        {
          s32 n = (s1->unk22C - s1->unk230) - 1;
          func_11AFC8(s1->unk30B, &s1->unk161[s1->unk230 + 1], n);
          s1->unk30B[(s1->unk22C - s1->unk230) - 1] = 0;
        }
        else
        {
          func_11A9EC(s1->unk30B, s1->unk161);
        }
        func_69D318(s1->unk13C, s1->unk30B);
        func_69BED8(s1->unk13C, sp10, sp14);
      }
      while (0);
      func_69D408(s1->unk13C, s2);
      func_69CC48(s1->unk13C, 1, 1);
    }
    else
    {
      func_69CC48(s1->unk13C, 1, 0);
    }
  }
  else
  {
    func_69CC48(s1->unk134, 1, 1);
    func_69CC48(s1->unk138, 1, 0);
    func_69CC48(s1->unk13C, 1, 0);
    func_69D318(s1->unk12C, s1->unk18);
    func_69BED8(s1->unk12C, sp10, sp14);
    func_69D408(s1->unk12C, s2);
    func_69D2F0(s1->unk12C, sp0);
    sp10 = sp0[2] + 0.005f;
    func_69BED8(s1->unk130, sp10, sp14);
    func_69D408(s1->unk130, s2);
    s1->unk3D3++;
    s1->unk3D3--;
    if (s1->unk238 != 0)
    {
      s1->vtable->fn34(s1, &sp10, &sp14);
    }
    else
    {
      if (s1->unk240 == 0)
      {
        func_69E7A8(s1->unk134, 0);
      }
      func_69CE38(s1->unk134, 2, 3);
    }
    if (s1->unk3D3 != 0)
    {
      func_69D318(s1->unk134, s1->unk3D4);
    }
    else
    {
      func_69D318(s1->unk134, s1->unk60);
    }
    func_69D408(s1->unk134, s2);
  }
}
