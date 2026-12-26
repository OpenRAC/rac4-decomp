#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef void *(*Hook)();

extern s32 text_id_remap_pal(s32);
extern Hook *class_vtable_get_pal(s32, s32, s32);
extern u8 *moby_pvar_header_word0c(u8 *);
extern u8 *moby_get_motion_vars_pal(u8 *);
extern u8 *moby_get_reaction_vars(u8 *);
extern void moby_motion_reset_pal(u8 *);
extern void spawn_link_assign(u8 *, u8 *, u8 *, u8 *);

/* Sets up a newly spawned or adopted member: copies the spawn slot's and wave's settings into
   its spawn record and private data, runs its class's setup callbacks and links it to the
   encounter. */
void encounter_member_setup(u8 *m, s32 activate, u8 *src, u8 *par, u8 *cfg) {
    Hook *h;
    u8 *obj;
    u8 *q;
    u8 *r;
    s32 i;
    u8 *s;

    if (m == NULL) {
        return;
    }
    h = class_vtable_get_pal(text_id_remap_pal(*(s16 *)(m + 0xBC)), 0xE, 0x1C);
    obj = h[0](m);
    if (obj != NULL) {
        if (par != NULL) {
            *(u16 *)(obj + 0x4E) = *(u16 *)(par + 0x1B8);
        }
        if (obj[0x20] == 0) {
            if (src != NULL) {
                u8 *d;

                i = 0;
                d = obj + 0x44;
                s = src + 0x1D;
                for (; i < 6; i++) {
                    d[i] = s[i];
                }
                *(s32 *)(obj + 0x30) = *(s32 *)(src + 0x10);
                *(s32 *)(obj + 0x24) = *(s32 *)(src + 0xC);
                *(s32 *)(obj + 0x34) = *(s32 *)(src + 0x14);
            }
            q = moby_pvar_header_word0c(m);
            if (q != NULL) {
                *(f32 *)(q + 0x38) = par != NULL ? *(f32 *)(par + 0x194) : 10.0f;
            }
            if (par != NULL) {
                *(s32 *)(obj + 0x28) = *(s32 *)(par + 0x18C);
                *(s32 *)(obj + 0x2C) = *(s32 *)(par + 0x190);
            } else {
                *(s32 *)(obj + 0x28) = -1;
                *(s32 *)(obj + 0x2C) = -1;
            }
            r = moby_get_motion_vars_pal(m);
            if (r != NULL) {
                if (par != NULL) {
                    *(s32 *)(r + 0x48) = *(s32 *)(par + 0x1A4);
                } else {
                    *(s32 *)(r + 0x48) = -1;
                }
                moby_motion_reset_pal(m);
            }
        }
    }
    if (obj != NULL) {
        obj[0x4C] = 1;
    }
    if (h != NULL && h[2] != NULL) {
        h[2](m, par, src);
    }
    if (activate != 0 && h != NULL && h[3] != NULL) {
        h[3](m, par, src);
    }
    if (*(f32 *)(cfg + 0x400) > 0.0f) {
        q = moby_get_reaction_vars(m);
        if (q != NULL) {
            *(f32 *)(q + 0x28) = *(f32 *)(cfg + 0x400);
        }
    }
    spawn_link_assign(m, cfg, par, src);
}
