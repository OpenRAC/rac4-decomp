/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/level_00.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x48];
    f32 f48;
} Type2;

typedef struct {
    u8 pad0[0x10];
} Type3;

extern s32 D_002209C0;
extern s32 mp_preview_model_classes[2];
extern s32 D_00223250[2];
extern s32 D_00223268[2];
extern s32 D_0023FFB8[];
extern Type3 D_003B1820[];
extern Type1 *D_004D6F10[];
extern s32 D_004D75E8[];

extern s32 func_L00_005DB000(s32, void *);
extern void func_L00_005D1AB8(s32, s32, s32, s32, s32);
extern Type2 *func_L00_005DF008(s32, s32, void *);
extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern void func_L00_005E4118(void *);
extern void func_L00_005E64B0(s32 to, s32 from, s32 copy_extra);
extern void func_L00_005E7538(void *, s32, f32);
extern s32 func_L00_005EE760(s32 arg0);
extern void func_L00_005EE7A8(void *, s32);
extern void func_L00_005F4648(void *arg0, s32 arg1);

// Loads the four player slots' models into the buffer and sets up their objects
void func_L00_00717EC8(void) {
    s32 i;
    s32 n;
    s32 h;
    s32 buf;
    s32 end;
    s32 size;
    Type1 *t;
    Type2 *obj;

    buf = D_0023FFB8[0];
    for (i = 0; i < 4; i++) {
        n = mp_preview_model_classes[i];
        if (n != -1) {
            h = D_004D75E8[n];
            if (n != 0) {
                t = D_004D6F10[n];
                end = (buf + func_L00_005DB000(D_002209C0 + t->f4, (void *)buf) + 0x3F) & 0xFFFFFFC0;
                size = func_L00_005DB000(D_002209C0 + t->fC, (void *)end);
                func_L00_005D1AB8(h, buf, end, 0, 1);
                func_L00_005E64B0(h, 0x2752, 1);
                buf = (end + size + 0x3F) & 0xFFFFFFC0;
            }
            obj = func_L00_005DF008(i, h, &D_003B1820[i]);
            func_L00_005F4648(obj, D_00223250[i]);
            func_L00_005E7538(obj, 1, (f32)D_00223268[i]);
            obj->f48 = 0.9f;
            func_L00_005E0158(obj);
            func_L00_005E0808(obj);
            func_L00_005EE7A8(obj, func_L00_005EE760((s32)obj) * 3 / 2);
            func_L00_005E4118(obj);
        }
    }
}
