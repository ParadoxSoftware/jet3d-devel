/****************************************************************************************/
/*  CRC32.H                                                                             */
/*                                                                                      */
/*  Author: Charles Bloom                                                               */
/*  Description: CRC construction module                                                */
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
#ifndef JE_CRC32_H
#define JE_CRC32_H

#include "BaseType.h"

extern uint32_t CRC32_Array(const uint8_t * buf,uint32_t buflen);

extern uint32_t CRC32_Start(void);
extern uint32_t CRC32_Finish(uint32_t crc);

extern uint32_t CRC32_AddByte(uint32_t crc,uint8_t b);
extern uint32_t CRC32_AddWord(uint32_t crc,uint16_t w);
extern uint32_t CRC32_AddLong(uint32_t crc,uint32_t w);

#endif /* CRB_CRC32 */
