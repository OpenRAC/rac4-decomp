/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef s32 (*Handler)();

typedef struct {
    u8 pad00[0xAC];
    Handler fAC, fB0, fB4, fB8, fBC, fC0, fC4, fC8, fCC, fD0, fD4;
    u8 padD8[0x10];
    Handler fE8, fEC;
} Primary;

typedef struct {
    u8 pad00[0x48];
    Handler f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C;
} Secondary;

extern Primary *D_00167F38;
extern Secondary *D_00167F30;
extern s32 func_01EA6280(u32, u32, Handler);
extern s32 func_01EA5948(char *, s32, s32, void *);
extern s32 func_01EA5AB8();
extern s32 func_01EA5840();
extern s32 func_01EA5980();
extern s32 func_01EA5AB0(void);
extern s32 func_01EA5C68();
extern s32 func_01E9F218();
extern s32 func_01E9F498();
extern s32 func_01EA92A0(s32, s32, s32, u8 *);
extern s32 func_01EA93B8(s32, s32, s32, u8 *);

/* Populate the callback table with built-in and optional handlers. */
void func_01EA5EC8__pal(void)
{
    func_01EA6280(0, 0, func_01EA5948);
    func_01EA6280(1, 0, func_01EA5AB8);
    func_01EA6280(16, 0, func_01EA5840);
    func_01EA6280(19, 0, func_01EA5980);
    func_01EA6280(20, 0, func_01EA5AB0);
    func_01EA6280(22, 0, func_01EA5C68);
    func_01EA6280(25, 0, func_01E9F218);
    func_01EA6280(26, 0, func_01E9F498);
    func_01EA6280(33, 0, func_01EA92A0);
    func_01EA6280(34, 0, func_01EA93B8);
    if (D_00167F38) {
        func_01EA6280(15, 0, D_00167F38->fEC);
        func_01EA6280(18, 0, D_00167F38->fE8);
        func_01EA6280(3, 0, D_00167F38->fAC);
        func_01EA6280(4, 0, D_00167F38->fB0);
        func_01EA6280(5, 0, D_00167F38->fB4);
        func_01EA6280(9, 0, D_00167F38->fB8);
        func_01EA6280(10, 0, D_00167F38->fBC);
        func_01EA6280(11, 0, D_00167F38->fC0);
        func_01EA6280(12, 0, D_00167F38->fC4);
        func_01EA6280(13, 0, D_00167F38->fC8);
        func_01EA6280(14, 0, D_00167F38->fCC);
        func_01EA6280(21, 0, D_00167F38->fD0);
        func_01EA6280(23, 0, D_00167F38->fD4);
    }
    if (D_00167F30) {
        func_01EA6280(24, 0, D_00167F30->f48);
        func_01EA6280(27, 0, D_00167F30->f4C);
        func_01EA6280(28, 0, D_00167F30->f50);
        func_01EA6280(29, 0, D_00167F30->f54);
        func_01EA6280(30, 0, D_00167F30->f58);
        func_01EA6280(31, 0, D_00167F30->f5C);
        func_01EA6280(32, 0, D_00167F30->f60);
        func_01EA6280(35, 0, D_00167F30->f68);
        func_01EA6280(36, 0, D_00167F30->f6C);
    }
}
