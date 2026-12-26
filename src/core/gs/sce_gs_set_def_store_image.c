/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"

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
    u32 f0[4];
    Type1 f10;
    long f20;
    long f28;
    long f30;
    long f38;
    long f40;
    long f48;
    long f50;
    long f58;
    long f60;
    long f68;
} Type2;

/* Builds the packet that copies a rectangle of GS memory back to main memory; returns the register count. */
int sce_gs_set_def_store_image(Type2 *store, short sbp, short sbw, short spsm, short x, short y, short w, short h)
{
    store->f0[0] = 0;
    store->f50 = 0;
    store->f0[1] = 0x06008000;
    store->f0[2] = 0x13000000;
    store->f0[3] = 0x50000006;
    *(Quad *)&store->f10 = 0;
    store->f10.nloop = 5;
    store->f10.eop = 1;
    store->f10.nreg = 1;
    store->f10.regs0 = 0xE;
    store->f20 = (long)sbp | ((long)sbw << 16) | ((long)spsm << 24);
    store->f28 = 0x50;
    store->f30 = (long)x | ((long)y << 16);
    store->f38 = 0x51;
    store->f40 = (long)w | ((long)h << 32);
    store->f48 = 0x52;
    store->f58 = 0x61;
    store->f60 = 1;
    store->f68 = 0x53;
    CpuSync();
    return 7;
}
