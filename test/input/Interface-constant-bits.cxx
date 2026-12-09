namespace start {
constexpr float negative_zero = -0.0f;
constexpr float positive_zero = 0.0f;
constexpr double rounded = 0.1;
constexpr double equivalent = 1.0 / 10.0;
constexpr char message[6] = "A\0\377B";
char mutable_text[] = "A\0B";

template <class T> constexpr double amount = 0.5;
template <> constexpr double amount<int> = 0.25;
template <class T> constexpr double dependent = sizeof(T);
template <class T> constexpr char label[5] = "X\0Y";
}
