struct Left
{
  virtual Left* clone();
};
struct Right
{
  virtual Right* copy();
};
struct start
  : Left
  , Right
{
  start* clone() override;
  start* copy() override;
};
