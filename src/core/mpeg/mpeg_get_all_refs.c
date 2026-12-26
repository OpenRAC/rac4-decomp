/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    u8 *base;
    u8 pad04[0xC];
    s32 width;
} MpegPicture;
typedef struct {
    u8 pad000[0x130];
    s32 second_field;
    u8 pad134[0x160 - 0x134];
    s32 picture_coding_type;
    u8 pad164[0x184 - 0x164];
    s32 picture_structure;
    u8 pad188[0x1C8 - 0x188];
    MpegPicture *ref_images[12];
    u8 pad1F8[0x5A0 - 0x1F8];
    struct {
        u8 pad0[0x12C];
        s32 n;
        u8 pad130[0x10];
    } mc[2];
    s32 cur;
} MpegDecoder;

extern void mpeg_setup_prediction(MpegDecoder *d, MpegPicture *ref, s32 sfield, s32 dfield, s32 yofs, s32 h, s32 bx, s32 by, s32 dx, s32 dy, s32 fieldpred, s32 avg);
extern void mpeg_dual_prime_vector(MpegDecoder *d, s32 DMV[][2], s32 *dmvector, s32 mvx, s32 mvy);
extern void mpeg_error_format(MpegDecoder *d, char *fmt, s32 code);
extern char str_a_invalid_motion_type_0[];
extern char str_b_invalid_motion_type_1[];
extern char str_c_invalid_motion_type_2[];

/* from rac2-decomp's func_001296A0 */
void mpeg_get_all_refs(MpegDecoder *d, s32 bx, s32 by, s32 mb_type, s32 motion_type, s32 pmv[2][2][2], s32 mvfs[2][2], s32 *dmvector) {
    s32 dmv[2][2];
    MpegPicture *refs[2][2];
    s32 one = 1;
    s32 avg;
    s32 currentfield;
    s32 same = one;
    avg = 0;
    d->mc[d->cur].n = 0;
    if ((mb_type & 8) || d->picture_coding_type == 2) {
        if (d->picture_structure == 3) {
            if (motion_type == 2 || !(mb_type & 8)) {
                mpeg_setup_prediction(d, d->ref_images[0], 0, 0, 0, 16, bx, by, pmv[0][0][0],
                              pmv[0][0][1], 0, 0);
            } else if (motion_type == same) {
                mpeg_setup_prediction(d, d->ref_images[0], mvfs[0][0], 0, 0, 8, bx, by,
                              pmv[0][0][0], pmv[0][0][1] >> 1, same, 0);
                mpeg_setup_prediction(d, d->ref_images[0], mvfs[1][0], 1, 0, 8, bx, by,
                              pmv[1][0][0], pmv[1][0][1] >> 1, same, 0);
            } else if (motion_type == 3) {
                mpeg_dual_prime_vector(d, dmv, dmvector, pmv[0][0][0], pmv[0][0][1] >> 1);
                mpeg_setup_prediction(d, d->ref_images[0], 0, 0, 0, 8, bx, by, pmv[0][0][0],
                              pmv[0][0][1] >> 1, same, 0);
                mpeg_setup_prediction(d, d->ref_images[0], 1, 0, 0, 8, bx, by, dmv[0][0],
                              dmv[0][1], same, one);
                mpeg_setup_prediction(d, d->ref_images[0], 1, 1, 0, 8, bx, by, pmv[0][0][0],
                              pmv[0][0][1] >> 1, same, 0);
                mpeg_setup_prediction(d, d->ref_images[0], 0, 1, 0, 8, bx, by, dmv[1][0],
                              dmv[1][1], same, one);
            } else {
                mpeg_error_format(d, str_a_invalid_motion_type_0, motion_type);
            }
        } else {
            currentfield = d->picture_structure == 2;
            refs[0][0] = d->ref_images[4];
            refs[0][1] = d->ref_images[8];
            refs[1][0] = d->ref_images[5];
            refs[1][1] = d->ref_images[9];
            one = 2;
            same = 0;
            if (d->picture_coding_type == one && d->second_field) {
                same = currentfield != mvfs[0][0];
            }
            if (motion_type == 1 || !(mb_type & 8)) {
                mpeg_setup_prediction(d, refs[same][mvfs[0][0]], 0, 0, 0, 16, bx, by,
                              pmv[0][0][0], pmv[0][0][1], 0, 0);
            } else if (motion_type == 2) {
                mpeg_setup_prediction(d, refs[same][mvfs[0][0]], 0, 0, 0, 8, bx, by,
                              pmv[0][0][0], pmv[0][0][1], 0, 0);
                same = d->picture_coding_type == motion_type && d->second_field &&
                       currentfield != mvfs[1][0];
                mpeg_setup_prediction(d, refs[same][mvfs[1][0]], 0, 0, 8, 8, bx, by,
                              pmv[1][0][0], pmv[1][0][1], 0, 0);
            } else if (motion_type == 3) {
                same = d->second_field ? motion_type - 2 : 0;
                mpeg_dual_prime_vector(d, dmv, dmvector, pmv[0][0][0], pmv[0][0][1]);
                mpeg_setup_prediction(d, refs[0][currentfield], 0, 0, 0, 16, bx, by,
                              pmv[0][0][0], pmv[0][0][1], 0, 0);
                mpeg_setup_prediction(d, refs[same][!currentfield], 0, 0, 0, 16, bx, by,
                              dmv[0][0], dmv[0][1], 0, 1);
            } else {
                mpeg_error_format(d, str_b_invalid_motion_type_1, motion_type);
            }
        }
        avg = 1;
    }
    if (mb_type & 4) {
        if (d->picture_structure == 3) {
            same = 1;
            if (motion_type == 2) {
                mpeg_setup_prediction(d, d->ref_images[1], 0, 0, 0, 16, bx, by, pmv[0][1][0],
                              pmv[0][1][1], 0, avg);
            } else {
                mpeg_setup_prediction(d, d->ref_images[1], mvfs[0][1], 0, 0, 8, bx, by,
                              pmv[0][1][0], pmv[0][1][1] >> 1, same, avg);
                mpeg_setup_prediction(d, d->ref_images[1], mvfs[1][1], 1, 0, 8, bx, by,
                              pmv[1][1][0], pmv[1][1][1] >> 1, same, avg);
            }
        } else if (motion_type == 1) {
            mpeg_setup_prediction(d, mvfs[0][1] ? d->ref_images[9] : d->ref_images[5], 0, 0, 0,
                          16, bx, by, pmv[0][1][0], pmv[0][1][1], 0, avg);
        } else if (motion_type == 2) {
            mpeg_setup_prediction(d, mvfs[0][1] ? d->ref_images[9] : d->ref_images[5], 0, 0, 0,
                          8, bx, by, pmv[0][1][0], pmv[0][1][1], 0, avg);
            mpeg_setup_prediction(d, mvfs[1][1] ? d->ref_images[9] : d->ref_images[5], 0, 0, 8,
                          8, bx, by, pmv[1][1][0], pmv[1][1][1], 0, avg);
        } else {
            mpeg_error_format(d, str_c_invalid_motion_type_2, motion_type);
        }
    }
}
