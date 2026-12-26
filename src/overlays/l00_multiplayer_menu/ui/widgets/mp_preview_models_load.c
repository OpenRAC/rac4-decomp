/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[4];
    s32 fC;
} Type1;

typedef struct {
    u8 pad0[0x48];
    f32 scale;
} Type2;

typedef struct {
    u8 pad0[0x10];
} Type3;

extern s32 mp_menu_data_buffer;
extern s32 mp_preview_model_classes[2];
extern s32 mp_preview_color_indices[2];
extern s32 mp_preview_model_random_frames[2];
extern s32 mp_preview_models_buffer[];
extern Type3 mp_preview_model_positions[];
extern Type1 *mp_skin_pack_table_own[];
extern s32 D_004D75E8[];

extern s32 func_L00_005DB000(s32, void *);
extern void func_L00_005D1AB8(s32, s32, s32, s32, s32);
extern Type2 *func_L00_005DF008(s32, s32, void *);
extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern void func_L00_005E4118(void *);
extern void moby_class_copy_sequences(s32 to, s32 from, s32 copy_extra);
extern void func_L00_005E7538(void *, s32, f32);
extern s32 moby_get_rgb_packed(s32 arg0);
extern void func_L00_005EE7A8(void *, s32);
extern void func_L00_005F4648(void *arg0, s32 arg1);

// Loads the four player slots' models into the buffer and sets up their objects
void mp_preview_models_load(void) {
    s32 i;
    s32 n;
    s32 h;
    s32 buf;
    s32 end;
    s32 size;
    Type1 *t;
    Type2 *obj;

    buf = mp_preview_models_buffer[0];
    for (i = 0; i < 4; i++) {
        n = mp_preview_model_classes[i];
        if (n != -1) {
            h = D_004D75E8[n];
            if (n != 0) {
                t = mp_skin_pack_table_own[n];
                end = (buf + func_L00_005DB000(mp_menu_data_buffer + t->f4, (void *)buf) + 0x3F) & 0xFFFFFFC0;
                size = func_L00_005DB000(mp_menu_data_buffer + t->fC, (void *)end);
                func_L00_005D1AB8(h, buf, end, 0, 1);
                moby_class_copy_sequences(h, 0x2752, 1);
                buf = (end + size + 0x3F) & 0xFFFFFFC0;
            }
            obj = func_L00_005DF008(i, h, &mp_preview_model_positions[i]);
            func_L00_005F4648(obj, mp_preview_color_indices[i]);
            func_L00_005E7538(obj, 1, (f32)mp_preview_model_random_frames[i]);
            obj->scale = 0.9f;
            func_L00_005E0158(obj);
            func_L00_005E0808(obj);
            func_L00_005EE7A8(obj, moby_get_rgb_packed((s32)obj) * 3 / 2);
            func_L00_005E4118(obj);
        }
    }
}
