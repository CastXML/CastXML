namespace start {
struct Indirect
{
  int value;
  ~Indirect() {}
};
struct [[clang::trivial_abi]] RegisterEligible
{
  int value;
  ~RegisterEligible() {}
};
struct Forward;
}
