/* Declarations for object-only TinyCC builds targeting Linux musl. */
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef unsigned char uint8_t;
typedef unsigned long size_t;
#define UINT32_MAX 4294967295U
#define UINT64_MAX 18446744073709551615ULL
#define INT32_MAX 2147483647
#define FLT_RADIX 2
#define FLT_MANT_DIG 24
#define FLT_EVAL_METHOD 0
extern float sqrtf(float);
extern float fabsf(float);
extern void *memcpy(void *, const void *,size_t);
extern void *memset(void *, int,size_t);
extern int memcmp(const void *, const void *,size_t);
extern void *calloc(size_t,size_t);
extern void free(void *);
extern int snprintf(char *,size_t,const char *,...);
#define isfinite(f) ((f) <= 3.4028234663852886e38f && (f) >= -3.4028234663852886e38f)
