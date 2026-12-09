namespace start {
struct Receiver
{
  int get(this Receiver const& self);
  static int peer(Receiver const& self);
};
}
