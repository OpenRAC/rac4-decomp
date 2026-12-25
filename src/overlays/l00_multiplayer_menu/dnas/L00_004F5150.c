/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 func_L00_004F3ED8(void);
extern void func_L00_004F3F50(void);
extern void ssl_connection_free(s32 arg0);
extern s32 SSL_shutdown(void *arg0);
extern s32 func_L00_00566440(s32 arg0, s32 arg1);
extern s32 dnas_socket[];
extern s32 D_00498D78[];
extern s32 dnas_ssl_enabled[];
extern s32 dnas_ssl[];

/* Tears down the pending state and resets the globals. */
s32 func_L00_004F5150(void)
{
  s32 r = func_L00_004F3ED8();
  if (dnas_ssl_enabled[0] != 0)
  {
    if (dnas_ssl[0] != 0)
    {
      SSL_shutdown((void *) dnas_ssl[0]);
      ssl_connection_free(dnas_ssl[0]);
      dnas_ssl[0] = 0;
    }
  }
  if (dnas_socket[0] >= 0)
  {
    func_L00_00566440(dnas_socket[0], 0);
    dnas_socket[0] = -1;
  }
  D_00498D78[0] = 0;
  if (r >= 0)
  {
    func_L00_004F3F50();
  }
  return 0;
}
