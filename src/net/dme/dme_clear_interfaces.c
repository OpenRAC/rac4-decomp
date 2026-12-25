#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 D_00167F2C_[];
extern s32 D_00167F30_[];
extern s32 D_00167F34_[];
extern s32 D_00167F38_[];
extern s32 D_00167F3C_[];
extern s32 D_00167F40_[];
extern s32 D_00167F44_[];
extern s32 D_00167F48_[];
extern s32 D_00167F4C_[];
extern s32 D_00167F50_[];
extern s32 D_001681A0_[];
#define D_00167F2C (D_00167F2C_[0])
#define D_00167F30 (D_00167F30_[0])
#define D_00167F34 (D_00167F34_[0])
#define D_00167F38 (D_00167F38_[0])
#define D_00167F3C (D_00167F3C_[0])
#define D_00167F40 (D_00167F40_[0])
#define D_00167F44 (D_00167F44_[0])
#define D_00167F48 (D_00167F48_[0])
#define D_00167F4C (D_00167F4C_[0])
#define D_00167F50 (D_00167F50_[0])
#define D_001681A0 (D_001681A0_[0])

/* Clears the registered interface pointers. */
void dme_clear_interfaces(void) {
    net_session_api = 0;
    D_00167F30 = 0;
    rt_socket_api = 0;
    net_object_context = 0;
    net_transport_api = 0;
    D_00167F40 = 0;
    net_callbacks = 0;
    D_00167F44 = 0;
    D_00167F48 = 0;
    D_00167F4C = 0;
    net_video_codec_api = 0;
}
