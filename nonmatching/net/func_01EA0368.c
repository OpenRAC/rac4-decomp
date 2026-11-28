/* Not matching yet: SIZE ours 288 / retail 296 (tools/try_func.py func_01EA0368 --diff). Not part of the build. */
typedef struct Type1 Type1;
typedef struct Obj Obj;
typedef struct Msg Msg;

struct Type1 {
    char pad[0x18];
    s32 (*f18)(void *, s32, Type1 *);
};

struct Obj {
    char pad0[0x400];
    u8 *f400;
    s32 f404;
    char pad1[0x58];
    s32 f460;
    s32 f464;
};

struct Msg {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 f4;
    s32 f8;
    s32 fC;
    Obj *f10;
    u8 f14;
    char pad15[3];
    s32 f18;
    void *f1C;
    char pad20[0x24];
    s32 f44;
    s32 f48;
    void *f4C;
};

extern Type1 *D_00167F38[];
extern void func_0011A518(void *, s32, s32);
extern s32 func_01EA0048(Obj *, void *, s32, s32);
extern s32 func_01EA1270(Msg *, void *, s32);
extern s32 func_01EA4EE0(s32);

void func_01EA0368(Obj *arg0, s32 arg1) {
    Msg msg;
    char res[0x30];
    u8 *p;
    s32 r = 0;

    if (arg0->f404 != 0x100 && (p = arg0->f400) != 0) {
        msg.f1 = func_01EA4EE0(arg0->f404);
        msg.fC = arg0->f464;
        msg.f0 = p[0xC];
        msg.f2 = p[0x10];
        msg.f3 = p[0x14];
        msg.f8 = *(s32 *)(p + 0x1C);
        if (D_00167F38[0] != 0) {
            r = D_00167F38[0]->f18(&msg.f4, arg0->f464, D_00167F38[0]);
        } else {
            msg.f4 = 0;
        }
        if (r == 0) {
            func_0011A518(&msg.f10, 0, 0x40);
            msg.f10 = arg0;
            msg.f14 = 0x50;
            msg.f18 = 0x16;
            msg.f1C = (void *)arg1;
            msg.f44 = arg0->f460;
            msg.f48 = 0x10;
            msg.f4C = &msg;
            if (arg1 == -1) {
                func_01EA0048(arg0, &msg.f1C, 0x10, arg0->f460);
            }
            func_01EA1270(&msg.f10, res, 0);
        }
    }
}
