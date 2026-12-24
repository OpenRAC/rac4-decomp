/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"

extern volatile int D_00165FE8; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile int D_00165FF4; /* volatile: the disc callbacks, from the SIF interrupt */
extern volatile int D_00166020; /* volatile: the disc callbacks, from the SIF interrupt */
typedef struct { u8 pad[0x24]; s32 server; } CdNormalRpcClient;
extern s32 func_00126BC0(s32);
extern volatile s32 D_00165FE8; /* volatile: the disc callbacks, from the SIF interrupt */
extern s32 D_00165FD0;
extern CdNormalRpcClient D_00167190;
extern void func_00129CE0();
extern s32 func_0012A718();
extern int D_00165FD0;
extern int func_001294F0();
extern int func_00126BC0();
typedef struct CdReadRequest {
    s32 firstSector;
    s32 sectors;
    s32 buffer;
    u8 mode[3];
    u8 pad_f;
    void *edges;
    void *result;
} CdReadRequest;
extern volatile s32 D_00165FF8; /* volatile: the disc callbacks, from the SIF interrupt */
extern CdReadRequest D_001660C0;
extern u8 D_001670C0[];
extern s32 D_00167180;
extern char D_00194A30[];
extern char D_00194A48[];

/* mp_sce_cd_read: Start an asynchronous read of sectors from firstSector into buffer using
 * mode. Return one when submitted or zero on failure. The callback repairs partial cache
 * lines. */
s32 func_00137DD0(s32 firstSector, s32 sectors, s32 buffer, u8 *mode)
{
    extern s32 func_001373B0();
    extern s32 func_00137258();
    extern void D_00136EB8();
    CdReadRequest *request = &D_001660C0;
    s32 bytes;

    if (!(D_00165FF8 & 1)) {
        if (func_001373B0() == 6) {
            return 0;
        }
    }
    if (!func_00137258(4)) {
        return 0;
    }
    request->firstSector = firstSector;
    request->sectors = sectors;
    request->buffer = buffer;
    request->mode[0] = mode[0];
    request->mode[1] = mode[1];
    request->mode[2] = mode[2];
    request->edges = D_001670C0;
    request->result = &D_00167180;
    /* The data pattern selects 2048, 2328 or 2340 bytes per sector. */
    switch (mode[2]) {
    case 1:
        bytes = sectors * 0x918;
        break;
    case 2:
        bytes = sectors * 0x924;
        break;
    case 0:
    default:
        bytes = sectors << 11;
        break;
    }
    D_00167180 = 0;
    if (!(D_00165FF8 & 2)) {
        func_00129CE0(buffer, bytes);
    }
    func_00129CE0(D_001670C0, 0x90);
    func_00129CE0(request, 0x18);
    func_00129CE0(&D_00167180, 4);
    if (D_00165FD0 > 0) {
        func_001294F0(D_00194A30);
    }
    D_00166020 = 1;
    D_00165FF4 = 1;
    if (func_0012A718(&D_00167190, 1, 1, request, 0x18, 0, 0, D_00136EB8, D_001670C0) < 0) {
        D_00166020 = 0;
        D_00165FF4 = 0;
        func_00126BC0(D_00165FE8);
        return 0;
    }
    if (D_00165FD0 > 0) {
        func_001294F0(D_00194A48);
    }
    return 1;
}
