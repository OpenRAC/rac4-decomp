/* cflags: -G16 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[2];
    u64 command;
    u8 pad40[0xC0];
} Object;
typedef struct {
    vu0_q pos;
    f32 x, y, z, w;
    Object *objects[8];
    u8 active[8];
} Scene;
typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
typedef union { u32 word[4]; vu0_q vector; } Vector;
typedef struct { u8 pad[0xB0]; f32 zoom; } Display;

extern Scene D_L00_004C4B80;
extern Object *D_00222454;
extern s32 D_002224AC, D_002224A8;
extern Camera D_L00_0022C9C0;
extern Display D_L00_0023C640;
extern vu0_q D_L00_00245400[];
Vector D_L00_0021E460 = {{0x3F333333, 0x3F333333, 0x3F333333, 0xBEB33333}};
Vector D_L00_0021E470 = {{0, 0, 0, 0}};
Vector D_L00_0021E480 = {{0xBF13B646, 0xBF13B646, 0xBF13B646, 0}};
Vector D_L00_0021E490 = {{0, 0, 0, 0}};
u32 D_L00_0021E4CC = 0x404040;
s32 D_L00_0021E4D0 = 0;

extern void func_0046D198(void);
extern void func_0046D110(void);
extern void func_0046D138(void);
extern void func_0046D168(void);
extern void func_0046D2A0(s32, s32, s32);
extern void func_0046D340(void);
extern void func_00470090(Object *, u32, u64, u64, u64);
extern void func_004537D0(void *, const void *, s32);
extern void func_L00_005AD5F0(s32, s32, s32, f32);
extern void func_0013C478(Matrix *);
extern void func_0013C5C0(Matrix *, Matrix *, f32);
extern void func_0013C668(Matrix *, Matrix *, f32);
extern void func_0013C518(Matrix *, Matrix *, f32);
extern void func_00446E90(void);
extern void func_L00_005AD688(void);
extern void func_00447BA8(void);
extern void func_004E7990(s32, u64, s32);
extern void func_L00_00679408(void);

/* Draw the preview with temporary camera and object state, then restore both. */
void func_L00_005AE498(void)
{
    Object batch[4];
    u64 saved[8];
    Matrix old, m;
    vu0_q pos;
    f32 zoom;
    Scene *scene;
    Object *obj, *next;
    s32 i, count;

    {
        s32 j;
        for (j = 3; j != -1; j--) {}
    }
    scene = &D_L00_004C4B80;
    count = 0;
    func_0046D198();
    func_0046D110();
    func_0046D138();
    for (i = 0; i < 8; i++) {
        obj = scene->objects[i];
        if (obj) {
            if (scene->active[i]) obj->flags |= 1;
            count++;
        }
    }
    func_0046D2A0((s32)D_00222454, -1, 1);
    for (i = 0; i < 8; i++) {
        obj = scene->objects[i];
        if (obj) {
            if (scene->active[i]) obj->flags &= 0xFFFE;
            saved[i] = obj->command;
            func_00470090(obj, D_L00_0021E4CC, 14, 0, 0);
        }
    }
    func_004537D0(&old, &D_L00_0022C9C0.matrix, 64);
    zoom = D_L00_0023C640.zoom;
    pos = D_L00_0022C9C0.pos;
    func_L00_005AD5F0(8, 8, D_L00_0021E4D0, 1.0f);
    func_0013C478(&m);
    func_0013C5C0(&m, &m, scene->x);
    func_0013C668(&m, &m, scene->y);
    func_0013C518(&m, &m, scene->z);
    func_004537D0(&D_L00_0022C9C0.matrix, &m, 64);
    D_L00_0022C9C0.pos = scene->pos;
    func_00446E90();
    D_L00_00245400[0] = D_L00_0021E460.vector;
    D_L00_00245400[2] = D_L00_0021E470.vector;
    D_L00_00245400[1] = D_L00_0021E480.vector;
    D_L00_00245400[3] = D_L00_0021E490.vector;
    if (count == 1) {
        s32 a = D_002224AC;
        s32 b = D_002224A8;
        obj = scene->objects[0];
        func_0046D2A0((s32)obj, 1, 0);
        D_002224AC = a;
        D_002224A8 = b;
    } else {
        s32 a, b;
        next = batch;
        for (i = 0; i < 8; i++) {
            obj = scene->objects[i];
            if (obj) {
                func_004537D0(next, obj, sizeof(Object));
                next++;
            }
        }
        a = D_002224AC;
        b = D_002224A8;
        func_0046D2A0((s32)batch, count, 0);
        D_002224AC = a;
        D_002224A8 = b;
    }
    func_L00_005AD688();
    D_L00_0023C640.zoom = zoom;
    func_00447BA8();
    func_004537D0(&D_L00_0022C9C0.matrix, &old, 64);
    D_L00_0022C9C0.pos = pos;
    func_00446E90();
    func_004E7990(0x42, 0x8000000044ULL, 0);
    func_004E7990(8, 5, 0);
    func_L00_00679408();
    for (i = 0; i < 8; i++) {
        obj = scene->objects[i];
        if (obj) obj->command = saved[i];
    }
    func_0046D168();
    func_0046D340();
}
