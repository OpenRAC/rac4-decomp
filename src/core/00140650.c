/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern s32 func_0012D420(void);
extern void func_0012D470(void);
extern s32 func_00146638();
typedef struct {
    u8 pad0[0xE8];
    s32 xE8;
    u8 padEC[0x134 - 0xEC];
    u32 width;
    s32 height;
    u8 pad13C[0x144 - 0x13C];
    u32 bit_rate;
    u32 vbv_buffer_size;
    u8 pad14C[0x828 - 0x14C];
    s32 x828;
    u32 x82C;
    u8 pad830[0x850 - 0x830];
    u32 load_intra_matrix;
    u32 load_non_intra_matrix;
    u8 pad858[0x868 - 0x858];
    void *x868;
} Type1;
typedef struct {
    s32 type;
    s32 pad4;
    long pts;
    long dts;
} Type2;
static __inline__ void send_command(Type1 *dec, u32 cmd) {
    *(volatile u32 *)0x10002000 = cmd;
    dec->x82C = cmd & 0xF0000000;
    if (dec->x82C == 0x20000000 || dec->x82C == 0x30000000 || dec->x82C == 0x40000000) {
        dec->x828 = 0;
    } else {
        dec->x828 = 1;
    }
}
static __inline__ void load_default_matrix(Type1 *dec, u8 *matrix, u32 cmd) {
    extern s32 func_00142290();
    extern void func_00141108();
    Type2 event;
    s32 interrupts_were_on;

    event.type = 2;
    func_00142290(dec->x868, &event);
    func_00141108(dec);
    *(volatile u32 *)0x10002000 = 0;
    func_00141108(dec);
    interrupts_were_on = func_0012D420();
    *(volatile u32 *)0x1000B410 = (u32)matrix & 0x0FFFFFFF;
    *(volatile u32 *)0x1000B420 = 4;
    *(volatile u32 *)0x1000B400 = 0x101;
    if (interrupts_were_on) {
        func_0012D470();
    }
    send_command(dec, cmd);
    func_00141108(dec);
    event.type = 3;
    func_00142290(dec->x868, &event);
}

/* Reads a sequence header: picture size, bit rate and the two quantiser matrices, or loads the default ones. */
void func_00140650(Type1 *dec) {
    extern u32 func_0013EDC8();
    extern void func_00141108();
    extern void func_00140F38();
    extern void func_00140338();
    extern char D_00195360[];
    extern u8 D_00167D00[];
    extern u8 D_00167D40[];
    u32 bits;

    dec->xE8 = 0;
    bits = func_0013EDC8(dec, 32);
    dec->width = bits >> 20;
    dec->height = (bits >> 8) & 0xFFF;
    if (dec->height > 2800) {
        func_00146638(dec, D_00195360);
    }
    bits = func_0013EDC8(dec, 30);
    dec->bit_rate = bits >> 12;
    dec->vbv_buffer_size = (bits >> 1) & 0x3FF;
    if ((dec->load_intra_matrix = func_0013EDC8(dec, 1)) != 0) {
        func_00141108(dec);
        send_command(dec, 0x50000000);
        func_00141108(dec);
    } else {
        load_default_matrix(dec, D_00167D00, 0x50000000);
    }
    if ((dec->load_non_intra_matrix = func_0013EDC8(dec, 1)) != 0) {
        func_00141108(dec);
        send_command(dec, 0x58000000);
        func_00141108(dec);
    } else {
        load_default_matrix(dec, D_00167D40, 0x58000000);
    }
    func_00140F38(dec);
    func_00140338(dec->x868);
}
