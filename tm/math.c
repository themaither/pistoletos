#include <config.h>

#include "tmlib.h"

int
min (int lhs, int rhs)
{
  return lhs < rhs ? lhs : rhs;
}

int
max (int lhs, int rhs)
{
  return lhs > rhs ? lhs : rhs;
}

int
clamp (int x, int low, int high)
{
  return min (max (x, low), high);
}

double
clampf (double x, double low, double high)
{
  return min (max (x, low), high);
}

float
fclampf (float x, float low, float high)
{
  return min (max (x, low), high);
}

float
flerpf (float lhs, float rhs, float coef)
{
  return rhs * coef + lhs * (1.f - coef);
}
