/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    u16 version;
    int vsyncCallback;
    int handlerId;
} GsParameters;
GsParameters *func_001384E0(void);
u64 func_00126EE0(u64 imr);
void func_00127600(int n);
void func_001268A0(int n, int id);
void func_001267A0(int inter, int omode, int ffmode);

/* sce_gs_reset_graph: Reset the graphics system and set interlace, outputMode and frameMode
 * for mode zero. Mode one flushes the GS and mode five updates video settings without a full
 * reset. */
void func_00138350(short mode, short interlace, short outputMode, short frameMode)
{
    GsParameters *graphics;

    switch (mode) {
    case 0:
        graphics = func_001384E0();
        *(volatile u64 *)0x12001000 = 0x200;
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_00126EE0(0xFF00);
        graphics->frameMode = frameMode != 0;
        if (graphics->vsyncCallback) {
            func_00127600(2);
            func_001268A0(2, graphics->handlerId);
            graphics->vsyncCallback = 0;
            graphics->handlerId = 0;
        }
        func_001267A0(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        graphics = func_001384E0();
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->frameMode = frameMode != 0;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        func_001267A0(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    }
}
