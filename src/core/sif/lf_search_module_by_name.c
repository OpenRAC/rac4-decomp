/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern char *libc_strncpy(char *, char *, s32);
extern s32 sce_sif_call_rpc();
extern s32 lf_bind(void);
extern s32 lf_version_mismatch(void);
extern char lf_request_module_name[];
extern char loadfile_rpc_client[];

/* copies a name into the request buffer and sends it */
s32 lf_search_module_by_name(char *name) {
    char *buf;
    if (lf_bind() < 0) {
        return (s32)0xFFFF0000u;
    }
    if (lf_version_mismatch()) {
        return (s32)0xFFFEFFFCu;
    }
    libc_strncpy(lf_request_module_name, name, 0xFC);
    buf = lf_request_module_name - 8;
    buf[0x103] = 0;
    if (sce_sif_call_rpc(loadfile_rpc_client, 9, 0, buf, 0x200, buf, 4, 0, 0) < 0) {
        return (s32)0xFFFEFFFFu;
    }
    return *(s32 *)buf;
}
