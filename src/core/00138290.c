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

s32 func_00138290(void *output)
{
    s32 result;

    if (!func_00137558(15))
        return 0;
    if (func_0012A718(D_00167B40, 1, 0, NULL, 0, &D_001671C0, sizeof(Reply), NULL, NULL) < 0) {
        func_00126BC0(D_00165FEC);
        return 0;
    }
    /* The reply is read through the EE's uncached alias. */
    *(Payload *)output = *(Payload *)((u32)&D_001671C0.data | 0x20000000);
    result = *(s32 *)((u32)&D_001671C0.status | 0x20000000);
    func_00126BC0(D_00165FEC);
    return result;
}
