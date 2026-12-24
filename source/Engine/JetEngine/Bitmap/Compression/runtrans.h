/****************************************************************************************/
/*  RUNTRANS.H                                                                          */
/*                                                                                      */
/*  Author:                                                                             */
/*  Description:                                                                        */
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
#ifndef CRB_RUN_TRANSFORM_H
#define CRB_RUN_TRANSFORM_H

/** RunPack does a full arith on the runlengths ; it creates a literal array
*	with no run-flags in it; this is optimal for post-coding of the literals
*  RunPack : Array[ArrayLen] -> Literals[NumLiterals] + PackedRuns[NumRuns,PackedLen]
* UnRunpack: Literals + PackedRuns -> Array[ArrayLen]
*
******/

extern jeBoolean RunPack(uint8_t *Array,uint32_t ArrayLen,uint8_t * Literals,
  uint32_t * NumLiteralsPtr,uint8_t * PackedRunArray,uint32_t * NumRunsPtr,
  uint32_t * RunPackedLenPtr);

extern jeBoolean UnRunPack(uint8_t *Array,uint32_t ArrayLen,uint8_t * Literals,
  uint8_t * PackedRunArray);

/**
* 
* runTransform is a uint8_t <-> uint8_t reversible transform
*
* both return the len of the comp array
*
*****/

extern int doRunTransform(uint8_t *raw,int rawLen,uint8_t *comp);
extern int unRunTransform(uint8_t *raw,int rawLen,uint8_t *comp);

#endif

