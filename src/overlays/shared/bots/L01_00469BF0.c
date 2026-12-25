#include "common.h"
#include "names/levels.h"
/* The PAL dispatcher at L00_005CC7C8 loads the stored byte with lbu.
 * The station callbacks save and forward the full argument without masking it. */
typedef void (*PalDeferredCallback)(void *object, s32 mode);

typedef struct {
    PalDeferredCallback action;
    void *object;
    u8 mode;
} PalDeferredCallbackEntry;

enum { PAL_DEFERRED_CALLBACK_CAPACITY = 32 };

extern s32 D_00222380;
extern PalDeferredCallbackEntry D_00244F00[PAL_DEFERRED_CALLBACK_CAPACITY];

s32 func_L01_005767F8(PalDeferredCallback action, void *object, s32 mode);
void func_L01_0046AFD8(void *object, s32 mode);
void func_L01_004971C0(void *object, s32 mode);
void func_L01_00469BF0(void *object, s32 mode);
void func_L01_004BAA40(void *object, s32 mode);

#include "vu0.h"

typedef union {
    vu0_q packed;
    f32 lane[4];
} Position;

typedef struct {
    u8 pad00[0x482];
    u8 f482;
} StationVars;

typedef struct {
    u8 pad00[0x10];
    Position position;
    u8 pad20[0xAC - 0x20];
    StationVars *vars;
} StationObject;

typedef struct Vec3Obj Vec3Obj;

extern u8 D_24B080[];
extern u8 D_L01_0024AFA0[];
extern s32 tactical_shape_set_circle(Vec3Obj *record, f32 x, f32 y, f32 size);
extern s32 tactical_map_paint(u8 *record, u8 *test, f32 z, s32 value);

/* Mark the vars and update the shape at this station position. */
void func_L01_00469BF0(void *data, s32 value)
{
    StationObject *object = data;
    StationVars *vars = object->vars;
    vu0_q position;

    vars->f482 = 1;
    position = object->position.packed;
    tactical_shape_set_circle((Vec3Obj *)D_24B080, vec_x(position), vec_y(position), 2.5f);
    do {
        tactical_map_paint(D_24B080, D_L01_0024AFA0, object->position.lane[2], value);
    } while (0);
}
