/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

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

extern Primary *net_object_context;
extern Secondary *D_00167F30;
extern s32 dme_bind_handler(u32, u32, Handler);
extern s32 dme_handle_name(char *, s32, s32, void *);
extern s32 func_01EA5AB8();
extern s32 dme_handle_hello();
extern s32 func_01EA5980();
extern s32 dme_skip_control_20(void);
extern s32 dme_handle_client_status();
extern s32 func_01E9F218();
extern s32 func_01E9F498();
extern s32 func_01EA92A0(s32, s32, s32, u8 *);
extern s32 func_01EA93B8(s32, s32, s32, u8 *);

/* Populate the callback table with built-in and optional handlers. */
void func_01EA5EC8__pal(void)
{
    dme_bind_handler(0, 0, dme_handle_name);
    dme_bind_handler(1, 0, func_01EA5AB8);
    dme_bind_handler(16, 0, dme_handle_hello);
    dme_bind_handler(19, 0, func_01EA5980);
    dme_bind_handler(20, 0, dme_skip_control_20);
    dme_bind_handler(22, 0, dme_handle_client_status);
    dme_bind_handler(25, 0, func_01E9F218);
    dme_bind_handler(26, 0, func_01E9F498);
    dme_bind_handler(33, 0, func_01EA92A0);
    dme_bind_handler(34, 0, func_01EA93B8);
    if (net_object_context) {
        dme_bind_handler(15, 0, net_object_context->fEC);
        dme_bind_handler(18, 0, net_object_context->fE8);
        dme_bind_handler(3, 0, net_object_context->fAC);
        dme_bind_handler(4, 0, net_object_context->fB0);
        dme_bind_handler(5, 0, net_object_context->fB4);
        dme_bind_handler(9, 0, net_object_context->fB8);
        dme_bind_handler(10, 0, net_object_context->fBC);
        dme_bind_handler(11, 0, net_object_context->fC0);
        dme_bind_handler(12, 0, net_object_context->fC4);
        dme_bind_handler(13, 0, net_object_context->fC8);
        dme_bind_handler(14, 0, net_object_context->fCC);
        dme_bind_handler(21, 0, net_object_context->fD0);
        dme_bind_handler(23, 0, net_object_context->fD4);
    }
    if (D_00167F30) {
        dme_bind_handler(24, 0, D_00167F30->f48);
        dme_bind_handler(27, 0, D_00167F30->f4C);
        dme_bind_handler(28, 0, D_00167F30->f50);
        dme_bind_handler(29, 0, D_00167F30->f54);
        dme_bind_handler(30, 0, D_00167F30->f58);
        dme_bind_handler(31, 0, D_00167F30->f5C);
        dme_bind_handler(32, 0, D_00167F30->f60);
        dme_bind_handler(35, 0, D_00167F30->f68);
        dme_bind_handler(36, 0, D_00167F30->f6C);
    }
}
