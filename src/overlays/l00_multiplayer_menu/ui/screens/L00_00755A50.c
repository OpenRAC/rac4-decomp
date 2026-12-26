#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad0[0x58 / 4];
    void *methods;
} PageObject;

typedef struct {
    s32 pad0[0x140 / 4];
    void (*refresh)(void *);
} PageMethods;

extern s32 frontend_return_screen;
s32 mp_profile_card_next_step = 0;

/* Requests game state 0x10, sets `frontend_return_screen` to 6, calls the page's refresh method and sets
   `mp_profile_card_next_step` to 3. */
void func_L00_00755A50(void *page)
{
  PageObject *p0;
  void **new_var;
  PageMethods *p1;
  func_L00_005F5068(0x10, 1, 1, 0, 0);
  frontend_return_screen = 6;
  p0 = (PageObject *) page;
  new_var = &p0->methods;
  p1 = (PageMethods *) (*new_var);
  p1->refresh(page);
  mp_profile_card_next_step = 3;
}
