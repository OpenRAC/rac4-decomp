/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct AssetLoad AssetLoad;
struct AssetLoad {
    char _p0[0x8];
    s32 result;
    char _pC[0x18];
    s32 state;
};

s32 func_004FE9A0();

/* Disc read callback of the asset load: result 0 moves to state 2; results 1 and 2 record the
   result and move to state 7, and 2 also steps the state machine. */
void func_004FECE8(AssetLoad *load, s32 result) {
    switch (result) {
    case 0:
        load->state = 2;
        return;
    case 1:
        load->result = result;
        load->state = 7;
        break;
    case 2:
        load->result = result;
        load->state = 7;
        func_004FE9A0();
        break;
    }
}
