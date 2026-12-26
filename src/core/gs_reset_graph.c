/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    u16 version;
    int vsyncCallback;
    int handlerId;
} GsParameters;
GsParameters *sce_gs_get_gparam(void);
u64 gs_put_imr(u64 imr);
void disable_intc_safe(int n);
void remove_intc_handler(int n, int id);
void set_crt_mode(int inter, int omode, int ffmode);

/* sce_gs_reset_graph: Reset the graphics system and set interlace, outputMode and frameMode
 * for mode zero. Mode one flushes the GS and mode five updates video settings without a full
 * reset. */
void gs_reset_graph(short mode, short interlace, short outputMode, short frameMode)
{
    GsParameters *graphics;

    switch (mode) {
    case 0:
        graphics = sce_gs_get_gparam();
        *(volatile u64 *)0x12001000 = 0x200;
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        gs_put_imr(0xFF00);
        graphics->frameMode = frameMode != 0;
        if (graphics->vsyncCallback) {
            disable_intc_safe(2);
            remove_intc_handler(2, graphics->handlerId);
            graphics->vsyncCallback = 0;
            graphics->handlerId = 0;
        }
        set_crt_mode(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    case 1:
        *(volatile u64 *)0x12001000 = 0x100;
        break;
    case 5:
        graphics = sce_gs_get_gparam();
        graphics->interlace = interlace;
        graphics->outputMode = outputMode;
        graphics->frameMode = frameMode != 0;
        graphics->version = (*(volatile u64 *)0x12001000 >> 16) & 0xFF;
        set_crt_mode(interlace & 1, outputMode & 0xFF, frameMode & 1);
        break;
    }
}
