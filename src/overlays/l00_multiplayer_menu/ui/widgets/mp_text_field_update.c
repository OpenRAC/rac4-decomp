/* Decompiled by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched). */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x34];
    void (*fn34)(void *, f32 *, f32 *);
    void (*fn38)(void *, f32 *, f32 *);
} WidgetVtable_716DA0;

typedef struct {
    u8 pad0[0x4];
    s32 state;
    u8 pad8[0xC];
    void *label_element;
    char label[0x40];
    WidgetVtable_716DA0 *vtable;
    void *value_element;
    char text[0xCC];
    void *edit_label_element;
    void *unk130;
    void *before_cursor_element;
    void *cursor_element;
    void *unk13C;
    u8 pad140[0x20];
    u8 is_editing;
    u8 edit_text[0xCB];
    s32 unk22C;
    s32 cursor_position;
    s32 blink_timer;
    s32 unk238;
    u8 pad23C[0x4];
    u8 unk240;
    char before_cursor_text[0xC8];
    char cursor_text[2];
    char unk30B[0xC8];
    u8 is_masked;
    char masked_text[0xC8];
} MpTextField;

extern char mp_text_field_mask_char[];
extern char mp_text_field_char_format[];
extern char mp_text_field_cursor_text[];
extern char mp_text_field_cursor_off_text[];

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

