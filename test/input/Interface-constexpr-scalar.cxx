namespace start {
constexpr int compute()
{
  return -32;
}
constexpr int width = compute();
constexpr bool enabled = width < 0;
enum class Code : unsigned long long
{
  Value = 18446744073709551615ULL
};
constexpr Code code = Code::Value;
int changing = 3;
}
