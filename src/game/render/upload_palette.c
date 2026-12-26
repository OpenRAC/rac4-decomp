/* cflags: -Wuninitialized */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
void copy_aligned(unsigned int arg0, unsigned int arg1, int arg2);
void dma_add_texture_flush_ref(void);
extern int vram_alloc_ptr;
extern int display_list_cursor;
extern u8 gs_small_palette_upload_packet[];
extern u8 gs_palette_upload_packet[];
/* Queues the upload of a palette to video memory and returns its block address. Format 20 takes
   256 bytes, any other 1024. */
int upload_palette(int source, int pixel_format)
{
  int block; // $s0
  int v4; // $v0
  int v5; // $v1

  block = vram_alloc_ptr >> 8;
  if ( pixel_format == 20 )
  {
    copy_aligned(display_list_cursor, (unsigned int)&gs_small_palette_upload_packet, 112);
    vram_alloc_ptr += 256;
  }
  else
  {
    copy_aligned(display_list_cursor, (unsigned int)&gs_palette_upload_packet, 112);
    vram_alloc_ptr += 1024;
  }

  v5 = display_list_cursor;
  *(_DWORD *)(display_list_cursor + 100) = source;
  *(_WORD *)(v5 + 36) = block;
  display_list_cursor += 112;
  dma_add_texture_flush_ref();
  return block;
}
