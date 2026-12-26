/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004BA208 (src/levels/39_multiplayer_menu/L39_004B9C88.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 dnas_trace_busy_wait(void);

extern void func_L00_004F71E8(s32);
extern s32 dnas_ssl_version;
extern s32 D_00498D94[];
extern s32 D_00498D98[];
extern s32 D_00498D9C[];
extern s32 D_00498DA0;
extern s32 func_00498DA8;
extern u8 dnas_trace_record_82_buffer[];
extern u8 dnas_trace_record_83_buffer[];
extern u8 D_004666C0[];

/* SSL info callback: for an alert event, records a code for its direction and alert number, then
   clears the captured message buffer that belongs to it. */
void dnas_trace_alert(void *ssl, s32 where, s32 alert) {
    u32 i;
    u8 *clear;

    if (where & 0x4000) {
        if (where & 8) {
            switch (alert & 0xFF) {
            case 0x0:
                func_L00_004F71E8(0x40);
                break;
            case 0xA:
                func_L00_004F71E8(0x41);
                break;
            case 0x14:
                func_L00_004F71E8(0x42);
                break;
            case 0x1E:
                func_L00_004F71E8(0x43);
                break;
            case 0x28:
                func_L00_004F71E8(0x44);
                break;
            case 0x29:
                func_L00_004F71E8(0x45);
                D_00498D9C[0] = 1;
                break;
            case 0x2A:
                func_L00_004F71E8(0x46);
                break;
            case 0x2B:
                func_L00_004F71E8(0x47);
                break;
            case 0x2C:
                func_L00_004F71E8(0x48);
                break;
            case 0x2D:
                func_L00_004F71E8(0x49);
                break;
            case 0x2E:
                func_L00_004F71E8(0x4A);
                break;
            case 0x2F:
                func_L00_004F71E8(0x4B);
                break;
            case 0x15:
                func_L00_004F71E8(0x80);
                break;
            case 0x16:
                func_L00_004F71E8(0x81);
                break;
            case 0x30:
                func_L00_004F71E8(0x82);
                break;
            case 0x31:
                func_L00_004F71E8(0x83);
                break;
            case 0x32:
                func_L00_004F71E8(0x84);
                break;
            case 0x33:
                func_L00_004F71E8(0x85);
                break;
            case 0x3C:
                func_L00_004F71E8(0x86);
                break;
            case 0x46:
                func_L00_004F71E8(0x87);
                break;
            case 0x47:
                func_L00_004F71E8(0x88);
                break;
            case 0x50:
                func_L00_004F71E8(0x89);
                break;
            case 0x5A:
                func_L00_004F71E8(0x8A);
                break;
            case 0x64:
                func_L00_004F71E8(0x8B);
                break;
            case 0x1:
                func_L00_004F71E8(0x60);
                break;
            case 0x2:
                func_L00_004F71E8(0x61);
                D_00498D9C[0] = 1;
                break;
            case 0x4:
                func_L00_004F71E8(0x62);
                break;
            case 0x6:
                func_L00_004F71E8(0x63);
                break;
            }
        }
        if (where & 4) {
            switch (alert & 0xFF) {
            case 0x0:
                func_L00_004F71E8(0x50);
                break;
            case 0xA:
                func_L00_004F71E8(0x51);
                break;
            case 0x14:
                func_L00_004F71E8(0x52);
                break;
            case 0x1E:
                func_L00_004F71E8(0x53);
                break;
            case 0x28:
                func_L00_004F71E8(0x54);
                break;
            case 0x29:
                func_L00_004F71E8(0x55);
                break;
            case 0x2A:
                func_L00_004F71E8(0x56);
                break;
            case 0x2B:
                func_L00_004F71E8(0x57);
                break;
            case 0x2C:
                func_L00_004F71E8(0x58);
                break;
            case 0x2D:
                func_L00_004F71E8(0x59);
                break;
            case 0x2E:
                func_L00_004F71E8(0x5A);
                break;
            case 0x2F:
                func_L00_004F71E8(0x5B);
                break;
            case 0x15:
                func_L00_004F71E8(0x90);
                break;
            case 0x16:
                func_L00_004F71E8(0x91);
                break;
            case 0x30:
                func_L00_004F71E8(0x92);
                break;
            case 0x31:
                func_L00_004F71E8(0x93);
                break;
            case 0x32:
                func_L00_004F71E8(0x94);
                break;
            case 0x33:
                func_L00_004F71E8(0x95);
                break;
            case 0x3C:
                func_L00_004F71E8(0x96);
                break;
            case 0x46:
                func_L00_004F71E8(0x97);
                break;
            case 0x47:
                func_L00_004F71E8(0x98);
                break;
            case 0x50:
                func_L00_004F71E8(0x99);
                break;
            case 0x5A:
                func_L00_004F71E8(0x9A);
                break;
            case 0x64:
                func_L00_004F71E8(0x9B);
                break;
            case 0x1:
                func_L00_004F71E8(0x70);
                break;
            case 0x2:
                func_L00_004F71E8(0x71);
                break;
            case 0x4:
                func_L00_004F71E8(0x72);
                break;
            case 0x6:
                func_L00_004F71E8(0x73);
                break;
            }
        }
        if (dnas_ssl_version == 2) {
            if (D_00498DA0 > 0) {
                if (func_00498DA8 == 3) {
                    ((void (*)(void))dnas_trace_busy_wait)();
                }
                clear = D_004666C0;
                for (i = 0; i < 0x32; i++) {
                    clear[i] = 0;
                }
                D_00498DA0 = 0;
            }
        } else if (D_00498D94[0] > 0 && (where & 4)) {
            if (func_00498DA8 == 3) {
                ((void (*)(void))dnas_trace_busy_wait)();
            }
            clear = dnas_trace_record_82_buffer;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498D94[0] = 0;
        } else if (D_00498D98[0] > 0 && (where & 8)) {
            if (func_00498DA8 == 3) {
                ((void (*)(void))dnas_trace_busy_wait)();
            }
            clear = dnas_trace_record_83_buffer;
            for (i = 0; i < 0x100; i++) {
                clear[i] = 0;
            }
            D_00498D98[0] = 0;
        }
    }
}
