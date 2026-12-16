namespace start {
template <class T>
struct Forward;
template <class T>
struct Empty
{
};
template <class T>
struct Later;
template <class T>
struct Later
{
};
template <class T>
struct Later;

void use(Forward<int>*, Empty<int>*, Later<int>*);
}
