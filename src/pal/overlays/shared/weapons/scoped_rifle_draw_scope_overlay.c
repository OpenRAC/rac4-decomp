#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Type3 Type3;
typedef struct {
    char pad0[0x4C];
    s32 (*f4C)(Type3 *);
} Type4;
struct Type3 {
    char pad0[0x14];
    Type4 *f14;
};
typedef struct {
    char pad0[0x40];
    Type3 *f40;
} Type2;
typedef struct {
    char pad0[0xAC];
    Type2 *fAC;
} Type1;

extern s32 current_view;
extern void moby_joint_world_position_pal(Type1 *, s32, void *);
extern void dnas_request_write_size_word(Type1 *, void *, s32, f32, f32, f32, f32);

/* When the object's handler reports the expected value, fetches a position and plays effect 0x76 there. */
void scoped_rifle_draw_scope_overlay(Type1 *a0) {
    char buf[16];
    Type3 *p = a0->fAC->f40;

    if (p->f14->f4C(p) == current_view) {
        moby_joint_world_position_pal(a0, 0, buf);
        dnas_request_write_size_word(a0, buf, 0x76, 1.0f, 0.0f, 0.0f, 0.9f);
    }
}
