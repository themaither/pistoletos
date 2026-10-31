static float
moved_x (void)
{
  return (M_x - S_space.M_x);
}

static float
moved_y (void)
{
  return (M_y - S_space.M_y);
}

static float
moved_width (void)
{
  return M_width;
}

static float
moved_height (void)
{
  return M_height;
}

static void
moved_move_x (float v)
{
  S_space.M_x += v;
}

static void
moved_move_y (float v)
{
  S_space.M_y += v;
}
