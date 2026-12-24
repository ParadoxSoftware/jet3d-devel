/*!
	@file jeUUID.cpp
	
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
#include "jeUUID.h"
#include <random>
#include <unordered_map>

namespace jet3d {

    static std::random_device rd;
    static std::mt19937_64 gen(rd());
    static std::uniform_int_distribution<uint64_t> dis;

    UUID::UUID() : m_UUID(dis(gen))
    {
    }

    UUID::UUID(uint64_t uuid) : m_UUID(uuid)
    {
    }
}
