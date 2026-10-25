#include <config.h>

#include "session.hpp"

#include <ui8_II.hpp>
#include <raylib.h>
#include <math.h>
#include <progmsg.h>
#include <vector>
#include <algorithm>
#include <clibus.h>
#include <dlf.h>
#include <string.h>

static float S_horizontal = 0;
static float S_vertical = 0;

static int S_grounded = 0;
static int S_drag = 0;

struct player
{
  float M_x = 100;
  float M_y = 0;

  float M_dx = 0;
  float M_dy = 0;

  float M_sx = 0;
  float M_sy = 0;

   /* TODO: what are those for */
  float M_width = 20;
  float M_height = 20;

  float M_speed = 130;

};

static player S_player;

struct wall
{
  float M_x = 0;
  float M_y = 0;
  float M_width = 0;
  float M_height = 0;
  Color M_color = BLACK;
  int M_slippery = 0;
  /* hit: () => { ... } */
  /* id: object.data (int?) */
  /* action: () => { ... } */
};

static std::vector<wall> S_walls;

struct bullet
{
  float M_x = 0;
  float M_y = 0;
  float M_sx = 0;
};

static std::vector<bullet> S_bullets;

static void
cli ()
{
  const char *field;

  static float x;
  static float y;
  static float width;
  static float height;

  field = dlgets ();
  if (!field)
    {
      dlf_errorf ("Expected more fields");
      return;
    }
  else if (strcmp (field, "x") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &x) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      return;
    }
  else if (strcmp (field, "y") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &y) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      return;
    }
  else if (strcmp (field, "width") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &width) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      return;
    }
  else if (strcmp (field, "height") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &height) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      return;
    }
  else if (strcmp (field, "mkrectangle") == 0)
    {
      S_walls.push_back({
        M_x: x,
        M_y: y,
        M_width: width,
        M_height: height,
      });
      return;
    }
  else
    {
      dlf_errorf ("Unrecognized level directive '%s'", field);
      return;
    }
}

session::session ()
{
  clibus_doc ("   Operate on current level");
  clibus_usage ("level [COMMAND]...");
  clibus_push ("level", cli);

  S_walls.push_back({
    M_x: 100,
    M_y: 200,
    M_width: 200,
    M_height: 50,
  });

  S_walls.push_back({
    M_x: 400,
    M_y: 0,
    M_width: 200,
    M_height: 50,
  });

  S_walls.push_back({
    M_x: 0,
    M_y: 100,
    M_width: 50,
    M_height: 50,
  });
}

void
session::draw (int x, int y, int width, int height)
{
  ClearBackground (SKYBLUE);

  DrawRectangle (S_player.M_x - 10,
                 S_player.M_y - 10, 20, 20, RED);
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      /* self.dctx.fillStyle = wall.color; */
      DrawRectangle (S_walls[i].M_x - S_walls[i].M_width / 2.f,
                     S_walls[i].M_y - S_walls[i].M_height / 2.f,
                     S_walls[i].M_width, S_walls[i].M_height, S_walls[i].M_color);
    }

  for (size_t i = 0; i < S_bullets.size (); ++i)
    {
      DrawRectangle (S_bullets[i].M_x - 2.5f,
                     S_bullets[i].M_y - 2.5f,
                     5.f, 5.f, YELLOW);
    }
}

/* x --- Position of dynamic point;
   dx --- Difference between current position and position in next frame of
      dynamic point;
   xbar --- Position of static point.

   Returns modified 'dx', which ensures that 'x' does not move
   through 'xbar'. */
static float
collision (float x, float dx, float xbar, int side)
{
  if (x == xbar && dx > 0 && side > 0)
    return dx;

  if (x == xbar && dx < 0 && side < 0)
    return dx;

  if (x <= xbar && xbar < (x + dx))
    {
      return xbar - x;
    }

  if (x >= xbar && xbar > (x + dx))
    {
      return xbar - x;
    }

  return dx;
}

/* Collision of point (x, y) with line (xbar, y_lo), (xbar, y_hi) */
static float
collision_surface (float x, float dx, float xbar, int side,
                   float y, float y_hi, float y_lo)
{
  if (y > y_hi)
    return dx;

  if (y < y_lo)
    return dx;

  return collision (x, dx, xbar, side);
}

