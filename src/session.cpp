#include <config.h>

#include "session.hpp"

#include <ui8_II.hpp>
#include <raylib.h>
#include <progmsg.h>
#include <vector>

static float S_horizontal = 0;
static float S_vertical = 0;

static int S_grounded = 0;

struct player
{
  float M_x = 0;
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
  float M_x;
  float M_y;
  float M_width;
  float M_height;
  /* color: object.color */
  /* slippery: true */
  /* hit: () => { ... } */
  /* id: object.data (int?) */
  /* action: () => { ... } */
};

static std::vector<wall> S_walls;

session::session ()
{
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
                     S_walls[i].M_width, S_walls[i].M_height, BLACK);
    }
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

  if (IsKeyDown (KEY_SPACE))
    {
      if (S_grounded)
        {
          S_player.M_sy = -350.f;
          S_grounded = 0;
        }
    }

  S_grounded = 0; /* TODO: be carefull with that. */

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
          /* TODO: drag */
          S_grounded = true;
          break;
        }
    }

  S_player.M_dx = S_horizontal * S_player.M_speed * GetFrameTime ();
  S_player.M_dy = 0;

  /* Gravity. */
  S_player.M_sy += 600.f * GetFrameTime ();

  /* Applying speed */
  S_player.M_dx += S_player.M_sx * GetFrameTime ();

  S_player.M_dy += S_player.M_sy * GetFrameTime ();

  /* Checking if player and wall will intersect on the next frame.  This is
     the easiest collision system that i know, and also the jankiest. */
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      Rectangle player;
      Rectangle wall;

      player.x = S_player.M_x - S_player.M_width / 2;
      player.y = S_player.M_y - S_player.M_height / 2;
      player.width = S_player.M_width;
      player.height = S_player.M_height;

      wall.x = S_walls[i].M_x - S_walls[i].M_width / 2;
      wall.y = S_walls[i].M_y - S_walls[i].M_height / 2;
      wall.width = S_walls[i].M_width;
      wall.height = S_walls[i].M_height;

      player.x += S_player.M_dx;
      if (CheckCollisionRecs (player, wall))
        {
          S_player.M_dx = 0;
          S_player.M_sx /= 2.f;
        }
      player.x -= S_player.M_dx;

      player.y += S_player.M_dy;
      if (CheckCollisionRecs (player, wall))
        {
          S_player.M_dy = 0;
          S_player.M_sy /= 2.f;
        }
      player.y -= S_player.M_dy;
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
