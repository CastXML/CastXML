template <class T>
struct Box
{
  T value;
  Box(int n)
    : value(n)
  {
  }
};

Box(int) -> Box<int>;
Box(char) -> Box<long>;

auto first()
{
  return Box(1);
}
auto equivalent()
{
  return Box{ 1 };
}
auto second()
{
  return Box('x');
}
