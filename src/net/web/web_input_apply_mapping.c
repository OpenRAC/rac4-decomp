/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct WebInput WebInput;
struct WebInput {
    char _p0[0x8];
    s32 default_codes;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 active_codes;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
};

/* Copies the first table of 26 action codes into the active table. */
void web_input_apply_mapping(WebInput *input) {
    input->active_codes = input->default_codes;
    input->f74 = input->fC;
    input->f78 = input->f10;
    input->f7C = input->f14;
    input->f80 = input->f18;
    input->f84 = input->f1C;
    input->f88 = input->f20;
    input->f8C = input->f24;
    input->f90 = input->f28;
    input->f94 = input->f2C;
    input->f98 = input->f30;
    input->f9C = input->f34;
    input->fA0 = input->f38;
    input->fA4 = input->f3C;
    input->fA8 = input->f40;
    input->fAC = input->f44;
    input->fB0 = input->f48;
    input->fB4 = input->f4C;
    input->fB8 = input->f50;
    input->fBC = input->f54;
    input->fC0 = input->f58;
    input->fC4 = input->f5C;
    input->fC8 = input->f60;
    input->fCC = input->f64;
    input->fD0 = input->f68;
    input->fD4 = input->f6C;
}
