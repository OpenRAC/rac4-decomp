/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    u8 bytes[8];
} Payload;

typedef struct {
    s32 status;
    Payload data;
    u32 reserved;
} Reply;

extern Reply D_001671C0;
extern u8 D_00167B40[];
extern s32 D_00165FEC;
extern s32 func_00137558(s32 command);
extern s32 func_00126BC0(s32 semaphore);
extern s32 func_0012A718(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

extern s32 D_00167600;
extern s32 D_00167B68, D_00167B6C, D_00167B70;
extern void func_00129CE0(const void *buffer, s32 length);

s32 func_001381B8(s32 value)
{
    s32 *payload = &D_00167600;
    s32 result;

    if (!func_00137558(0x22))
        return 0;
    *payload = value;
    func_00129CE0(payload, sizeof(D_00167600));
    if (func_0012A718(D_00167B40, D_00167B68, 0,
                      payload, D_00167B6C, &D_001671C0, D_00167B70,
                      NULL, NULL) < 0) {
        func_00126BC0(D_00165FEC);
        return 0;
    }
    /* Read the reply through its uncached alias. */
    result = *(s32 *)((u32)&D_001671C0.status | 0x20000000);
    func_00126BC0(D_00165FEC);
    return result;
}