static float
collision_2rects (float dyn_x, float dyn_y, float dyn_width, float dyn_height,
                  float sta_x, float sta_y, float sta_width, float sta_height,
                  float dx)
{
  dx = collision_surface (dyn_x + dyn_width / 2,
                          dx,
                          sta_x - sta_width / 2,
                          -1,
                          dyn_y + dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x + dyn_width / 2,
                          dx,
                          sta_x - sta_width / 2,
                          -1,
                          dyn_y - dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x - dyn_width / 2,
                          dx,
                          sta_x + sta_width / 2,
                          1,
                          dyn_y + dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x - dyn_width / 2,
                          dx,
                          sta_x + sta_width / 2,
                          1,
                          dyn_y - dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  return dx;
}

void
session::update (int x, int y, int width, int height)
{
  S_vertical = 0;
  S_horizontal = 0;

  if (IsKeyDown (KEY_W))
    S_vertical = -1;
  if (IsKeyDown (KEY_S))
    S_vertical = 1;
  if (IsKeyDown (KEY_A))
    S_horizontal = -1;
  if (IsKeyDown (KEY_D))
    S_horizontal = 1;

  if (IsKeyPressed (KEY_SPACE))
    {
      if (S_grounded)
        {
          S_player.M_sy = -350.f;
          S_grounded = 0;
        }
    }

  S_player.M_dx = S_horizontal * S_player.M_speed * GetFrameTime ();
  S_player.M_dy = 0;

  if (IsKeyPressed (KEY_KP_ADD) || IsKeyPressed (KEY_BACKSLASH)
        || IsKeyPressed (KEY_E) || IsKeyPressed (KEY_ENTER))
    {
      if (S_horizontal != 0)
      {
        bullet b;

        b.M_x = S_player.M_x;
        b.M_y = S_player.M_y;
        b.M_sx = S_horizontal;

        S_bullets.push_back (b);
      }
    }

  S_grounded = 0;
  S_drag = 0;

  /* Checking if player is on the ground.  This is done by checking if any wall
     and area under player collides. */
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      Rectangle surf;
      Rectangle wall;

      surf.x = S_player.M_x - S_player.M_width / 2;
      surf.y = S_player.M_y + S_player.M_height;
      surf.width = S_player.M_width;
      surf.height = 4;

      wall.x = S_walls[i].M_x - S_walls[i].M_width / 2;
      wall.y = S_walls[i].M_y - S_walls[i].M_height / 2;
      wall.width = S_walls[i].M_width;
      wall.height = S_walls[i].M_height;

      if (CheckCollisionRecs (surf, wall))
        {
          if (!S_walls[i].M_slippery)
            S_drag = 1;
          S_grounded = true;
          break;
        }
    }

  if (S_grounded && S_drag)
    {
      S_player.M_sx /= powf (500000, GetFrameTime ());
    }

  for (size_t i = 0; i < S_bullets.size (); ++i)
    {
      S_bullets[i].M_x += S_bullets[i].M_sx * 500 * GetFrameTime ();

      int hit = 0;

      /* This loop performed quite well even in JS, so i don't care
         about it having O(n^2) time complexity or something. */
      for (size_t j = 0; j < S_walls.size (); ++j)
        {
          Vector2 bullet;
          Rectangle wall;
          bullet.x = S_bullets[i].M_x;
          bullet.y = S_bullets[i].M_y;

          wall.x = S_walls[j].M_x - S_walls[j].M_width / 2;
          wall.y = S_walls[j].M_y - S_walls[j].M_height / 2;
          wall.width = S_walls[j].M_width;
          wall.height = S_walls[j].M_height;

          if (CheckCollisionPointRec (bullet, wall))
            {
              if (!hit)
                {
                  /* Weird calculations for bullet jumping */
                  float x = S_player.M_x - S_bullets[i].M_x;
                  float y = S_player.M_y - S_bullets[i].M_y;
                  float distsqr = x * x + y * y;
                  float norm = (2750.f / (1.f + distsqr)) / 10.f;

                  if (x * x + y * y <= 2750.f)
                    {
                      if (S_bullets[i].M_x < S_player.M_x)
                        {
                          S_player.M_sx += 220.f * norm;
                        }
                      else if (S_bullets[i].M_x > S_player.M_x)
                        {
                          S_player.M_sx += -220.f * norm;
                        }
                    }
                  hit = 1;
                }

              std::iter_swap (S_bullets.begin () + i, S_bullets.end () - 1);
              S_bullets.resize (S_bullets.size () - 1);
            }
        }
    }

  /* Gravity. */
  S_player.M_sy += 600.f * GetFrameTime ();

  /* Applying speed */
  S_player.M_dx += S_player.M_sx * GetFrameTime ();

  S_player.M_dy += S_player.M_sy * GetFrameTime ();

  /* Checking if player and wall will intersect on the next frame.  This is
     the easiest collision system that i know, and also the jankiest. */
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      S_player.M_dx = collision_2rects (S_player.M_x, S_player.M_y,
                                        S_player.M_width, S_player.M_height,
                                        S_walls[i].M_x, S_walls[i].M_y,
                                        S_walls[i].M_width, S_walls[i].M_height,
                                        S_player.M_dx);

      S_player.M_dy = collision_2rects (S_player.M_y, S_player.M_x,
                                        S_player.M_height, S_player.M_width,
                                        S_walls[i].M_y, S_walls[i].M_x,
                                        S_walls[i].M_height, S_walls[i].M_width,
                                        S_player.M_dy);
    }

  S_player.M_x += S_player.M_dx;
  S_player.M_dx = 0;

  S_player.M_y += S_player.M_dy;
  S_player.M_dy = 0;
}

void
session::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}