static inline u32 get_color_716DA0(MpTextField *s1) {
    s32 v1 = s1->state;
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

/* Draws the field: label and value text in the state color, and while editing the text split
   around a blinking cursor. */
void mp_text_field_update(MpTextField *field)
{
  f32 sp0[4];
  f32 sp10;
  f32 sp14;
  void *new_var;
  f32 sp18;
  f32 sp1C;
  u32 s2;
  if (field->state == 0)
  {
    return;
  }
  if (field->is_masked != 0)
  {
    s32 len;
    s32 i;
    func_11A518(field->masked_text, 0, 0xC8);
    len = func_11AB04(field->text);
    for (i = 0; i < len; i++)
    {
      func_11A5D0(field->masked_text, mp_text_field_mask_char);
    }

  }
  if ((field->label_element != ((void *) 0)) || (field->value_element != ((void *) 0)))
  {
    if (field->state == 1)
    {
      if (field->label_element != ((void *) 0))
      {
        func_69CC48(field->label_element, 1, 0);
      }
      if (field->value_element != ((void *) 0))
      {
        func_69CC48(field->value_element, 1, 0);
      }
      return;
    }
    if (field->label_element != ((void *) 0))
    {
      func_69CC48(field->label_element, 1, 1);
    }
    if (field->value_element != ((void *) 0))
    {
      func_69CC48(field->value_element, 1, 1);
    }
    s2 = get_color_716DA0(field);
    if (field->label_element != ((void *) 0))
    {
      func_69D318(field->label_element, field->label);
      func_69D408(field->label_element, s2);
    }
    if (field->value_element != ((void *) 0))
    {
      if (field->unk238 == 0)
      {
        if (field->unk240 != 0)
        {
          func_69E7A8(field->value_element, 1);
        }
        else
        {
          func_69E7A8(field->value_element, 0);
        }
      }
      if (field->is_editing != 0)
      {
        func_69D318(field->value_element, field->edit_text);
      }
      else
      {
        new_var = field->value_element;
        if (field->is_masked != 0)
        {
          func_69D318(new_var, field->masked_text);
        }
        else
        {
          func_69D318(field->value_element, field->text);
        }
      }
      func_69D408(field->value_element, s2);
    }
    return;
  }
  if (((s32) field->edit_label_element) == (-1))
  {
    return;
  }
  if (field->state == 1)
  {
    func_69CC48(field->edit_label_element, 1, 0);
    func_69CC48(field->unk130, 1, 0);
    func_69CC48(field->before_cursor_element, 1, 0);
    func_69CC48(field->cursor_element, 1, 0);
    func_69CC48(field->unk13C, 1, 0);
    return;
  }
  func_69CC48(field->edit_label_element, 1, 1);
  func_69CC48(field->unk130, 1, 1);
  s2 = get_color_716DA0(field);
  field->vtable->fn34(field, &sp10, &sp14);
  field->vtable->fn38(field, &sp18, &sp1C);
  if (field->is_editing != 0)
  {
    f32 f20 = 0.005f;
    func_69D318(field->edit_label_element, field->label);
    func_69BED8(field->edit_label_element, sp10, sp14);
    func_69D408(field->edit_label_element, s2);
    func_69D2F0(field->edit_label_element, sp0);
    sp10 = sp0[2] + f20;
    func_69BED8(field->unk130, sp10, sp14);
    func_69D2F0(field->unk130, sp0);
    sp10 = sp0[2] + f20;
    if (field->cursor_position > 0)
    {
      func_11AFC8(field->before_cursor_text, field->edit_text, field->cursor_position);
      field->before_cursor_text[field->cursor_position] = 0;
      field->vtable->fn34(field, &sp10, &sp14);
      func_69D318(field->before_cursor_element, field->before_cursor_text);
      func_69D408(field->before_cursor_element, s2);
      func_69CC48(field->before_cursor_element, 1, 1);
      func_69D2F0(field->before_cursor_element, sp0);
      sp10 = sp0[2];
    }
    else
    {
      func_69CC48(field->before_cursor_element, 1, 0);
    }
    if (field->cursor_position >= 0)
    {
      if (field->edit_text[field->cursor_position] != ' ')
      {
        func_11D920(field->cursor_text, mp_text_field_char_format, field->edit_text[field->cursor_position]);
      }
      else
      {
        field->blink_timer = (field->blink_timer + 1) % 20;
        if (field->blink_timer >= 10)
        {
          func_11D920(field->cursor_text, mp_text_field_cursor_text);
        }
        else
        {
          func_11D920(field->cursor_text, mp_text_field_cursor_off_text);
        }
      }
      func_69D318(field->cursor_element, field->cursor_text);
      func_69BED8(field->cursor_element, sp10, sp14);
      func_69D408(field->cursor_element, 0x80DDDDDD);
      func_69CC48(field->cursor_element, 1, 1);
      func_69D2F0(field->cursor_element, sp0);
      sp10 = sp0[2];
    }
    else
    {
      func_69CC48(field->cursor_element, 1, 0);
    }
    if (field->cursor_position < (field->unk22C - 1))
    {
      do
      {
        if (field->cursor_position >= 0)
        {
          s32 n = (field->unk22C - field->cursor_position) - 1;
          func_11AFC8(field->unk30B, &field->edit_text[field->cursor_position + 1], n);
          field->unk30B[(field->unk22C - field->cursor_position) - 1] = 0;
        }
        else
        {
          func_11A9EC(field->unk30B, field->edit_text);
        }
        func_69D318(field->unk13C, field->unk30B);
        func_69BED8(field->unk13C, sp10, sp14);
      }
      while (0);
      func_69D408(field->unk13C, s2);
      func_69CC48(field->unk13C, 1, 1);
    }
    else
    {
      func_69CC48(field->unk13C, 1, 0);
    }
  }
  else
  {
    func_69CC48(field->before_cursor_element, 1, 1);
    func_69CC48(field->cursor_element, 1, 0);
    func_69CC48(field->unk13C, 1, 0);
    func_69D318(field->edit_label_element, field->label);
    func_69BED8(field->edit_label_element, sp10, sp14);
    func_69D408(field->edit_label_element, s2);
    func_69D2F0(field->edit_label_element, sp0);
    sp10 = sp0[2] + 0.005f;
    func_69BED8(field->unk130, sp10, sp14);
    func_69D408(field->unk130, s2);
    field->is_masked++;
    field->is_masked--;
    if (field->unk238 != 0)
    {
      field->vtable->fn34(field, &sp10, &sp14);
    }
    else
    {
      if (field->unk240 == 0)
      {
        func_69E7A8(field->before_cursor_element, 0);
      }
      func_69CE38(field->before_cursor_element, 2, 3);
    }
    if (field->is_masked != 0)
    {
      func_69D318(field->before_cursor_element, field->masked_text);
    }
    else
    {
      func_69D318(field->before_cursor_element, field->text);
    }
    func_69D408(field->before_cursor_element, s2);
  }
}
