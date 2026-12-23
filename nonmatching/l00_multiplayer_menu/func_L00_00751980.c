/* Not matching yet: BYTES 4/420 (tools/try_func.py func_L00_00751980 --diff). Not part of the build. */
typedef struct {
    u8 pad0[0x8];
    s32 f8;
    s8 fC[0xF];
    s8 f1B[1];
} Type1;

extern s32 func_0011AB04(u8 *);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7);
extern s32 func_L00_00719B80(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern void func_L00_00751828(s32 arg0, s32 arg1);
extern u8 *func_L00_007766E8(u8 *st, s32 id);

extern void *D_00220D14;
extern u8 *D_00221368[];
extern u8 D_002213A0[];
extern s32 D_002233A4;

static __inline__ s32 isLocked(u8 *entry) {
    return *(s32 *)(entry + 0x40) != 0;
}

static __inline__ s64 isFull(u8 *state, s32 id) {
    u8 *entry = func_L00_007766E8(state, id);
    s64 full = 0;
    if (entry != 0) {
        full = isLocked(entry);
    }
    return full;
}

// Menu callback: confirm, ask for a password, then join the entry or report why not.
s32 func_L00_00751980(s32 arg0, Type1 *rec) {
    s8 title[0x100];
    u8 input[0x180];
    s8 message[0x100];
    void *menu;
    u8 *state;
    s32 ret;

    ret = 0;
    menu = D_00220D14;
    state = *(u8 **)((u8 *)D_002233A4 + 0x5C);
    if (arg0 != 0) {
        func_0011D920(title, (s8 *)D_002213A0, rec->fC, rec->f1B);
        if (func_L00_00719A28(menu, func_L00_005C9F50(0xFE0), (s32)title, 0xC0, 0, 0, 0.6f, 0) == 0x40) {
            input[0] = 0;
            if (func_L00_00719B80(menu, (u8 *)func_L00_005C9F50(0xFE1), input, 0, 0x2F, 0, 0, 0, 1) != 2 &&
                func_0011AB04(input) != 0) {
                u8 full = isFull(state, rec->f8);
                if (full) {
                    func_L00_00751828(rec->f8, (s32)input);
                } else {
                    func_0011D920(message, (s8 *)func_L00_005C9F50(0x3414), rec->fC);
                    func_L00_00719A28(menu, (s32)D_00221368, (s32)message, 4, 0, 0, 0.6f, 0);
                }
            }
        }
        ret = 2;
    }
    return ret;
}
