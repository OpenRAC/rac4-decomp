/* Not matching yet: BYTES 44/240 (tools/try_func.py func_01EE7A88 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
extern s32 func_01EE7A2C(void *);
extern void func_01EE98EC(void *arg0, s32 arg1, s32 arg2);
extern s32 func_01EF2CC4(void);
extern s32 D_1BD2B0[];

typedef struct {
    char pad[0x18];
    s32 (*f18)(void *, s32);
    s32 (*f1C)(void *, s32, s32 *, s32, void *);
} Vt;

typedef struct {
    Vt *vt;
} Obj;

void func_01EE7A88(void *arg0, s32 arg1) {
    s32 sp0;
    s32 count = 0;
    Obj **p = (Obj **)func_01EF2CC4();
    Obj *o;

    while (*p != 0) {
        o = *p;
        p++;
        if (o->vt->f18(o, arg1) != 0) {
            sp0 = 0;
            o->vt->f1C(o, arg1, &sp0, *(s32 *)((u8 *)arg0 + 0x635C) + 8, D_1BD2B0);
            if (sp0 != 0) {
                func_01EE98EC(arg0, func_01EE7A2C(arg0), sp0);
            }
            break;
        }
        if (++count >= 0x80) {
            break;
        }
    }
}
