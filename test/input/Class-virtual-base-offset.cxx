struct Virtual
{
  int v;
  virtual void f();
};
struct Left : virtual Virtual
{
  int l;
  void f() override;
};
struct Right : virtual Virtual
{
  int r;
  void f() override;
};
struct start
  : Left
  , Right
{
  int d;
  void f() override;
};
