/* Not matching yet: BYTES 77/580 (tools/try_func.py func_00541E88 --diff). Not part of the build. */
/* cflags: -ffast-math */
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern void func_0015B370(void);
extern void func_0015C750(s32 v);
extern void func_0015C760(void);
extern void func_00453718();
extern void *func_00510BE8(s32 arg0);
extern s32 func_00526470(void *object);
extern s32 func_01E9E798(void);

typedef struct { s32 f0; void *f4; } Sub;
typedef struct { u8 p0[0x2F28]; Sub *f2F28; } Ent;
typedef struct { u8 p0[0x2F60]; f32 f2F60; f32 f2F64; } Scr;
typedef struct {
    u8 p0[0x10];
    s32 f10;
    u8 p14[0x250 - 0x14];
    u8 f250;
    u8 p251[0x258 - 0x251];
    s32 f258;
    u8 p25C[0x1606 - 0x25C];
    s16 f1606;
    s16 f1608;
} Type4;

extern u8 D_00171D3D[];
extern Type4 D_00172160;
extern s32 *D_0021DDA4;
extern void *D_0021DFE8;
extern s32 D_0021EE54;
extern u8 D_2121A0[][0xC0];
typedef struct { u8 b[0x1C4]; } Blk;
extern Blk D_2124F0;
extern Scr D_339500;

// Runs the two screen timers and, once either passes its limit, copies the players' data into the buffers.
void func_00541E88(void) {
    s32 i;
    s32 v;
    Scr *t = &D_339500;

    if (*D_0021DDA4 > 0) {
        if (func_00526470(t) == 0) {
            t->f2F64 += 1.0f / 60.0f;
            t->f2F60 += 1.0f / 60.0f;
        } else {
            f32 a = t->f2F64 - (1.0f / 60.0f) * 0.1f;
            f32 b = t->f2F60 - (1.0f / 60.0f) * 0.9f;

            t->f2F64 = MAX(a, 0.0f);
            t->f2F60 = MAX(b, 0.0f);
        }
        if ((f32)D_00172160.f1606 < t->f2F64 || (f32)D_00172160.f1608 < t->f2F60) {
            do {
                t->f2F60 = 0.0f;
            } while (0);
            D_0021EE54 = 1;
            D_00171D3D[0] = 0;
            t->f2F64 = 0.0f;
            for (i = 0; i < *D_0021DDA4; i++) {
                Ent *e = func_00510BE8(i);
                if (e != 0 && e->f2F28 != 0 && e->f2F28->f4 != 0) {
                    func_00453718(D_2121A0[i], e->f2F28->f4, 0xC0);
                }
            }
            do {
                func_00453718(&D_2124F0, D_0021DFE8, 0x1C4);
            } while (0);
            v = D_00172160.f10;
            D_0021DFE8 = &D_2124F0;
            func_0015C750(v);
            func_0015B370();
            func_01E9E798();
            func_0015C760();
            D_00172160.f258 = 1;
            D_00172160.f250 = 1;
            for (i = 0; i < *D_0021DDA4; i++) {
                Ent *e = func_00510BE8(i);
                if (e != 0 && e->f2F28 != 0) {
                    e->f2F28->f4 = D_2121A0[i];
                }
            }
        }
    }
}
