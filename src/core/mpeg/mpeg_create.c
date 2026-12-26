/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x68];
} MpegPicture;
typedef struct {
    MpegPicture *a;
    MpegPicture *b;
    s32 pad;
    MpegPicture *c;
} MpegPictureSet;
typedef struct {
    u8 pad0[0xC];
    s32 error_callback;
    u8 pad10[0x18 - 0x10];
    s32 input_callback;
    u8 pad1C[0x24 - 0x1C];
    s32 (*stop_dma_callback)();
    u8 pad28[0x30 - 0x28];
    s32 (*restart_dma_callback)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 time_stamp_callback;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 interpolate_time_stamps;
    long frame_duration;
    s32 last_pts;
    s32 rounding_count;
    long last_field_count;
    s32 i_picture_limit;
    s32 p_picture_limit;
    s32 b_picture_limit;
    u8 padB4[0xC0 - 0xB4];
    s32 first_output_index;
    s32 convert_output;
    s32 fC8[14];
    long pending_pts;
    s32 pending_pts_state;
    s32 first_frame_memory;
    s32 second_frame_memory;
    s32 third_frame_memory;
    s32 arena[4];
    u8 pad128[0x1C8 - 0x128];
    MpegPictureSet g[3];
    MpegPicture fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 gop_base_number;
    s32 max_display_number;
    s32 new_gop;
    void *mpeg;
} MpegDecoder;
typedef struct {
    s32 width;
    s32 height;
    s32 frame_index;
    u8 padC[0x10 - 0xC];
    long first_pts;
    long first_dts;
    long first_flags;
    long second_pts;
    long second_dts;
    long second_flags;
    MpegDecoder *decoder;
} Mpeg;
extern char str_the_size_of_work_area_is[];
extern char str_internal_alignment_error_bstag[];
extern char str_internal_alignment_error_idct[];
extern s32 libc_memset(s32, s32, s32);
extern s32 mpeg_error();
extern s32 mpeg_error_format(void *, char *, ...);
extern void mpeg_arena_init();
extern u32 mpeg_alloc_aligned();
extern void mpeg_assign_work_buffers();
extern s32 mpeg_reset();
extern s32 mpeg_clear_ref_buffers();
extern s32 mpeg_arena_set_mark();
extern s32 mpeg_stop_ipu_dma();
extern s32 mpeg_restart_ipu_dma();

/* from rac3-decomp's func_001350A8 */
s32 mpeg_create(Mpeg *mp, u8 *work, s32 size)
{
    MpegDecoder *d;
    s32 off;
    s32 rest;
    u32 t;
    libc_memset((s32)work, 0, size);
    d = (MpegDecoder *)((((u32)work + 3) >> 2) << 2);
    off = (u8 *)d - work;
    rest = size - off;
    if (rest < 0x19A0) {
        mpeg_error(d, str_the_size_of_work_area_is);
        return 0;
    }
    mp->decoder = d;
    mpeg_arena_init(d->arena, (u8 *)d + 0x19A0, rest - 0x19A0);
    mp->width = 0;
    mp->height = 0;
    mp->frame_index = 0;
    mp->first_pts = -1;
    mp->first_dts = -1;
    mp->first_flags = 0;
    mp->second_pts = -1;
    mp->second_dts = -1;
    mp->second_flags = 0;
    d->fC8[0] = 0;
    d->fC8[1] = 0;
    d->fC8[2] = 0;
    d->fC8[3] = 0;
    d->fC8[4] = 0;
    d->fC8[5] = 0;
    d->fC8[6] = 0;
    d->fC8[7] = 0;
    d->fC8[8] = 0;
    d->fC8[9] = 0;
    d->fC8[10] = 0;
    d->fC8[11] = 0;
    d->fC8[12] = 0;
    d->fC8[13] = 0;
    d->pending_pts_state = 0;
    d->error_callback = 0;
    d->input_callback = 0;
    d->f3C = 0;
    d->time_stamp_callback = 0;
    d->f54 = 0;
    d->pending_pts = -1;
    d->stop_dma_callback = mpeg_stop_ipu_dma;
    d->restart_dma_callback = mpeg_restart_ipu_dma;
    d->f60 = mpeg_alloc_aligned(d, d->arena, 0x800, 8);
    d->f64 = 0;
    d->first_frame_memory = 0;
    d->second_frame_memory = 0;
    d->third_frame_memory = 0;
    d->interpolate_time_stamps = 0;
    d->frame_duration = 0;
    d->last_pts = -1;
    d->last_field_count = 0;
    d->rounding_count = 0;
    d->first_output_index = 0;
    d->i_picture_limit = -1;
    d->p_picture_limit = -1;
    d->b_picture_limit = -1;
    d->mpeg = mp;
    d->convert_output = 1;
    mpeg_assign_work_buffers(d);
    mpeg_reset(mp);
    mpeg_clear_ref_buffers(mp);
    d->g[0].a = &d->fb[0];
    d->g[0].b = &d->fb[1];
    d->g[0].c = &d->fb[2];
    d->g[1].a = &d->fb[3];
    d->g[1].b = &d->fb[4];
    d->g[1].c = &d->fb[5];
    d->g[2].a = &d->fb[6];
    d->g[2].b = &d->fb[7];
    d->g[2].c = &d->fb[8];
    mpeg_arena_set_mark(d->arena);
    d->max_display_number = -1;
    d->gop_base_number = 0;
    d->new_gop = 0;
    t = ((u32)d + 0x40) & 0x3F;
    if (t) {
        mpeg_error_format(d, str_internal_alignment_error_bstag, t);
        return 0;
    }
    t = ((u32)d + 0x80) & 0x3F;
    if (t) {
        mpeg_error_format(d, str_internal_alignment_error_idct, t);
        return 0;
    }
    return 1;
}
