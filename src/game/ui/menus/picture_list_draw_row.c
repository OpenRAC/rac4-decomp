/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
int text_get(int arg0);
int ui_id_offset(void * arg0, int arg1);
int picture_list_row_color(void * arg0);
int gui_element_set_text(int arg0, int arg1);
void gui_element_set_color(unsigned int arg0, unsigned int arg1);
/* Row callback of the picture list: sets the row's title and colors it, highlighted when
   selected. */
void picture_list_draw_row(int a1, int a2, int a3)
{
  void *v5; // $s3
  int *v6; // $s4
  int v7; // $v0
  int v8; // $s0
  unsigned int v9; // $v0
  unsigned int v10; // $s0
  unsigned int v11; // $v0

  v5 = (void *)(a2 + 4);
  v6 = *(int **)(a2 + 8);
  v8 = ui_id_offset((void *)(a2 + 4), 2);
  v7 = text_get(v6[1]);
  gui_element_set_text(v8, v7);
  if ( a3 == *(_DWORD *)(a1 + 84) )
  {
    v9 = ui_id_offset(v5, 2);
    gui_element_set_color(v9, 0x80D0D0D0);
  }
  else
  {
    v10 = ui_id_offset(v5, 2);
    v11 = picture_list_row_color(v6);
    gui_element_set_color(v10, v11);
  }
}
