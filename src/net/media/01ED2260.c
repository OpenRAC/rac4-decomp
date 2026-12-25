/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0xC]; void (*fC)(s32); char _p10[4]; void (*f14)(s32); } Vt_18;
typedef struct { s32 f0; s32 f4; s32 f8; } Ent_C;
typedef struct { s32 f0; char _p4[0x10]; s32 f14; char _p18[0x70]; s32 f88; s32 f8C; Ent_C *f90; s32 f94; s32 f98; s32 f9C; s32 fA0; s32 fA4; s32 fA8; s32 fAC; s32 **fB0; } Rec_B4;
typedef struct { char _p0[0x488]; Rec_B4 *f488; } Obj_48c;
extern Vt_18 *net_video_codec_api;
extern s32 dme_heap_free(void *);
extern void func_01ED3278(void *arg0);
extern void func_01ED3AE0(s32 arg0);
extern void func_01ED3F20(s32 arg0);

/* Releases the callbacks, tables and links of the record at arg0 + 0x488 and returns 0; returns 0x17 when the record is missing. */
s32 func_01ED2260(Obj_48c *arg0) {
    Rec_B4 *s1;
    u32 i;

    if (arg0 == 0) {
        return 0x17;
    }
    s1 = arg0->f488;
    if (s1 == 0) {
        return 0x17;
    }
    if (s1->fAC != 0) {
        net_video_codec_api->f14(s1->fAC);
    }
    if (s1->fA0 != 0) {
        net_video_codec_api->fC(s1->fA0);
    }
    if (s1->fA4 != 0) {
        net_video_codec_api->fC(s1->fA4);
    }
    if (s1->fA8 != 0) {
        net_video_codec_api->fC(s1->fA8);
    }
    if (s1->fB0 != 0) {
        for (i = 0; i < s1->f0; i++) {
            if (s1->fB0[i] != 0) {
                func_01ED3F20((s32)s1->fB0[i]);
            }
        }
        dme_heap_free(&s1->fB0);
    }
    if (s1->f90 != 0) {
        for (i = 0; i < s1->f14; i++) {
            if (s1->f90[i].f4 != 0) {
                func_01ED3AE0(s1->f90[i].f4);
            }
            if (s1->f90[i].f0 != 0) {
                func_01ED3278((void *)s1->f90[i].f0);
            }
        }
        dme_heap_free(&s1->f90);
    }
    if (s1->f9C != 0) {
        func_01ED3278((void *)s1->f9C);
    }
    if (s1->f88 != 0) {
        dme_heap_free(&s1->f88);
    }
    if (s1->f94 != 0) {
        dme_heap_free(&s1->f94);
    }
    if (s1->f8C != 0) {
        dme_heap_free(&s1->f8C);
    }
    dme_heap_free(&arg0->f488);
    return 0;
}
