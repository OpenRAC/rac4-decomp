/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 game_frame_count[];

/* Preserve native word wrapping and reloads across aliased node writes. */

/* Advances a voice playback queue to its next packet and adjusts the buffering delay: skips a
   packet when catching up and pauses playback until enough are queued. */
void voice_queue_advance(void *queue) {
    s32 queued;
    s32 now;
    void *finished;
    void *current;
    void *next;

    finished = (*(void **)((s8 *)(queue) + (0xAAC)));
    (*(s8 *)((s8 *)(queue) + (0xA99))) = 0;
    if (finished != NULL) {
        (*(s8 *)((s8 *)(finished) + (0xA0))) = 0;
        queued = (s32)((u32)(*(s32 *)((s8 *)(queue) + (0xAA0))) - 1U);
        (*(void **)((s8 *)(queue) + (0xAAC))) = (void *) (*(void **)((s8 *)((*(void **)((s8 *)(queue) + (0xAAC)))) + (0x98)));
        (*(s32 *)((s8 *)(queue) + (0xAA0))) = queued;
        if (queued >= 4) {
            now = game_frame_count[0];
            if (((s32)((u32)now - (u32)(*(s32 *)((s8 *)(queue) + (0xAA4))))) >= 0x385) {
                (*(s32 *)((s8 *)(queue) + (0xAA4))) = (s32)((u32)now - 0x258U);
                if ((*(s8 *)((s8 *)(queue) + (0xAA9))) <= 0) {
                    (*(s8 *)((s8 *)(queue) + (0xAA9))) = 1;
                }
            }
        }
        next = (*(void **)((s8 *)(queue) + (0xAAC)));
        if (next != NULL) {
            if ((*(u8 *)((s8 *)(queue) + (0xAA8))) != 0) {
                (*(s8 *)((s8 *)(next) + (0xA0))) = 0;
                (*(void **)((s8 *)(queue) + (0xAAC))) = (void *) (*(void **)((s8 *)((*(void **)((s8 *)(queue) + (0xAAC)))) + (0x98)));
                (*(s32 *)((s8 *)(queue) + (0xAA0))) = (s32) ((s32)((u32)(*(s32 *)((s8 *)(queue) + (0xAA0))) - 1U));
                goto block_8;
            }
        } else {
block_8:
            if ((*(u8 *)((s8 *)(queue) + (0xAA8))) != 0) {
                if ((*(s32 *)((s8 *)(queue) + (0xAA0))) < ((s32) ((f32) (*(s8 *)((s8 *)(queue) + (0xAA9))) * 0.25f) + 3)) {
                    (*(u8 *)((s8 *)(queue) + (0xAA8))) = 0U;
                }
            }
        }
        if (((s32) ((f32) (*(s8 *)((s8 *)(queue) + (0xAA9))) * 0.25f) + 4) < (*(s32 *)((s8 *)(queue) + (0xAA0)))) {
            (*(u8 *)((s8 *)(queue) + (0xAA8))) = 1U;
        }
        current = (*(void **)((s8 *)(queue) + (0xAAC)));
        if (current != NULL) {
            (*(s32 *)((s8 *)(current) + (0x9C))) = 0;
            (*(s8 *)((s8 *)(queue) + (0xA98))) = 0;
            (*(s32 *)((s8 *)(queue) + (0xA9C))) = (s32) (*(u8 *)((s8 *)((*(void **)((s8 *)(queue) + (0xAAC)))) + (0x16)));
        } else {
            (*(s32 *)((s8 *)(queue) + (0xAB0))) = 0;
        }
    }
}
