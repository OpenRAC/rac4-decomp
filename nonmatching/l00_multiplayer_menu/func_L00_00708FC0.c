/* Not matching yet: SIZE ours 420 / retail 408 (tools/try_func.py func_L00_00708FC0 --diff). Not part of the build. */
extern void func_0015A050(void);
extern void func_0070A5F8(void);
extern s32 func_00765A40(void *);
extern s32 func_01E9A858(void *, void *, s32);
extern s32 func_L00_00708218(s32);
extern void func_L00_00708980(void);
extern s32 func_L00_00708CF0(void);
extern void func_L00_007092B0(void);
extern void func_L00_0070D440(void);
extern void func_L00_0071A1D0(void *, void *);
extern s32 func_L00_00733B68(s32);
extern s32 func_L00_00733BA8(s32);
extern void func_L00_0076F280(s32);
extern void func_L00_00773B18(s32);
extern s32 func_L00_00774A98(void *);
extern s32 D_002233A4;
extern void *D_00220D14;
extern u8 D_00172434[];

void func_L00_00708FC0(void) {
    s32 *obj;
    u8 *menu;
    u8 *field34;
    u8 *field64;
    u8 buf[0x140];
    s32 timer;
    s32 prev;
    s32 state;

    obj = (s32 *)D_002233A4;
    menu = D_00220D14;
    *(u8 *)((u8 *)menu + 0x114) = 1;
    field34 = *(u8 **)((u8 *)obj + 0x34);
    field64 = *(u8 **)((u8 *)obj + 0x64);
    func_L00_0076F280(*(s32 *)((u8 *)obj + 0x48));
    if (~*(s32 *)field34 != 0) {
        if (*(u8 *)((u8 *)field64 + 0x11E) != 0) {
            func_L00_00708CF0();
        } else {
            func_00765A40(field34);
        }
    }
    if (*(u8 *)((u8 *)field64 + 0x11E) != 0) {
        func_L00_00708980();
    }
    if (D_00172434[0] != 0) {
        func_L00_0071A1D0(menu, buf + 0x40);
        func_L00_00774A98(obj);
    }
    func_01E9A858(buf, buf + 0x40, 0x100);
    if (*(s32 *)(buf + 0x30) != 5 && *(s32 *)(buf + 0x30) != 0) {
        timer = *(s32 *)((u8 *)menu + 0x9C);
        func_L00_00733B68(timer);
        func_01E9A858(buf, buf + 0x40, 0x100);
        prev = func_L00_00708218(0);
        do {
            state = *(s32 *)(buf + 0x30);
            if (state != 5 && state != 0) {
                goto block12;
            }
            if (func_L00_00733BA8(timer) <= 0xEA60) {
                func_L00_00708218(prev);
                break;
            }
        block12:
            func_0015A050();
            func_01E9A858(buf, buf + 0x40, 0x100);
        } while (1);
    }
    func_L00_007092B0();
    func_0070A5F8();
    func_L00_0070D440();
    func_L00_00773B18(D_002233A4);
    *(u8 *)((u8 *)menu + 0x114) = 0;
}
