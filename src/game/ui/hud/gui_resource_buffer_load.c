#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern void *gui_resource_buffer_get(void);
extern s32 disc_file_table[];

/* Reads the GUI's file from the disc into its buffer. */
void gui_resource_buffer_load(void) {
    disc_read_wait(1);
    disc_read_blocking(0, (u32)gui_resource_buffer_get(), disc_file_table[590] + disc_file_table[423], disc_file_table[591], 0, 0, 0);
}
