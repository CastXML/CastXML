namespace start {
constexpr unsigned char literal[4] = { 1, 0xff };
constexpr unsigned char resource[8] = {
#embed "Variable-initialized-bytes.txt" limit(3) prefix(0, ) suffix(, 0xff)
};
}
