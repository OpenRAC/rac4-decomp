/* cflags: @ee296 @eeas -Os -mno-split-addresses -G0 */
#include "common.h"

typedef struct Srch Srch;
typedef struct {
    u8 pad0[0x7C];
    f32 (*metric)(Srch *, s32, s32);
} SrchVt;
struct Srch {
    u8 pad0[0xB0];
    SrchVt *vt;
    u8 padB4[0xB8 - 0xB4];
    u8 rng[0x2C0 - 0xB8];
    s32 total;
    u8 pad2C4[0x2DC - 0x2C4];
    s32 lo;
    s32 hi;
    u8 pad2E4[0x4E4 - 0x2E4];
    f32 limit;
};

extern s32 D_0016E5B8;
extern char D_0019D630[];
extern char D_0019D680[];
extern char D_0019D6D0[];

extern s32 func_01EFCDF0(void *, s32);
extern void func_01EFC7B4(f32, char *, s32, s32, void *);

void func_01EFC814(Srch *s) {
    f32 m;
    void *r;

    if (s->total != s->lo || s->total <= 0) {
        return;
    }
    if (D_0016E5B8 != 0) {
    lo_loop:
        r = s->rng;
        s->lo = func_01EFCDF0(r, s->lo);
        m = s->vt->metric(s, s->lo, s->total);
        func_01EFC7B4(m, D_0019D630, s->lo, s->total, r);
        if (m < s->limit && s->lo > 0) {
            goto lo_loop;
        }
    hi_loop:
        s->hi = func_01EFCDF0(r, s->hi);
        m = s->vt->metric(s, s->lo, s->hi);
        func_01EFC7B4(m, D_0019D680, s->lo, s->hi, r);
        if (s->limit < m) {
            goto hi_loop;
        }
    } else {
        r = s->rng;
        s->lo = func_01EFCDF0(r, s->total);
    hi2_loop:
        s->hi = func_01EFCDF0(r, s->hi);
        m = s->vt->metric(s, s->lo, s->hi);
        func_01EFC7B4(m, D_0019D6D0, s->lo, s->hi, r);
        if (s->limit < m) {
            goto hi2_loop;
        }
    }
}
