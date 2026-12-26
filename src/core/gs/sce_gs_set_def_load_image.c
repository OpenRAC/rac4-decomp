/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef int Quad __attribute__((mode(TI)));
typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long f16 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs1 : 60;
} Type1;
typedef struct {
    Type1 f0;
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    long f40;
    long f48;
    Type1 f50;
} Type2;
extern char gs_load_image_setup_error_text[];
/* Builds the GIF packet that uploads a w by h image to GS memory; returns the register count,
   or 0 if the image is too big for one transfer. */
int sce_gs_set_def_load_image(Type2 *load, short dbp, short dbw, short dpsm, short x, short y, short w, short h) {
    extern int kprintf();
    int qwc;
    qwc = 0;
    switch (dpsm) {
    case 0:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    }
    if (qwc > 0x7FFF) {
        kprintf(gs_load_image_setup_error_text);
        return 0;
    }
    *(Quad *)&load->f50 = 0;
    *(Quad *)&load->f0 = 0;
    load->f50.nloop = qwc;
    load->f0.nloop = 4;
    load->f0.nreg = 1;
    load->f0.regs0 = 0xE;
    load->f10 = ((long)dbp << 32) | ((long)dbw << 48) | ((long)dpsm << 56);
    load->f18 = 0x50;
    load->f20 = ((long)x << 32) | ((long)y << 48);
    load->f28 = 0x51;
    load->f30 = (long)w | ((long)h << 32);
    load->f38 = 0x52;
    load->f40 = 0;
    load->f48 = 0x53;
    load->f50.eop = 1;
    load->f50.flg = 2;
    CpuSync();
    return 6;
}
