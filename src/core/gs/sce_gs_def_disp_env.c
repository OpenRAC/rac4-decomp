/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/12C128.c (func_0012C138). */
typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
    u16 version;
    int vsc;
    int vscid;
} GsSystemParams;

/* libgraph sceGsSetDefDispEnv (graph003.o), as rac1-decomp and rac2-decomp have it */
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} GsDisplayEnv;
extern char str_sce_gs_def_disp_env_not[];

/* Fills a GS display environment for the pixel format, size and screen offset, choosing register
   values by video output mode and interlace. */
void sceGsDefDispEnv(GsDisplayEnv *env, s16 psm, s16 width, s16 height, s16 dx, s16 dy) {
    extern s32 checkModelVersion(void);
    extern void kernel_syscall_128(s32, s32 *, s32 *, s32 *, s32 *);
    GsSystemParams *param;
    int dx1, dy1, dx2, dy2;
    int mode;
    short omode;
    unsigned short imode;

    param = sce_gs_get_gparam();
    if (param->omode != 2 && param->omode != 3 && checkModelVersion() != 0) {
        kernel_syscall_128(param->omode, &dx1, &dy1, &dx2, &dy2);
    } else {
        dy2 = 0;
        dx2 = 0;
        dy1 = 0;
        dx1 = 0;
    }
    imode = param->inter;
    env->pmode = 0x66;
    if (param->inter != 0) {
        if (param->ffmode != 0) {
            env->smode2 = 3;
        } else {
            env->smode2 = 1;
        }
    } else {
        env->smode2 = 2;
    }
    env->dispfb = ((unsigned long)(psm & 0xF) << 15) | ((unsigned long)(((width + 63) >> 6) & 0x3F) << 9);
    omode = param->omode;
    if (omode == 2) {
        if ((short)imode == 1) {
            int magh = (width + 2559) / width;
            unsigned long dxo = (unsigned long)dx1 + 636;
            env->display =
                ((((unsigned long)(magh - 1) << 23) |
                  (((dx * magh + dxo) & 0xFFF) | ((unsigned long)(param->ffmode ? (height << 1) - 1 : height - 1) << 44))) |
                 (((unsigned long)(dy + dy1 + 50) & 0xFFF) << 12)) |
                ((unsigned long)(magh * width - 1) << 32);
        } else {
            int magh = (width + 2559) / width;
            unsigned long dxo = (unsigned long)dx1 + 636;
            magh = (width + 2559) / width;
            env->display = ((((unsigned long)((width + 2559) / width - 1) << 23) |
                              (((dx * ((width + 2559) / width) + dxo) & 0xFFF) | ((unsigned long)(height - 1) << 44))) |
                             (((unsigned long)(dy + dy1 + 25) & 0xFFF) << 12)) |
                            ((unsigned long)((width + 2559) / width * width - 1) << 32);
        }
    } else if (omode == 3) {
        if ((short)imode == 1) {
            int magh = (width + 2559) / width;
            unsigned long dxo = (unsigned long)dx1 + 656;
            env->display =
                ((((unsigned long)(magh - 1) << 23) |
                  (((dx * magh + dxo) & 0xFFF) | ((unsigned long)(param->ffmode ? (height << 1) - 1 : height - 1) << 44))) |
                 (((unsigned long)(dy + dy1 + 72) & 0xFFF) << 12)) |
                ((unsigned long)(magh * width - 1) << 32);
        } else {
            int magh = (width + 2559) / width;
            unsigned long dxo = (unsigned long)dx1 + 656;
            magh = (width + 2559) / width;
            env->display = ((((unsigned long)((width + 2559) / width - 1) << 23) |
                              (((dx * ((width + 2559) / width) + dxo) & 0xFFF) | ((unsigned long)(height - 1) << 44))) |
                             (((unsigned long)(dy + dy1 + 36) & 0xFFF) << 12)) |
                            ((unsigned long)((width + 2559) / width * width - 1) << 32);
        }
    } else if (omode == 0x50) {
        unsigned long dxo = (unsigned long)(dx * 2) + 232;
        env->display =
            ((((unsigned long)(height - 1) << 44) | ((((720 - width) / 2 * 2 + (unsigned long)dx1 + dxo) & 0xFFF) | 0x800000)) |
             (((unsigned long)(dy + dy1 + 35) & 0xFFF) << 12)) |
            ((unsigned long)(width * 2 - 1) << 32);
    } else {
        kprintf(str_sce_gs_def_disp_env_not);
    }
    env->bgcolor = 0;
}
