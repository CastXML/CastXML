struct Member
{
  bool operator==(const Member&) const = delete;
};

struct start
{
  Member m;
  bool operator==(const start&) const = default;
};
