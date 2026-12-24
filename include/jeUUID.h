/*!
	@file jeUUID.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief UUID class to give IDs to objects

	@par License
	The contents of this file are subject to the Jet3D Public License       
	Version 1.02 (the "License"); you may not use this file except in         
	compliance with the License. You may obtain a copy of the License at       
	http://www.jet3d.com                                                        
                                                                             
	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Jet3D, released December 12, 1999.                            
	Copyright (C) 1996-1999 Eclipse Entertainment, L.L.C. All Rights Reserved           
*/
#ifndef __JE_UUID_H__
#define __JE_UUID_H__

#include <cstdint>

namespace jet3d {

    class UUID
    {
    public:
        UUID();
        UUID(uint64_t uuid);
        UUID(const UUID&) = default;

        operator uint64_t() const { return m_UUID; }

    private:
        uint64_t m_UUID;
    };
}

namespace std {
    template<typename T> struct hash;

    template<>
    struct hash<jet3d::UUID>
    {
        size_t operator()(const jet3d::UUID& uuid) const
        {
            return (uint64_t)uuid;
        }
    };
}

#endif
