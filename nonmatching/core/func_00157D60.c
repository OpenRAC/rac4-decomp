/* Not matching yet: BYTES 4/568 (2 words differ) (tools/try_func.py func_00157D60 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    u8 pad[0x24];
    s32 ready;
} Channel;

typedef struct {
    s32 f0;
    u8 pad[0xC];
    s32 f10;
} Request;

extern void func_00129D90(s32);
extern s32 func_0012A538(void *, s32, s32);
extern s32 func_0011D5D8(const char *, ...);
extern void func_00158A30(s32 cmd, s32 len, void *data);
extern char D_001A4720[], D_001A4748[];
extern Channel D_001BD480, D_001C1FC0;
extern Request D_001C1F80;
extern s32 D_001BD700[], D_001BE700[];
extern u8 D_001BF700[], D_001C0700[], D_001C1700[], D_001C1B40[];
extern u64 D_0021DD00;
extern u32 D_0021D9C0;
s32 *D_0021DCC8[2] = { D_001BD700, D_001BE700 };
u8 *D_0021DCE0[2] = { D_001C1700, D_001C1B40 };
u8 *D_0021DCD8[2] = { D_001BF700, D_001C0700 };
s32 D_0021DD20 = 0;
s32 D_0021DCF0 = 0;
s32 D_0021DCF8 = 0;
s32 D_0021DCD0[2] = { 0xFFC, 0xFFC };

/* Sets up the two halves of the message buffers, connects to both services on the other processor, trying again until
 * each is there, and sends the first message. Bit 1 of flags keeps the messages about waiting quiet. */
void func_00157D60(s32 flags) {
    struct {
        Request *request;
        s32 flags;
    } msg;
    s32 i;

    D_0021DCC8[0] = D_001BD700;
    D_0021DCC8[1] = D_001BE700;
    D_0021DCE0[0] = D_001C1700;
    D_0021DCE0[1] = D_001C1B40;
    D_0021DCD8[0] = D_001BF700;
    D_0021DCD8[1] = D_001C0700;
    if (flags & 2) {
        D_0021DD20 = 1;
    } else {
        D_0021DD20 = 0;
    }

    func_00129D90(0);
    do {
        if (func_0012A538(&D_001BD480, 0x123456, 0) < 0) {
            func_0011D5D8(D_001A4720, D_001A4748, 0xB5);
            for (;;) {
            }
        }
        for (i = 9999; i != -1; i--) {
        }
    } while (D_001BD480.ready == 0);

    D_0021DCF0 = 0;
    D_0021DCF8 = 0;
    D_0021DD00 = 0;
    D_0021D9C0 = 0;
    do {
        if (func_0012A538(&D_001C1FC0, 0x123457, 0) < 0) {
            func_0011D5D8(D_001A4720, D_001A4748, 0xCA);
            for (;;) {
            }
        }
        for (i = 9999; i != -1; i--) {
        }
    } while (D_001C1FC0.ready == 0);

    D_001C1F80.f0 = 0;
    D_001C1F80.f10 = 0;
    D_001BD700[0] = 0;
    D_001BE700[0] = 0;
    D_0021DCD0[0] = 0xFFC;
    D_0021DCD0[1] = 0xFFC;
    msg.flags = flags;
    msg.request = &D_001C1F80;
    func_00158A30(0, 8, &msg);
}
