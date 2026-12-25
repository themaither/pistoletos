#include <config.h>

#include "level.hh"

#include <raylib.h>
#include <string.h>
#include <tmlib.h>
#include <vector>
#include <string>
#include <session.h>
#include <assert.h>

level_t level;
int level_nodefering = 0;

enum
{
  LEFT = 1,
  RIGHT = 2,
  TOP = 4,
  BOTTOM = 8
};

struct command
{
  std::string M_determ; // TODO: enum
  float M_number;
  int M_integer;
  std::string M_string;
};
std::vector<command> M_commands;

extern "C" void
level_x (float number)
{
  if (level_nodefering)
    return session_x (number);
  M_commands.push_back ({
    .M_determ = "x",
    .M_number = number
  });
}

extern "C" void
level_y (float number)
{
  if (level_nodefering)
    return session_y (number);
  M_commands.push_back ({
    .M_determ = "y",
    .M_number = number
  });
}

extern "C" void
level_width (float number)
{
  if (level_nodefering)
    return session_width (number);
  M_commands.push_back ({
    .M_determ = "width",
    .M_number = number
  });
}

extern "C" void
level_height (float number)
{
  if (level_nodefering)
    return session_height (number);
  M_commands.push_back ({
    .M_determ = "height",
    .M_number = number
  });
}

extern "C" void
level_id (int number)
{
  if (level_nodefering)
    return session_id (number);
  M_commands.push_back ({
    .M_determ = "id",
    .M_integer = number
  });
}

extern "C" int
level_tag (const char *field)
{
  if (level_nodefering)
    return session_tag (field);
  M_commands.push_back ({
    .M_determ = "tag",
    .M_string = field
  });
  return 1;
}

extern "C" void
level_mkrectangle (void)
{
  if (level_nodefering)
    return session_mkrectangle ();
  M_commands.push_back ({
    .M_determ = "mkrectangle"
  });
}

static void
run_command (auto &&cmd)
{
  if (cmd.M_determ == "x")
    return session_x (cmd.M_number);

  if (cmd.M_determ == "y")
    return session_y (cmd.M_number);

  if (cmd.M_determ == "width")
    return session_width (cmd.M_number);

  if (cmd.M_determ == "height")
    return session_height (cmd.M_number);

  if (cmd.M_determ == "tag")
    return void (session_tag (cmd.M_string.c_str ())); // TODO: runaway error :O

  if (cmd.M_determ == "id")
    return session_id (cmd.M_integer);

  if (cmd.M_determ == "mkrectangle")
    return session_mkrectangle ();

  assert (("You are cooked", 0));
}

extern "C" void
level2session (void)
{
  for (auto &&cmd : M_commands)
    {
      run_command (cmd);
    }
}

extern "C" void
level_reset (void)
{
  M_commands.clear ();
}
