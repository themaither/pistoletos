#ifndef TMLIB_H_INCLUDED
#define TMLIB_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdarg.h>
#include <stddef.h>

  /* Initializes all library systems.  'argc' and 'argv' are argument you get
     in main. */
  void tm_init (int argc, char **argv);

  /* Does what 'tm_init' does, but in opposite way. */
  void tm_unload (void);

  /* Usually set to argv[0]. */
  void set_programname (const char *);

  /* Get program name. */
  const char *programname (void);

  /* Print a stylized message. */
  void progmsg (const char *fmt, ...);

  /* Print a stylized message (hard way). */
  void vprogmsg (const char *fmt, va_list);

#define progmsg_at()                                                          \
  fprintf (stderr, "   at %s:%d (%s): \n", __FILE__, __LINE__,                \
           __PRETTY_FUNCTION__);

#define DELME(...) progmsg (__VA_ARGS__)

  enum
  {
    SITINIT,
    SITUPDATE,
    SITDRAW
  };

  /* Shitty way of doing coroutines. Changes behaviouer of some functions
     when set to values from previosly defined enum. */
  extern int sit;

  /* Min and max for integers. */
  int min (int, int);
  int max (int, int);

  /* You probably already know what clamps do. */
  int clamp (int, int low, int high);
  double fclamp (double, double low, double high);
  float fclampf (float, float low, float high);

  /* You're not a true game developer if you don't know how lerp works. */
  float flerpf (float lh, float rh, float amount);

  /* Structure, that can store functions with different arguments.  You
     shouldn't look here, instead use functions below. */
  typedef struct
  {
    void (*M_fn) (void);

    union
    {
      struct
      {
        int M_note;
        void (*M_fn_note) (int);
      } UM_note;

      struct
      {
        void *M_ptr;
        void (*M_fn_ptr) (void *);
      } UM_ptr;

      const char *UM_echo;
    };

  } delegate_t;

  /* Create delegate with no captures. */
  delegate_t mkdelegate (void (*) (void));

  /* Create delegate which does nothing. */
  delegate_t nodelegate (void);

  /* Create delegate with captured number. */
  delegate_t mkdelegate_note (void (*) (int), int);

  /* Create delegate with captured pointer. */
  delegate_t mkdelegate_ptr (void (*) (void *), void *);

  delegate_t mkdelegate_echo (const char *);

  /* Run delegate. */
  void delegate_call (delegate_t);

  /* Sets a message shown if --help is passed. */
  void optbus_doc (const char *doc);

  /* Pushes an argument.  When --'name' is passed as an argument, 'handler' is
     called.  If 'doc' is not null a small note appears in --help message. Does
     not support 'delegate_t' because lolz. */
  void optbus_push (const char *name, const char *doc, void (*handler) (void));

  /* Does the command line arguments parsing.  */
  void optbus_parse ();

  /* Duplocate formatted string.  Returned value should be freed using
     'free' function. */
  char *strdupf (const char *fmt, ...);

  /* Sets a string to be parsed by 'strwstok'. */
  void strwstok_begin (const char *);

  /* Tokenizes a string with whitespace as separator.  Multiple whitespaces in
     one place are ignored. */
  const char *strwstok (void);

  /* Splits string info fields, which you can get by calling 'strf'. */
  void strfields (const char *str);

  /* Check if 'str' starts with 'prefix'. */
  int strpre (const char *str, const char *prefix);

  /* Get field by index 'i'.  You need to call 'strfields' before calling
     this function.  Count starts from zero. */
  const char *strf (size_t i);

  /* Send a line to somewhere. */
  void sendl (const char *);

  /* Receive a line from somewhere.  Returns NULL if nothing to get.  */
  const char *recvl (void);

  /* Everything that 'sendl' and 'recvl' do, but from the opposite side. */
  void back_sendl (const char *);
  const char *back_recvl (void);

  /* Send everything that happens inside program through sendl. */
  void loudmode (void);

  /* Send a line if in loud mode. */
  void loud_sendl (const char *);

  /* Send additional information about the line source.  Should be called
     before 'back_sendl'.  Info format described in 'recvinfo'.  Argument
     should be valid when 'back_sendl' is called. */
  void back_sendinfo (const char *);

  /* Get additional information about a line.  Usually contains a file name and
     a line number separated by colon.  Should be called after 'recvl'. */
  const char *recvinfo (void);

  /* Write and read lines if possible.  Lines can be send using 'sendl'.  Lines
     can be read using 'recvl'. */
  int iosync (void);

  /* Set the timeout for 'iosync' reading.  '0' means no waiting, '-1' means
     wait until available.  Set to '-1' by default.  Time units are same as in
     'poll'.
     */
  void iosync_timeout (int);

  /* Pushes a context to screen stack. */
  void screen_host_push (delegate_t select);

  /* Pops screen stack */
  void screen_host_pop (void);

  /* Selects top screen for operations. */
  void screen_host_select (void);

  extern delegate_t screen_host_reset;

  /* Tool for gathering commands from libraries. */
  void clibus_push (const char *name, void (*fn) (void));

  /* Returns value greater that one if command was received. */
  int clibus_eval (const char *field);

  /* Affect next call to 'clibus_push'. */
  void clibus_doc (const char *);
  void clibus_usage (const char *);

  /* Show list of registered commands. */
  void clibus_apropos (void);

  /* Show commands and descriptions. */
  void clibus_help (void);

  /* Sends list of registered commands through 'sendl'. */
  void clibus_netapropos (void);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_H_INCLUDED */
