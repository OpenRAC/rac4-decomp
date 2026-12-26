/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 backgroundColor;
} GsDisplayEnv;
typedef struct {
    s16 interlace;
    s16 outputMode;
    s16 frameMode;
    s16 version;
} GsParameters;
extern void *sce_gs_get_gparam(void);

/* mp_sce_gs_put_disp_env: Write the display environment to the GS. Select the display
 * register addresses according to the saved hardware revision. */
void gs_put_disp_env(GsDisplayEnv *display)
{
    GsParameters *graphics = sce_gs_get_gparam();

    if (graphics->version == 1) {
        *(volatile u64 *)0x12000000 = display->pmode;
        *(volatile u64 *)0x12000070 = display->dispfb;
        *(volatile u64 *)0x12000080 = display->display;
        *(volatile u64 *)0x120000C0 = display->backgroundColor;
    } else {
        *(volatile u64 *)0x12000000 = display->pmode;
        *(volatile u64 *)0x12000020 = display->smode2;
        *(volatile u64 *)0x12000090 = display->dispfb;
        *(volatile u64 *)0x120000A0 = display->display;
        *(volatile u64 *)0x120000E0 = display->backgroundColor;
    }
}
