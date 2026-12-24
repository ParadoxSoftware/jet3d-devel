/*
	@file PESearchOps.h
	@author Anthony Rufrano (paradoxnj)
	@brief File system search functions for Linux

	Software distributed under the License is distributed on an "AS IS"
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See
	the License for the specific language governing rights and limitations
	under the License.

	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef __PE_SEARCHOPS_H__
#define __PE_SEARCHOPS_H__

#ifndef _WIN32
#include <unistd.h>
#include "PECommon.h"

namespace PE {
    struct _finddata_t
    {
        char* name;
        int attrib;
        unsigned long size;
    };

    #define _A_NORMAL           0x00
    #define _A_RDONLY           0x01
    #define _A_HIDDEN           0x02
    #define _A_SYSTEM           0x04
    #define _A_ARCH             0x20
    #define _A_SUBDIR           0x10

    intptr_t _findfirst(const char* pattern, struct _finddata_t *data);
    int _findnext(intptr_t id, struct _finddata_t *data);
    int _findclose(intptr_t id);
}

#endif

#endif
