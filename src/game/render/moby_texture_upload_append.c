#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} DmaTag;

s32 moby_texture_upload_write_chain(s32);
void dma_add_texture_flush_ref(void);
extern s32 vram_alloc_ptr;
extern DmaTag *moby_texture_upload_tag;
extern DmaTag *display_list_cursor;

/* Splices the frame's object texture uploads into the display list with chain tags. */
void moby_texture_upload_append(void) {
    s32 *p;

    p = (s32 *)display_list_cursor++;
    ((s32 *)moby_texture_upload_tag)[0] = 0x20000000;
    ((s32 *)moby_texture_upload_tag)[1] = (s32)display_list_cursor;
    ((s32 *)moby_texture_upload_tag)[2] = 0;
    ((s32 *)moby_texture_upload_tag)[3] = 0;
    vram_alloc_ptr = moby_texture_upload_write_chain(vram_alloc_ptr);
    dma_add_texture_flush_ref();
    ((s32 *)display_list_cursor)[0] = 0x20000000;
    ((s32 *)display_list_cursor)[1] = (s32)(moby_texture_upload_tag + 1);
    ((s32 *)display_list_cursor)[2] = 0;
    ((s32 *)display_list_cursor)[3] = 0;
    display_list_cursor++;
    p[0] = 0x20000000;
    p[1] = (s32)display_list_cursor;
    p[2] = 0;
    p[3] = 0;
}
