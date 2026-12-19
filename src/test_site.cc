#include <config.h>

#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>

extern "C" Texture2D greennose_texture;
extern "C" Texture2D bg5_texture;

static float startxx;
static float startyy;
static float startwidth;
static float startheight;
static float endxx;
static float endyy;
static float endwidth;
static float endheight;
static float starttime;
static float endtime;

static void
draw_keyframe (Texture2D texture, float t)
{
  if (t >= starttime && t < endtime)
    {
      float normt = (t - starttime) / (endtime - starttime);
      DELME ("%f", normt);
      Vector2 origin;
      Rectangle srcrect{ 0, 0, bg5_texture.width, bg5_texture.height };
      Rectangle destrect;
      origin.x = flerpf (startwidth / 2.f, endwidth / 2.f, normt);
      origin.y = flerpf (startheight / 2.f, endheight / 2.f, normt);
      destrect.x = flerpf (startxx, endxx, normt) + origin.x;
      destrect.y = flerpf (startyy, endyy, normt) + origin.y;
      destrect.width = flerpf (startwidth, endwidth, normt);
      destrect.height = flerpf (startheight, endheight, normt);

      DrawTexturePro (bg5_texture,
                      srcrect,
                      destrect,
                      origin,
                      0.f, WHITE);
    }
}

static void
shift ()
{
  startxx = endxx;
  startyy = endyy;
  startwidth = endwidth;
  startheight = endheight;
  starttime = endtime;
}

static void
bg51 (float t)
{
  if (sit == SITDRAW)
    {
      endxx = 0;
      endyy = 0;
      endwidth = 640;
      endheight = 400;
      endtime = 0.f;
      shift ();

      endxx = 320;
      endyy = 200;
      endwidth = 320;
      endheight = 200;
      endtime = 3.f;
      draw_keyframe (bg5_texture, t);
      shift ();

      endxx = 0;
      endyy = 0;
      endwidth = 640;
      endheight = 400;
      endtime = 6.f;
      draw_keyframe (bg5_texture, t);
      shift ();

      endxx = 0;
      endyy = 0;
      endwidth = 640;
      endheight = 400;
      endtime = 9999999.f;
      draw_keyframe (bg5_texture, t);
      shift ();
    }
}

extern "C" void test_site (void);
void
test_site (void)
{
  static float S_timer;
  if (sit == SITINIT)
    S_timer = 0.f;
  if (sit == SITUPDATE)
    S_timer += GetFrameTime ();

  if (sit == SITDRAW)
    {
      bg51 (S_timer);
    }
}
