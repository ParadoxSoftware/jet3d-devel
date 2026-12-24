/****************************************************************************************/
/*  GSpan.h                                                                             */
/*                                                                                      */
/*  Author: John Pollard                                                                */
/*  Description: Front to back span code                                                */
/*                                                                                      */
/*  The contents of this file are subject to the Jet3D Public License                   */
/*  Version 1.01 (the "License"); you may not use this file except in                   */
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
#ifndef GSPAN
#define GSPAN

#include <Windows.h>

// #define USE_SPANS // <> OFF!

#ifdef USE_SPANS //{

#define MAX_SPAN_LINES			1024
#define MAX_SPANS				35000

typedef struct 
{
	int32_t	x1;								// Starting x on screen
	int32_t	x2;								// Ending x on screen
} SPAN;

typedef struct _SList
{
    int32_t	Min, Max;
    uint8_t	Used;
    uint32_t	Flags;
    _SList	*Last;
    _SList	*Next;
} SLIST;

typedef struct
{
	SLIST *First;
	SLIST *Current;
} SPAN_MINMAX;

extern	SPAN	SpanLines[MAX_SPAN_LINES];

extern	SPAN_MINMAX	SMinMax[MAX_SPAN_LINES];			// Linked list of spans for each scanline...
extern	SLIST	ScanHash[MAX_SPANS];					// hash table for SList

extern	int32_t		NumWorldPixels;
extern	int32_t		NumSpans;
extern	int32_t		NumSpanPixels[MAX_SPAN_LINES];
extern	int32_t		PolysRendered;

void	DRIVERCC EdgeOutNoUV (int32_t x1, int32_t y1, int32_t x2, int32_t y2);
void	DRIVERCC AddSpanNoUV(int32_t x1, int32_t x2, int32_t y);

void	GSpan_InitStaticsAndGlobals(void);
void	ResetSList(void);
SLIST	*NewSList(void);
void	ResetSpans(int32_t Rows);

#endif // }

#endif