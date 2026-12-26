#include "common.h"
#include "names/core.h"

typedef struct MpegPicture {
      u8 pad0[0x18];
      long v18;
      long v20;
      s32 state;
      s32 coding_type;
      s32 structure;
      s32 progressive_sequence;
      s32 progressive_frame;
      s32 top_field_first;
      s32 repeat_first_field;
      s32 first_horizontal_offset;
      s32 second_horizontal_offset;
      s32 third_horizontal_offset;
      s32 first_vertical_offset;
      s32 second_vertical_offset;
      s32 third_vertical_offset;
      s32 display_width;
      s32 display_height;
} MpegPicture;
typedef struct MpegDecoder {
      u8 pad0[0xB4];
      s32 cntA;
      s32 cntB;
      u8 pad1[0xFC - 0xBC];
      s32 flagFC;
      u8 pad2[0x14C - 0x100];
      s32 progressive_sequence;
      u8 pad3[0x158 - 0x150];
      s32 display_width;
      s32 display_height;
      s32 mode;
      u8 pad4[0x184 - 0x164];
      s32 type;
      s32 top_field_first;
      u8 pad5[0x194 - 0x18C];
      s32 repeat_first_field;
      s32 progressive_frame;
      s32 first_horizontal_offset;
      s32 second_horizontal_offset;
      s32 third_horizontal_offset;
      s32 first_vertical_offset;
      s32 second_vertical_offset;
      s32 third_vertical_offset;
      s32 flag1B4;
      s32 flag1B8;
      u8 pad6[0x1C8 - 0x1BC];
      MpegPicture *r1C8;
      MpegPicture *r1CC;
      MpegPicture *r1D0;
      MpegPicture *r1D4;
      MpegPicture *r1D8;
      MpegPicture *r1DC;
      MpegPicture *r1E0;
      MpegPicture *r1E4;
      MpegPicture *r1E8;
      MpegPicture *r1EC;
      MpegPicture *r1F0;
      MpegPicture *r1F4;
      u8 pad7[0x838 - 0x1F8];
      long v838;
      long v840;
} MpegDecoder;

/* from rac3-decomp's func_00135560 */
s32 mpeg_update_ref_image(MpegDecoder *p, s32 arg1) {
    MpegPicture *rec;
    s32 ret;
    s32 n;
    MpegPicture *tmp;
    MpegPicture *cur;
    s32 type;
    s32 mode;
    rec = 0;
    ret = 0;
    type = p->type;
    mode = p->mode;
    n = (type == 3) ? 2 : 4;
    if (mode == 3) {
        p->r1D0 = p->r1D4;
        p->r1E0 = p->r1E4;
        p->r1F0 = p->r1F4;
        if (p->cntA + p->cntB >= n) {
            p->flagFC = 0;
            p->flag1B8 = 0;
            p->flag1B4 = 0;
        }
        if ((p->flagFC != 0 || p->flag1B8 != 0) && p->flag1B4 == 0) {
            MpegPicture *ra = p->r1C8;
            MpegPicture *rb = p->r1D8;
            MpegPicture *rc;
            ra->state = 0;
            rc = p->r1E8;
            rb->state = 0;
            rc->state = 0;
            type = p->type;
        }
        p->flagFC = 0;
        p->flag1B8 = 0;
        if (type == 3) {
            if (p->r1C8->state == 1 || p->flag1B4 != 0) {
                if (p->r1CC->state == 1) {
                    ret = 1;
                }
            }
        } else {
            if ((p->r1D8->state == 1 && p->r1E8->state == 1) || p->flag1B4 != 0) {
                if (p->r1DC->state == 1) {
                    if (p->r1EC->state == 1) {
                        ret = 1;
                    }
                }
            }
        }
    } else {
        if (arg1 == 0) {
            tmp = p->r1C8;
            p->r1C8 = p->r1CC;
            p->r1CC = tmp;
            tmp = p->r1D8;
            p->r1D8 = p->r1DC;
            p->r1DC = tmp;
            tmp = p->r1E8;
            p->r1E8 = p->r1EC;
            p->r1EC = tmp;
        }
        p->r1D0 = p->r1CC;
        p->r1E0 = p->r1DC;
        p->r1F0 = p->r1EC;
        if (type == 3) {
            if (mode != 2 || p->r1C8->state == 1) {
                ret = 1;
            }
        } else {
            cur = (type == 1) ? p->r1F0 : p->r1E0;
            if (mode != 2 || (arg1 != 0 && cur->state == 1) ||
                (p->r1D8->state == 1 && p->r1E8->state == 1)) {
                ret = 1;
            }
        }
    }
    switch (type) {
    case 3:
        rec = p->r1D0;
        break;
    case 1:
        rec = p->r1E0;
        break;
    case 2:
        rec = p->r1F0;
        break;
    }
    rec->state = 0;
    {
        long la = p->v838;
        s32 sa = p->mode;
        rec->v18 = la;
        rec->coding_type = sa;
    }
    {
        long lb = p->v840;
        s32 sb = p->type;
        rec->v20 = lb;
        rec->structure = sb;
    }
    rec->progressive_sequence = p->progressive_sequence;
    rec->progressive_frame = p->progressive_frame;
    rec->top_field_first = p->top_field_first;
    rec->repeat_first_field = p->repeat_first_field;
    rec->first_horizontal_offset = p->first_horizontal_offset;
    rec->second_horizontal_offset = p->second_horizontal_offset;
    rec->third_horizontal_offset = p->third_horizontal_offset;
    rec->first_vertical_offset = p->first_vertical_offset;
    rec->second_vertical_offset = p->second_vertical_offset;
    rec->third_vertical_offset = p->third_vertical_offset;
    rec->display_width = p->display_width;
    rec->display_height = p->display_height;
    return ret;
}
