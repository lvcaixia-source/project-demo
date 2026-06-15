#ifndef _XH_PLATFORM_H_
#define _XH_PLATFORM_H_

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#if defined(_WIN32) || defined(WIN32)
	
#define app_main main
#include <stdint.h>
#include <Windows.h>
#include <assert.h>

#define ASSERT(a) assert(a)

#define XWIN32
#ifdef _DEBUG
#define XDEBUG
#endif

#elif defined(FREERTOS)

typedef char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

#define XFREERTOS

#define ASSERT(a)

#else

/* 其他系统头文件 */
#include <stdin.h>
/* 基本数据类型声明，需要定义以下类型 */
/*
typedef char				int8_t;
typedef unsigned char		uint8_t;
typedef short				int16_t;
typedef unsigned short		uint16_t;
typedef int					int32_t;
typedef unsigned int		uint32_t;
typedef float				float32_t;
typedef int32_t				bool32_t;
typedef uint32_t			size_t
*/

#define ASSERT(a)
	
#endif

/* 基本数据类型声明 */
typedef float				float32_t;
typedef double				float64_t;
typedef int32_t				bool32_t;
typedef int32_t				bool_t;
typedef int32_t				result_t;
typedef void*				handle_t;

typedef int32_t				ai_t;
typedef uint8_t				bi_t;
typedef uint8_t				bo_t;

#ifndef numof
#define numof(a) (sizeof(a)/sizeof(*(a)))
#endif

#ifndef MEMCPY
#define MEMCPY(dst, src, len) memcpy((dst), (src), (len))
#endif

#ifndef MEMSET
#define MEMSET(dst, val, len) memset((dst), (val), (len))
#endif

#ifndef STRLEN
#define STRLEN(str) strlen(str)
#endif
#ifndef STRNCMP
#define STRNCMP(s1, s2, len) strncmp((s1), (s2), (len))
#endif
#ifndef STR2INT
#define STR2INT(str) atoi(str)
#endif
#ifndef STR2UINT
#define STR2UINT(str) strtoul((str), NULL, 10)
#endif
#ifndef STR2FLOAT
#define STR2FLOAT(str) strtof((str), NULL)
#endif
#ifndef STR2DOUBLE
#define STR2DOUBLE(str) strtod((str), NULL)
#endif

#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void*)0)
#endif
#endif

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

#ifndef PI
#define PI 3.14159265f
#endif

#ifndef SQRT2
#define SQRT2 1.41421356f
#endif

#ifndef SQRT3
#define SQRT3 1.73205081f
#endif

#ifndef MEMBER_OFFSET
#define MEMBER_OFFSET(T, member) ((uint32_t)(&(((T*)0)->member)))
#endif

/* 无符号整形减法 */
#ifndef SUB_UINT32
#define SUB_UINT32(a, b) ((uint32_t)(a) - (uint32_t)(b))
#define SUB_UINT16(a, b) ((uint16_t)(a) - (uint16_t)(b))
#define SUB_UINT8(a, b) ((uint8_t)(a) - (uint8_t)(b))
#endif

#ifndef GET_UINT32_LE
#define GET_UINT32_LE(p) ((uint32_t)(((const uint8_t*)(p))[0]) | (((uint32_t)((const uint8_t*)(p))[1]) << 8) | (((uint32_t)((const uint8_t*)(p))[2]) << 16) | (((uint32_t)((const uint8_t*)(p))[3]) << 24))
#define GET_UINT24_LE(p) ((uint32_t)(((const uint8_t*)(p))[0]) | (((uint32_t)((const uint8_t*)(p))[1]) << 8) | (((uint32_t)((const uint8_t*)(p))[2]) << 16))
#define GET_UINT16_LE(p) ((uint16_t)(((const uint8_t*)(p))[0]) | (((uint16_t)((const uint8_t*)(p))[1]) << 8))
#endif

#ifndef GET_UINT32_BE
#define GET_UINT32_BE(p) ((uint32_t)(((const uint8_t*)(p))[3]) | (((uint32_t)((const uint8_t*)(p))[2]) << 8) | (((uint32_t)((const uint8_t*)(p))[1]) << 16) | (((uint32_t)((const uint8_t*)(p))[0]) << 24))
#define GET_UINT24_BE(p) ((uint32_t)(((const uint8_t*)(p))[2]) | (((uint32_t)((const uint8_t*)(p))[1]) << 8) | (((uint32_t)((const uint8_t*)(p))[0]) << 16))
#define GET_UINT16_BE(p) ((uint16_t)(((const uint8_t*)(p))[1]) | (((uint16_t)((const uint8_t*)(p))[0]) << 8))
#endif

#ifndef SET_UINT32_LE
#define SET_UINT32_LE(p, v) do{((uint8_t*)(p))[0] = (uint8_t)(v); ((uint8_t*)(p))[1] = (uint8_t)((v) >> 8); ((uint8_t*)(p))[2] = (uint8_t)((v) >> 16); ((uint8_t*)(p))[3] = (uint8_t)((v) >> 24); }while(0)
#define SET_UINT24_LE(p, v) do{((uint8_t*)(p))[0] = (uint8_t)(v); ((uint8_t*)(p))[1] = (uint8_t)((v) >> 8); ((uint8_t*)(p))[2] = (uint8_t)((v) >> 16); }while(0)
#define SET_UINT16_LE(p, v) do{((uint8_t*)(p))[0] = (uint8_t)(v); ((uint8_t*)(p))[1] = (uint8_t)((v) >> 8);} while(0)
#endif

#ifndef SET_UINT32_BE
#define SET_UINT32_BE(p, v) do{((uint8_t*)(p))[3] = (uint8_t)(v); ((uint8_t*)(p))[2] = (uint8_t)((v) >> 8); ((uint8_t*)(p))[1] = (uint8_t)((v) >> 16); ((uint8_t*)(p))[0] = (uint8_t)((v) >> 24); }while(0)
#define SET_UINT24_BE(p, v) do{((uint8_t*)(p))[2] = (uint8_t)(v); ((uint8_t*)(p))[1] = (uint8_t)((v) >> 8); ((uint8_t*)(p))[0] = (uint8_t)((v) >> 16); }while(0)
#define SET_UINT16_BE(p, v) do{((uint8_t*)(p))[1] = (uint8_t)(v); ((uint8_t*)(p))[0] = (uint8_t)((v) >> 8);} while(0)
#endif


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* _XH_PLATFORM_H_ */
