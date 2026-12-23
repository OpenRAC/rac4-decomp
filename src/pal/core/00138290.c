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

extern Reply D_00167240;
extern u8 D_00167BC0[];
extern s32 D_0016606C;
extern s32 func_00137558(s32 command);
extern s32 func_00126BC0(s32 semaphore);
extern s32 func_0012A718(void *client, s32 command, u32 mode,
                         const void *send, s32 sendSize,
                         void *receive, s32 receiveSize,
                         void (*complete)(void *), void *argument);

s32 func_00138290__pal(void *output)
{
    s32 result;

    if (!func_00137558(15))
        return 0;
    if (func_0012A718(D_00167BC0, 1, 0, NULL, 0, &D_00167240, sizeof(Reply), NULL, NULL) < 0) {
        func_00126BC0(D_0016606C);
        return 0;
    }
    /* The reply is read through the EE's uncached alias. */
    *(Payload *)output = *(Payload *)((u32)&D_00167240.data | 0x20000000);
    result = *(s32 *)((u32)&D_00167240.status | 0x20000000);
    func_00126BC0(D_0016606C);
    return result;
}
