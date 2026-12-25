#include "common.h"
#include "names/pal/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row r[4];
} Mat4;

typedef struct {
    Row r[3];
} Mat3;

typedef struct {
    u128 q0;
    u128 q10;
    Mat3 m;
} CamOut;

typedef struct {
    union {
        u128 q;
        struct {
            u8 pad0[0xC];
            u8 flag;
            u8 padD[3];
        } s;
    } u;
    Row rot;
} Entry;

typedef struct {
    u8 pad0[0x78];
    s32 index;
    u8 pad7C[0x18];
    Entry *entries;
} State;

extern State level_load_state;
extern CamOut camera_position;
extern f32 D_002373F0[];
extern void func_004481E8(void);
extern void func_0013C478(Mat4 *m);
extern void func_0013C5C0(Mat4 *dst, Mat4 *src, f32 angle);
extern void func_0013C668(Mat4 *dst, Mat4 *src, f32 angle);
extern void func_0013C518(Mat4 *dst, Mat4 *src, f32 angle);

/* Load the current entry's position and rotation into the camera output. */
s32 func_004F5808(void)
{
    Entry *e = &level_load_state.entries[level_load_state.index];
    Row *r = &e->rot;
    s32 on = e->u.s.flag != 0;
    Mat4 m;

    D_002373F0[0] = r->w;
    func_004481E8();
    camera_position.q0 = e->u.q;
    func_0013C478(&m);
    func_0013C5C0(&m, &m, r->x);
    func_0013C668(&m, &m, r->y);
    func_0013C518(&m, &m, r->z);
    camera_position.m.r[0].x = -m.r[2].x;
    camera_position.m.r[1].x = -m.r[0].x;
    camera_position.m.r[2].x = m.r[1].x;
    camera_position.m.r[0].y = -m.r[2].y;
    camera_position.m.r[1].y = -m.r[0].y;
    camera_position.m.r[2].y = m.r[1].y;
    camera_position.m.r[0].z = -m.r[2].z;
    camera_position.m.r[1].z = -m.r[0].z;
    camera_position.m.r[2].z = m.r[1].z;
    return on;
}
