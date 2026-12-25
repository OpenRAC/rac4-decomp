#include "common.h"

typedef struct {
    s32 pad0[0x58 / 4];
    void *field_58;
} L00_00755A50_struct0;

typedef struct {
    s32 pad0[0x140 / 4];
    void (*field_140)(void *);
} L00_00755A50_struct1;

extern s32 D_0021DE80;
s32 D_002215CC = 0;

/* Requests game state 0x10, sets D_0021DE80 to 6, calls the page's refresh method and sets
   D_002215CC to 3. */
void func_L00_00755A50(void *page)
{
  L00_00755A50_struct0 *p0;
  void **new_var;
  L00_00755A50_struct1 *p1;
  func_L00_005F5068(0x10, 1, 1, 0, 0);
  D_0021DE80 = 6;
  p0 = (L00_00755A50_struct0 *) page;
  new_var = &p0->field_58;
  p1 = (L00_00755A50_struct1 *) (*new_var);
  p1->field_140(page);
  D_002215CC = 3;
}
