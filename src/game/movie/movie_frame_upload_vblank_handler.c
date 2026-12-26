/* cflags: -G64 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 D_0021DE68[2];
extern s32 movie_frame_queue;
typedef struct {
    s32 id, f4;
    u32 lists[2];
    s32 f10;
    volatile s32 sent, on, blanks, shown, field, busy; /* volatile: this interrupt handler of the vertical blank */
} Player;
extern Player movie_audio_decoder;
extern u32 *sce_dma_get_chan(s32);
extern void sce_dma_send(u32 *, s32 *);
extern s32 graphics_wait_paths_idle(s32, s32);
extern void dma_build_setup_chain(u32, s32);
extern s32 *vo_buf_get_tag(s32);

/* The interrupt handler of the vertical blank during a movie: sends the half of the next frame that the field on the
 * screen needs. */
s32 movie_frame_upload_vblank_handler(void) {
    u32 *channel = sce_dma_get_chan(2);
    s32 *frame;

    movie_audio_decoder.field = D_0021DE68[1] ? movie_audio_decoder.field ^ 1 : (*(volatile u64 *)0x12001000 >> 13) & 1;
    if (movie_audio_decoder.on != 0) {
        movie_audio_decoder.blanks++;
        movie_audio_decoder.busy = graphics_wait_paths_idle(1, 0);
        if (movie_audio_decoder.busy == 0) {
            frame = vo_buf_get_tag(movie_frame_queue);
            if (frame == 0) {
                CpuSync();
                CpuEnableInt();
                return 0;
            }
            if (movie_audio_decoder.field == 0 && *frame == 2) {
                graphics_wait_paths_idle(0, 0);
                dma_build_setup_chain((movie_audio_decoder.lists[0] & 0x0FFFFFFF) | 0x20000000, 0);
                sce_dma_send(channel, frame + 0x10);
                *frame = 1;
                movie_audio_decoder.sent++;
            } else if (movie_audio_decoder.field == 1 && *frame == 1) {
                graphics_wait_paths_idle(0, 0);
                dma_build_setup_chain((movie_audio_decoder.lists[1] & 0x0FFFFFFF) | 0x20000000, 0);
                sce_dma_send(channel, frame + 0x4FD0);
                *frame = 0;
                movie_audio_decoder.sent++;
                movie_audio_decoder.shown = 1;
            }
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
