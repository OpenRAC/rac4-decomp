/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 dnas_arm_timeout(void);
extern void dnas_cancel_timeout(void);
extern void ssl_connection_free(s32 arg0);
extern s32 SSL_shutdown(void *arg0);
extern s32 net_socket_close_mp(s32 arg0, s32 arg1);
extern s32 dnas_socket[];
extern s32 dnas_connection_open[];
extern s32 dnas_ssl_enabled[];
extern s32 dnas_ssl[];

/* Tears down the pending state and resets the globals. */
s32 dnas_transport_close(void)
{
  s32 r = dnas_arm_timeout();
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
    net_socket_close_mp(dnas_socket[0], 0);
    dnas_socket[0] = -1;
  }
  dnas_connection_open[0] = 0;
  if (r >= 0)
  {
    dnas_cancel_timeout();
  }
  return 0;
}
