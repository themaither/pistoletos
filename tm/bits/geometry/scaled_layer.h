static float
scaled_x (void)
{
  return moved_x () / S_space.M_width;
}

static float
scaled_y (void)
{
  return moved_y () / S_space.M_height;
}

static float
scaled_width (void)
{
  return M_width / S_space.M_width;
}

static float
scaled_height (void)
{
  return M_height / S_space.M_height;
}

static void
scaled_move_x (float v)
{
  moved_move_x (v * S_space.M_width);
}

static void
scaled_move_y (float v)
{
  moved_move_y (v * S_space.M_height);
}

static void
scaled_scale_x (float v)
{
  S_space.M_width *= v;
}

static void
scaled_scale_y (float v)
{
  S_space.M_height *= v;
}
