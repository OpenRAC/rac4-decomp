#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 func_0015A750(void);
extern void func_0015C760(void);
extern void func_0015DA10(void);
extern s32 func_001615C0(void);
extern void func_00161C70(void);
extern void func_00162C50(s32);
extern s32 dme_shutdown(void);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u8 pad18[0x250 - 0x18];
    u8 unk250;
    u8 unk251;
    u8 pad252[0x1681 - 0x252];
    u8 unk1681;
} Type0;
extern Type0 online_session_state;
extern s32 D_0021E0A4;
/* Shuts online play down: stops the voice chat, frees the codec, closes the connection if one is
   open and resets the connection state. Returns whether the library's final shutdown call
   reported non-zero. */
s32 func_0015DA28(void) {
    func_00161C70();
    func_001615C0();
    func_00162C50(D_0021E0A4);
    D_0021E0A4 = 0;
    func_0015DA10();
    func_0015C760();
    if (online_session_state.unk8 != 0) {
        func_0015A750();
        online_session_state.unk8 = 0;
        online_session_state.unk4 = 1;
        online_session_state.unk14 = 1;
    }
    if (online_session_state.unk0 >= 4) {
        online_session_state.unk0 = 3;
    }
    online_session_state.unk250 = 0;
    online_session_state.unk251 = 0;
    online_session_state.unk1681 = 0;
    return dme_shutdown() != 0;
}
