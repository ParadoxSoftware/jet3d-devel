/****************************************************************************************/
/*  BASETYPE.H                                                                          */
/*                                                                                      */
/*  Author:                                                                             */
/*  Description: Basic type definitions and calling convention defines                  */
/*                                                                                      */
/*  The contents of this file are subject to the Jet3D Public License                   */
/*  Version 1.02 (the "License"); you may not use this file except in                   */
/*  compliance with the License. You may obtain a copy of the License at                */
/*  http://www.jet3d.com                                                                */
/*                                                                                      */
/*  Software distributed under the License is distributed on an "AS IS"                 */
/*  basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See                */
/*  the License for the specific language governing rights and limitations              */
/*  under the License.                                                                  */
/*                                                                                      */
/*  The Original Code is Jet3D, released December 12, 1999.                             */
/*  Copyright (C) 1996-1999 Eclipse Entertainment, L.L.C. All Rights Reserved           */
/*                                                                                      */
/****************************************************************************************/
#ifndef JE_BASETYPE_H
#define JE_BASETYPE_H
 
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <memory>
#include <map>
#include <set>
#include <algorithm>
#include <unordered_map>
#include <list>
#include <array>
#include <queue>
#include <string>
#include <vector>
#include <filesystem>
#include <optional>
#include <any>

#include <string.h>
#ifdef _WIN32
#define strncasecmp _strnicmp
#else
#include <strings.h>
#endif

#include "jeSingleton.h"
#include "jeConsoleLogger.h"
#include "jeFileLogger.h"
#include "jeTimer.h"

/*
	Some basic types defined with clear names for
	more specific data definitions
*/
 
//------------------------------ 
// function types

// Krouer - change calling convention to __stdcall
// keep __fastcall for internal call perhaps engine can increase the gain by using __inline instead
// but __inline will increase the size
#define	JETCF	__fastcall
#define	JETCC	__stdcall

// Support Linux
#ifdef WIN32
#ifdef JETENGINE_EXPORTS
#define JETAPI					_declspec(dllexport)
#else
#define JETAPI					_declspec(dllimport)
#endif
#else
#define JETAPI					extern
#endif

#define JETLINE __inline //added (cyrius)

//------------------------------

typedef int			jeBoolean;
#define JE_FALSE	((jeBoolean)0)
#define JE_TRUE		((jeBoolean)1)

//------------------------------

// typedef float float;

// typedef signed long     int32_t;
// typedef signed short    int16_t;
// typedef signed char     int8_t ;
// typedef unsigned long	uint32_t;
// typedef unsigned short	uint16_t;
// typedef unsigned char	uint8_t ;

//------------------------------

#ifndef NULL
#define NULL													nullptr
#endif

#define	JE_PI													((float)3.14159265358979323846)
#define	JE_TWOPI											((float)6.28318530717958647692)
#define	JE_HALFPI											((float)1.57079632679489661923)

#define JE_DEGS_PER_RAD								((float)0.01745329251994329576)
#define JE_RADS_PER_DEG								((float)57.2957795130823208767)

// BEGIN - 32-bit color values - paradoxnj 8/3/2005
// maps unsigned 8 bits/channel to uint32_t
#define JE_COLOR_ARGB(a,r,g,b)						((uint32_t)((((a)&0xff)<<24)|(((r)&0xff)<<16)|(((g)&0xff)<<8)|((b)&0xff)))
#define JE_COLOR_RGBA(r,g,b,a)						JE_COLOR_ARGB(a,r,g,b)
#define JE_COLOR_XRGB(r,g,b)						JE_COLOR_ARGB(0xff,r,g,b)

#define JE_COLOR_XYUV(y,u,v)						JE_COLOR_ARGB(0xff,y,u,v)
#define JE_COLOR_AYUV(a,y,u,v)						JE_COLOR_ARGB(a,y,u,v)

// maps floating point channels (0.f to 1.f range) to uint32_t
#define JE_COLOR_COLORVALUE(r,g,b,a)				JE_COLOR_RGBA((uint32_t)((r)*255.f),(uint32_t)((g)*255.f),(uint32_t)((b)*255.f),(uint32_t)((a)*255.f))

