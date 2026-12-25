#include "common.h"
#include "names/pal/game.h"

/* The decoded-picture ring. The vertical-blank handler takes pictures out, so the counters are volatile. */
typedef struct {
    u8 *pixels;
    u8 *packets;
    volatile s32 next; /* volatile: the vertical blank interrupt handler */
    volatile s32 used; /* volatile: the vertical blank interrupt handler */
    s32 count;
} Video;

extern Video *D_00221FA8;
extern s32 func_004F0D68(void *);
extern void func_004F22C8(Video *);
extern s32 video_dec_decode_stream(void *);
extern s32 func_004F1CA8(void *, s32);

s32 func_004F2EA0(u8 *task)
{
    func_004F0D68(task + 0x48);
    func_004F22C8(D_00221FA8);
    video_dec_decode_stream(task);
    while (D_00221FA8->used != 0)
        ;
    return func_004F1CA8(task, 3);
}
