#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void upload_frame_moby_textures(s32);
extern void func_00679408(void);
extern s32 vram_alloc_ptr;

// Run the global-parameter call, then the follow-up.
void moby_textures_upload_pass(void) {
    upload_frame_moby_textures(vram_alloc_ptr);
    func_00679408();
}