#define JE_COLOR_GETARGB(argb,a,r,g,b)				{a=((argb>>24)&0xff); r=((argb>>16)&0xff); g=((argb>>8)&0xff); b=((argb)&0xff); }

// END - 32-bit color values - paradoxnj 8/3/2005

// should probably be moved to trig module
__inline constexpr float jeFloat_DegToRad(float d) noexcept
{
	return d * JE_DEGS_PER_RAD;
}

__inline constexpr float jeFloat_RadToDeg(float r) noexcept
{
	return r * JE_RADS_PER_DEG;
}


//------------------------------
// macros on basic jet types

#define JE_ABS(x)										( (x) < 0 ? (-(x)) : (x) )
#define JE_CLAMP(x,lo,hi)								( (x) < (lo) ? (lo) : ( (x) > (hi) ? (hi) : (x) ) )
#define JE_CLAMP8(x)									JE_CLAMP(x,0,255)
#define JE_CLAMP16(x)									JE_CLAMP(x,0,65536)
#define JE_BOOLSAME(x,y)								( ( (x) && (y) ) || ( !(x) && !(y) ) )

#define JE_EPSILON										((float)0.000797f)
#define JE_FLOATS_EQUAL(x,y)							( JE_ABS((x) - (y)) < JE_EPSILON )
#define JE_FLOAT_ISZERO(x)								JE_FLOATS_EQUAL(x,0.0f)

#define JE_MIN(a,b)										((a < b) ? (a) : (b))
#define JE_MAX(a,b)										((a > b) ? (a) : (b))
#define JE_MINMAX(x,lo,hi)								( (x)<(lo)?(lo):( (x)>(hi)?(hi):(x)) )
#define JE_ISINRANGE(x,lo,hi)							( (x) >= (lo) && (x) <= (hi) )

#define JE_SQR(x)                      					((x) * (x))
#define JE_CUBE(x)										((x) * (x) * (x))

#define JE_FLOOR(v, cmp)               { \
    if (cmp.x < v.x) v.x = cmp.x; \
    if (cmp.y < v.y) v.y = cmp.y; \
    if (cmp.z < v.z) v.z = cmp.z; \
}

#define JE_CEIL(v, cmp)                { \
    if (cmp.x > v.x) v.x = cmp.x; \
    if (cmp.y > v.y) v.y = cmp.y; \
    if (cmp.z > v.z) v.z = cmp.z; \
}

#define JE_MAKE4CC(a, b, c, d)              ((uint32_t)(a) | ((uint32_t)(b) << 8) | ((uint32_t)(c) << 16) | ((uint32_t)(d) << 24))

#define JE_FLOAT_TO_INT(f)					(*((int32_t*)(&f));)

// you're right... inline funcs are more useful :^)
// static __inline constexpr float jeFloat_Sqr(float a) noexcept
// {
// 	return a * a;
// }

// static __inline constexpr float jeFloat_Cube(float a) noexcept
// {
// 	return a * a * a;
// }

//------------------------------

// CB : what does the optimizer do with inline assembly in inline functions ?
//		will it turn off all optimizations?

// static float __inline jeFloat_RoundToInt(float val) noexcept // rounds depending on how you set jeCPU_FloatControl
// {
// 	return roundf(val);
// }

// static float __inline jeFloat_Sqrt(float val) noexcept
// {
// 	return sqrtf(val);
// }

// static float __inline jeFloat_Sin(float val) noexcept
// {
// 	return sinf(val);
// }

// static float __inline jeFloat_Cos(float val) noexcept
// {
// 	return cosf(val);
// }

// static int32_t __inline constexpr jeFloat_ToInt(float f) noexcept
// {
// 	return *((int32_t*)(&f));
// }

// #pragma warning (disable:4514)	// unreferenced inline function

//------------------------------

// #ifdef __cplusplus
// class jeUnknown
// {
// public:
// 	virtual uint32_t					AddRef() = 0;
// 	virtual uint32_t					Release() = 0;
// };

#define JE_SAFE_DELETE(x)			{ if (x) delete x; x = nullptr; }
#define JE_SAFE_DELETE_ARRAY(x)		{ if (x) delete []x; x = nullptr; }
#define JE_SAFE_RELEASE(x)			{ if (x) (x)->Release(); x = nullptr; }

// #endif

#endif
