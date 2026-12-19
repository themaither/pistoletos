#ifndef TMLIB_HH_INCLUDED
#define TMLIB_HH_INCLUDED

#include <array>

namespace tmlib
{

/* Generates unique numbers inside range which can then be freed and reused
   (essentially malloc and free but for integers). */
template <size_t Size> class linear_handle_allocator
{
private:
  std::array<char, Size> M_reserved{ 0 };
  int M_count = 0;

public:
  /* Generates unique number. */
  int
  open (void)
  {
    if (M_count >= Size)
      return -1;

    for (size_t i = 0; i < Size; ++i)
      if (M_reserved[i] == 0)
        {
          M_reserved[i] = 1;
          ++M_count;
          return i;
        }
    return -1;
  }

  /* Closes numbers and makes it possible to generate it again. */
  void
  close (int i)
  {
    assert (("Double close", M_reserved[i] == 1));
    M_reserved[i] = 0;
    --M_count;
  }

  /* Check if we can still generate more numbers. */
  int
  free (void) const
  {
    return M_count != Size;
  }

  static int
  max (void)
  {
    return Size;
  }
};

} // namespace tmlib

#endif /* TMLIB_HH_INCLUDED */
