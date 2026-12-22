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
    vu0_q *verts;
    f32 su, sv;
    s32 num;
    u8 f30, f31, f32_;
    u8 pad33[0x3C - 0x33];
    Object *objects[4];
} Scene;
typedef struct { u8 pad[0x98]; Scene *scene; } Holder;
typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
typedef union { u32 word[4]; vu0_q vector; } Vector;
typedef struct { u8 pad[0xB0]; f32 zoom; } Display;
typedef struct { f32 u, v; } St;
typedef struct { vu0_q *pos; u32 *color; St *st; } Quad;

extern Holder D_L00_0023BE00;
extern Object *D_00222454;
extern s32 D_002224AC, D_002224A8;
extern Camera D_L00_0022C9C0;
extern Display D_L00_0023C640;
extern vu0_q D_L00_00245400[];
extern Quad D_L00_00222250;
extern u8 D_L00_0023E940[];
Vector D_L00_0021E460 = {{0x3F333333, 0x3F333333, 0x3F333333, 0xBEB33333}};
Vector D_L00_0021E470 = {{0, 0, 0, 0}};
Vector D_L00_0021E480 = {{0xBF13B646, 0xBF13B646, 0xBF13B646, 0}};
Vector D_L00_0021E490 = {{0, 0, 0, 0}};
f32 D_L00_0021E440[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 D_L00_0021E450[4] = {0.5f, -0.5f, 0.5f, -0.5f};
u64 D_L00_0021DA58 = 0x25256925ULL;

extern void func_L00_00599918(void);
extern void func_L00_00599920(void);
extern void func_0046D198(void);
extern void func_0046D110(void);
extern void func_0046D138(void);
extern void func_00470090(Object *, u32, u64, u64, u64);
extern void func_0046D2A0(s32, s32, s32);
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
extern void func_0046D168(void);
extern void func_0046D340(void);
extern void func_0044CFE8(void *);
extern void func_0044D150(void *);
extern void func_0044D668(Quad *, u64);
extern void func_0044D2B8(Quad *, s32, s32, s32);
extern u32 func_L00_005AD6A8(Scene *);
extern void func_0044DAB0(Quad *, s32);
extern void func_L00_005AD9B8(Scene *, vu0_q *, u64);
extern void func_00448C68(s32);
extern void func_L00_005AD7E8(Scene *);
extern void func_00448D98(void);
extern void func_0046D3A0(void);

void func_L00_005ADE50(void)
{
    Object batch[4];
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
    func_L00_00599918();
    scene = D_L00_0023BE00.scene;
    if (scene) {
        count = 0;
        func_0046D198();
        func_0046D110();
        func_0046D138();
        for (i = 0; i < 4; i++) {
            if ((obj = scene->objects[i]) != 0) {
            func_00470090(obj, 0x404040, 14, 0, 0);
            count++;
            obj->flags |= 1;
            } else {
                break;
            }
        }
        func_0046D2A0((s32)D_00222454, -1, 1);
        for (i = 0; i < 4; i++) {
            if ((obj = scene->objects[i]) != 0) {
            obj->flags &= 0xFFFE;
            } else {
                break;
            }
        }
        func_004537D0(&old, &D_L00_0022C9C0.matrix, 64);
        zoom = D_L00_0023C640.zoom;
        pos = D_L00_0022C9C0.pos;
        func_L00_005AD5F0(8, 8, 0, 1.0f);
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
            func_0046D2A0((s32)scene->objects[0], 1, 0);
            D_002224AC = a;
            D_002224A8 = b;
        } else {
            s32 a, b;
            next = batch;
            for (i = 0; i < 4; i++) {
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
        func_0046D168();
        func_0046D340();
        if (D_L00_0023BE00.scene->num != 0) {
            s32 base = 0;
            s32 n;
            s32 j;

            func_0044CFE8(D_L00_0023E940);
            for (n = 0; n < D_L00_0023BE00.scene->num; n++) {
                func_0044D668(&D_L00_00222250, D_L00_0021DA58);
                if (scene->f31) {
                    u32 c;

                    func_0044D2B8(&D_L00_00222250, 1, 2, 1);
                    c = func_L00_005AD6A8(scene);
                    D_L00_00222250.color[0] = c;
                    D_L00_00222250.color[1] = c;
                    D_L00_00222250.color[2] = c;
                    D_L00_00222250.color[3] = c;
                } else {
                    func_0044D2B8(&D_L00_00222250, 2, 2, 1);
                    D_L00_00222250.color[0] = 0x80808080;
                    D_L00_00222250.color[1] = 0x80808080;
                    D_L00_00222250.color[2] = 0x80808080;
                    D_L00_00222250.color[3] = 0x80808080;
                }
                for (j = 0; j < 4; j++) {
                    D_L00_00222250.st[j].u = scene->su * D_L00_0021E440[j] + 0.5f;
                    D_L00_00222250.st[j].v = scene->sv * D_L00_0021E450[j] + 0.5f;
                    D_L00_00222250.pos[j] = scene->verts[base + j];
                }
                func_0044DAB0(&D_L00_00222250, 1);
                if (scene->f32_) {
                    func_L00_005AD9B8(scene, &scene->verts[base], D_L00_0021DA58);
                }
                base += 4;
            }
            if (scene->f30) {
                func_00448C68(1);
                base = 0;
                for (n = 0; n < D_L00_0023BE00.scene->num; n++) {
                    for (j = 0; j < 4; j++) {
                        D_L00_00222250.pos[j] = scene->verts[base + j];
                    }
                    func_L00_005AD7E8(scene);
                    base += 4;
                }
                func_00448D98();
            }
            func_0044D150(D_L00_0023E940);
        }
    } else {
        func_0046D3A0();
    }
    func_L00_00599920();
}
