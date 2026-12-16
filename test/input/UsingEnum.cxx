enum class Left
{
  item = 1
};
enum class Right
{
  item = 2
};
namespace start {
using enum Left;
class Port
{
  using enum Right;
};
}
