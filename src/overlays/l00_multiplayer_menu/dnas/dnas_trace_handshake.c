/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004B9C88 (src/levels/39_multiplayer_menu/L39_004B9C88.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

/* pointer clear for the clear loops and D == state -> 2 diff; `dnas_trace_busy_wait` called as void (its definition never returns a value) -> MATCH (@ee296 file line). */
extern char *ssl_get_version_name(void *);
extern s32 libc_strcmp(char *, char *);
extern s32 SSL_state(void *);
extern void func_L00_004F71E8(s32);
extern s32 dnas_trace_busy_wait(void);
extern char str_sslv2[];
extern char str_sslv3[];
extern char str_tlsv1[];
extern s32 dnas_ssl_version;
extern s32 D_00498DA0;
extern s32 D_00498DA4;
extern s32 func_00498DA8;
extern s32 dnas_last_ssl_state;
extern s32 D_00498D94[];
extern s32 D_00498D98[];
extern u8 D_004666C0[];
extern u8 dnas_trace_record_82_buffer[];
extern u8 dnas_trace_record_83_buffer[];
extern u8 D_004666F8[];

/* Records the SSL version and handshake state of `ssl` as error-trace codes and clears the
   captured message buffers when the state changes. */
void dnas_trace_handshake(void *ssl) {
    s32 handshake_state;
    u32 i;
    u8 *clear;

    if (libc_strcmp(ssl_get_version_name(ssl), str_sslv2) == 0) {
        dnas_ssl_version = 2;
    } else if (libc_strcmp(ssl_get_version_name(ssl), str_sslv3) == 0) {
        dnas_ssl_version = 3;
    } else if (libc_strcmp(ssl_get_version_name(ssl), str_tlsv1) == 0) {
        dnas_ssl_version = 1;
    } else {
        dnas_ssl_version = -1;
    }
    if (D_00498DA0 > 0 && func_00498DA8 == 3) {
        ((void (*)(void))dnas_trace_busy_wait)();
        clear = D_004666C0;
        for (i = 0; i < 50; i++) {
            clear[i] = 0;
        }
        D_00498DA0 = 0;
    }
    handshake_state = SSL_state(ssl);
    if (dnas_last_ssl_state == handshake_state) {
        if (D_00498D94[0] != 0) {
            clear = dnas_trace_record_82_buffer;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498D94[0] = 0;
        }
        return;
    }
    dnas_last_ssl_state = handshake_state;
    switch (handshake_state) {
    case 0x1110:
    case 0x1111:
    case 0x1210:
    case 0x1211:
        func_L00_004F71E8(0x20);
        break;
    case 0x1120:
    case 0x1121:
        func_L00_004F71E8(0x21);
        break;
    case 0x1130:
    case 0x1131:
        func_L00_004F71E8(0x22);
        break;
    case 0x1140:
    case 0x1141:
        func_L00_004F71E8(0x25);
        break;
    case 0x1150:
    case 0x1151:
        func_L00_004F71E8(0x23);
        break;
    case 0x1160:
    case 0x1161:
        func_L00_004F71E8(0x24);
        break;
    case 0x1170:
    case 0x1171:
    case 0x1172:
        break;
    case 0x1180:
    case 0x1181:
        func_L00_004F71E8(0x26);
        break;
    case 0x1190:
    case 0x1191:
        func_L00_004F71E8(0x27);
        break;
    case 0x11A0:
    case 0x11A1:
        func_L00_004F71E8(0x10);
        break;
    case 0x11B0:
    case 0x11B1:
        func_L00_004F71E8(0x28);
        break;
    case 0x11C0:
    case 0x11C1:
        func_L00_004F71E8(0x11);
        break;
    case 0x11D0:
    case 0x11D1:
        func_L00_004F71E8(0x29);
        break;
    case 0x1010:
    case 0x1011:
        func_L00_004F71E8(0x30);
        break;
    case 0x1020:
    case 0x1021:
        func_L00_004F71E8(0x31);
        break;
    case 0x1030:
    case 0x1031:
        func_L00_004F71E8(0x32);
        break;
    case 0x1040:
    case 0x1041:
        func_L00_004F71E8(0x33);
        break;
    case 0x1050:
    case 0x1051:
    case 0x1052:
    case 0x1053:
        break;
    case 0x1060:
    case 0x1061:
        func_L00_004F71E8(0x34);
        break;
    case 0x1091:
        func_L00_004F71E8(0x36);
        break;
    case 0x1070:
    case 0x1071:
        func_L00_004F71E8(0x35);
        break;
    case 0x1090:
        break;
    }
    if (D_00498D94[0] > 0) {
        if (func_00498DA8 == 3) {
            ((void (*)(void))dnas_trace_busy_wait)();
        }
        if (D_00498D94[0] != 0) {
            clear = D_004666F8;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498DA4 = 0;
            clear = dnas_trace_record_82_buffer;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498D94[0] = 0;
        }
    }
    if (D_00498D98[0] > 0) {
        if (func_00498DA8 == 3) {
            ((void (*)(void))dnas_trace_busy_wait)();
        }
        if (D_00498D98[0] != 0) {
            clear = dnas_trace_record_83_buffer;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498D98[0] = 0;
        }
    }
}
