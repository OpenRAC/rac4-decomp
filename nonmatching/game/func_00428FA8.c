/* Not matching yet: SIZE ours 756 / disc 760 (tools/try_func.py func_00428FA8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q first;
    vu0_q second;
    vu0_q origin;
    vu0_q current;
    vu0_q end;
    f32 phase[3];
    f32 rate[3];
    f32 scale[3];
    f32 phase2[3];
    f32 rate2[3];
    f32 scale2[3];
    s32 delay;
    void *owner;
    s32 timer;
    s32 duration;
    s32 finished;
    s32 pad;
} Arc;

typedef struct {
    u8 pad00[0xF0];
    vu0_q point;
} Hero;

typedef struct {
    u8 pad00[0x1C];
    Hero *hero;
} ObjVars;

typedef struct {
    u8 pad00[0xAC];
    ObjVars *vars;
} Object;

extern Arc D_00224500[];
extern f32 func_00453B10(f32, f32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern s32 func_004534D0(s32 *);

/* v with the x, y and z of xyz. */
static __inline__ vu0_q set_xyz(vu0_q v, vu0_q xyz) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(xyz));
    return v;
}

/* Keeps each arc of the object centred on the hero, spins its two points and fades it out. */
void func_00428FA8(Object *object) {
    ObjVars *vars = object->vars;
    Arc *arcs = D_00224500;
    s32 i;
    vu0_q point;

    for (i = 0; i < 12; i++) {
        Arc *arc = &arcs[i];
        vu0_q span;
        f32 x, y, z;

        if (arc->owner != object) {
            continue;
        }
        point = vars->hero->point;
        span = vu0_sub_xyz(arc->end, arc->origin);
        arc->origin = point;
        arc->end = vu0_add_xyz(arc->origin, span);
        if (arc->timer) {
            arc->phase[0] = func_00453B10(arc->phase[0], arc->rate[0] * 100.0f);
            arc->phase[1] = func_00453B10(arc->phase[1], arc->rate[1] * 100.0f);
            arc->phase[2] = func_00453B10(arc->phase[2], arc->rate[2] * 100.0f);
            arc->phase2[0] = func_00453B10(arc->phase2[0], arc->rate2[0] * 100.0f);
            arc->phase2[1] = func_00453B10(arc->phase2[1], arc->rate2[1] * 100.0f);
            arc->phase2[2] = func_00453B10(arc->phase2[2], arc->rate2[2] * 100.0f);
        } else {
            arc->phase[0] = func_00453B10(arc->phase[0], arc->rate[0] * 50.0f);
            arc->phase[1] = func_00453B10(arc->phase[1], arc->rate[1] * 50.0f);
            arc->phase[2] = func_00453B10(arc->phase[2], arc->rate[2] * 50.0f);
            arc->phase2[0] = func_00453B10(arc->phase2[0], arc->rate2[0] * 50.0f);
            arc->phase2[1] = func_00453B10(arc->phase2[1], arc->rate2[1] * 50.0f);
            arc->phase2[2] = func_00453B10(arc->phase2[2], arc->rate2[2] * 50.0f);
        }
        x = func_00453928(arc->phase[0]) * arc->scale[0];
        y = func_00453940(arc->phase[1]) * arc->scale[1];
        z = -func_00453940(arc->phase[2]) * arc->scale[2];
        arc->first = set_xyz(arc->first, vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), 0)));
        x = func_00453928(arc->phase2[0]) * arc->scale2[0];
        y = func_00453940(arc->phase2[1]) * arc->scale2[1];
        z = -func_00453940(arc->phase2[2]) * arc->scale2[2];
        arc->second = set_xyz(arc->second, vu0_pack(vu0_pair(vu0_bits(x), vu0_bits(y)), vu0_pair(vu0_bits(z), 0)));
        arc->current = vu0_lerp_xyz(arc->origin, arc->end, vu0_scalar(vu0_bits(1.0f - (f32)arc->timer / (f32)arc->duration)));
        if (func_004534D0(&arc->timer)) {
            if (!arc->finished) {
                arc->finished = 1;
            }
            if (func_004534D0(&arc->delay)) {
                arc->owner = 0;
            }
        }
    }
}
