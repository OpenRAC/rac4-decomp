/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern void func_L00_004F4008(void);
extern void func_L00_004F4830(void);
extern void func_L00_004F4E78(void);
extern void dnas_transport_read(void);
extern void func_L00_004F5150(void);
extern void dnas_transport_cleanup(void);
extern void dnas_transport_interrupt(void);
extern void dnas_set_endpoint(void);
extern void func_L00_004F5A78(void);

/* fills a table of callbacks */
s32 func_L00_004F3F90(void **arg0) {
    arg0[0] = func_L00_004F4008;
    arg0[1] = func_L00_004F4830;
    arg0[2] = func_L00_004F4E78;
    arg0[3] = dnas_transport_read;
    arg0[4] = func_L00_004F5150;
    arg0[5] = dnas_transport_cleanup;
    arg0[6] = dnas_transport_interrupt;
    arg0[7] = dnas_set_endpoint;
    arg0[8] = func_L00_004F5A78;
    return 0;
}
