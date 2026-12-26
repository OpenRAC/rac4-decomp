/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "pal/net_text_layout.h"
#include "network_diagnostic.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

extern char str_text_area_tag_cpp[];
extern s32 utf8_prev_char_offset(s8 *, s32);
extern s32 utf8_next_char_offset(char *, s32);

/* fF4 selects an allocated line. The first line starts at zero. */
void text_area_tag_update_vertical_targets(NetTextContext *p) {
    NetTextLine *other;
    s32 delta, end;
    if (p->fF4 > 0) {
        s32 start = p->f118[p->fF4].f0;
        other = &p->f118[p->fF4 - 1];
        end = other->f2;
        delta = p->fD4 - start;
        if (delta > end - other->f0) {
            p->fDC = end;
            if (p->fDC < 0)
                p->fDC = 0;
        } else {
            p->fDC = other->f0 + delta;
            if (p->fDC < 0)
                p->fDC = 0;
        }
    } else {
        p->fDC = p->fD4;
        if (p->fDC < 0)
            assert_fail(str_text_area_tag_cpp, 0x5AF);
    }
    if (p->fF4 < p->fEC - 1 && p->fFC > 1) {
        s32 start = p->f118[p->fF4].f0;
        other = &p->f118[p->fF4 + 1];
        end = other->f2;
        delta = p->fD4 - start;
        if (delta > end - other->f0) {
            p->fE0 = end;
            if (p->fE0 < 0) {
                p->fE0 = p->fD4;
                if (p->fE0 < 0)
                    assert_fail(str_text_area_tag_cpp, 0x5C1);
            }
        } else {
            p->fE0 = other->f0 + delta;
            if (p->fE0 < 0) {
                p->fE0 = p->fD4;
                if (p->fE0 < 0)
                    assert_fail(str_text_area_tag_cpp, 0x5CB);
            }
        }
    } else {
        p->fE0 = p->fD4;
        if (p->fE0 < 0)
            assert_fail(str_text_area_tag_cpp, 0x5D1);
    }
    if (p->fD4 == p->f118[p->fF4].f0) {
        if (p->fD4 > 0) {
            p->fE4 = p->f118[p->fF4 - 1].f2;
            if (p->fE4 < 0)
                assert_fail(str_text_area_tag_cpp, 0x5DA);
        } else {
            p->fE4 = p->fD4;
            if (p->fE4 < 0)
                assert_fail(str_text_area_tag_cpp, 0x5DF);
        }
    } else {
        p->fE4 = utf8_prev_char_offset((s8 *)p->fB4, p->fD4);
        if (p->fE4 < 0)
            assert_fail(str_text_area_tag_cpp, 0x5E5);
    }
    if (p->fD4 == p->f118[p->fF4].f2) {
        if (p->fF4 + 1 < p->fF0 + p->fFC)
            p->fE8 = p->f118[p->fF4 + 1].f0;
        else
            p->fE8 = p->fD4;
    } else
        p->fE8 = utf8_next_char_offset((char *)p->fB4, p->fD4);
}
