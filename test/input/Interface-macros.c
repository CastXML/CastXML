#define ACTIVE_LIMIT 32
#define CALL(X) X + ACTIVE_LIMIT
#define EMPTY()
#define REMOVED 1
#undef REMOVED
int start(void);
#if __STDC_VERSION__ >= 199901L
#  define JOIN(first, ...) first, __VA_ARGS__
#endif
