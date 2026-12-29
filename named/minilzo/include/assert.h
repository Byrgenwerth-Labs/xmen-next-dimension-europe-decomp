/* Our minimal EE header for the miniLZO release build with fm.py. */
#ifdef NDEBUG
# define assert(expr) ((void)0)
#else
extern "C" void __assert(const char *, int, const char *);
# define assert(expr) ((expr) ? (void)0 : __assert(__FILE__, __LINE__, #expr))
#endif
