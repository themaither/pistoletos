#include <config.h>

#include "tmlib.h"

#include <queue>
#include <string.h>
#include <stdlib.h>

static std::queue<char *> S_recvl_queue;
static std::queue<char *> S_recvl_info_queue;

static char *S_recvl_buffer = NULL;
static char *S_recvl_info = NULL;

static char *S_sendl_buffer = NULL;

static std::queue<char *> S_sendl_queue;

static const char *S_back_sendinfo = NULL;

static int S_loud = 0;

extern "C"
{

  void
  tmui_com_init (void)
  {
    optbus_push ("loud", "Prints everything that happens inside this program",
                 loudmode);
  }

  void
  sendl (const char *line)
  {
    if (!line)
      {
        S_sendl_queue.push (NULL);
        return;
      }

    S_sendl_queue.push (strdup (line));
  }

  void
  loudmode (void)
  {
    S_loud = 1;
  }

  void
  loud_sendl (const char *line)
  {
    if (S_loud)
      sendl (line);
  }

  void
  back_sendinfo (const char *info)
  {
    S_back_sendinfo = info;
  }

  void
  back_sendl (const char *line)
  {
    if (!line)
      {
        S_recvl_queue.push (NULL);
        return;
      }

    S_recvl_queue.push (strdup (line));
    S_recvl_info_queue.push (strdup (S_back_sendinfo));
    S_back_sendinfo = NULL;
  }

  const char *
  recvl (void)
  {
    if (S_recvl_queue.empty ())
      return NULL;

    char *line = S_recvl_queue.front ();
    S_recvl_queue.pop ();

    if (!line)
      return NULL;

    if (S_recvl_info)
      free (S_recvl_info);

    S_recvl_info = strdup (S_recvl_info_queue.front ());
    S_recvl_info_queue.pop ();

    if (S_recvl_buffer)
      free (S_recvl_buffer);

    S_recvl_buffer = line;
    return S_recvl_buffer;
  }

  const char *
  recvinfo (void)
  {
    return S_recvl_info;
  }

  const char *
  back_recvl (void)
  {
    if (S_sendl_queue.empty ())
      return NULL;

    char *line = S_sendl_queue.front ();
    S_sendl_queue.pop ();

    if (!line)
      return NULL;

    if (S_sendl_buffer)
      free (S_sendl_buffer);

    S_sendl_buffer = line;
    return S_sendl_buffer;
  }
}
