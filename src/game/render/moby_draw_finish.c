#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void moby_texture_upload_append(void);
extern void shadow_volumes_queue(void);
extern void moby_upload_palettes(void);
extern void moby_draw_run_command_list(void);

extern s32 D_221448;
extern s32 moby_palette_upload_cursor_short;
extern s32 moby_palette_upload_list_short;

/* Finishes moby drawing: appends texture uploads, the command list, the optional effect chain
   and the palette uploads. */
void moby_draw_finish(void) {
    u32 var_v1;

    moby_texture_upload_append();
    moby_draw_run_command_list();
    var_v1 = moby_palette_upload_cursor_short;
    if (D_221448 != 0) {
        shadow_volumes_queue();
        var_v1 = moby_palette_upload_cursor_short;
    }
    if ((u32)&moby_palette_upload_list_short < var_v1) {
        moby_upload_palettes();
    }
}
