struct Member
{
  bool operator==(Member const&) const = delete;
};

struct start
{
  Member m;
  bool operator==(start const&) const = default;
};
