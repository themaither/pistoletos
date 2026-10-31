static float
transposed_x (void)
{
  if (!S_space.M_transposed)
    return scaled_x ();
  else
    return scaled_y ();
}

static float
transposed_y (void)
{
  if (!S_space.M_transposed)
    return scaled_y ();
  else
    return scaled_x ();
}

static float
transposed_width (void)
{
  if (!S_space.M_transposed)
    return scaled_width ();
  else
    return scaled_height ();
}

static float
transposed_height (void)
{
  if (!S_space.M_transposed)
    return scaled_height ();
  else
    return scaled_width ();
}

static void
transposed_move_x (float v)
{
  if (!S_space.M_transposed)
    scaled_move_x (v);
  else
    scaled_move_y (v);
}

static void
transposed_move_y (float v)
{
  if (!S_space.M_transposed)
    scaled_move_y (v);
  else
    scaled_move_x (v);
}

static void
transposed_scale_x (float v)
{
  if (!S_space.M_transposed)
    scaled_scale_x (v);
  else
    scaled_scale_y (v);
}

static void
transposed_scale_y (float v)
{
  if (!S_space.M_transposed)
    scaled_scale_y (v);
  else
    scaled_scale_x (v);
}

static void
transposed_transpose (void)
{
  S_space.M_transposed = !S_space.M_transposed;
}
