namespace start {
consteval int immediate()
{
  return 1;
}
constexpr int constant()
{
  return 1;
}

template <class T>
consteval T immediate_template(T val)
{
  return val;
}
template <class T>
constexpr T constant_template(T val)
{
  return val;
}
}
