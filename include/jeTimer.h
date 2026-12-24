/*!
	@file jeTimer.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief Class for keeping time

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
#ifndef __JE_TIMER_H__
#define __JE_TIMER_H__

#include <chrono>
#include "Basetype.h"

namespace jet3d {
    class Timer : public Singleton<Timer>
    {
    public:
        Timer();
        ~Timer() = default;

    protected:
        bool m_bRunning;
        std::chrono::time_point<std::chrono::high_resolution_clock> m_StartTime;
        std::chrono::time_point<std::chrono::high_resolution_clock> m_PrevTime;

    public:
        void start();
        void stop();
        void reset();
        void update();

        bool isRunning() const { return m_bRunning; }
        
        double getElapsedTimeSeconds() const;
        uint64_t getElapsedTimeMilliseconds() const;
        uint64_t getCurrentTime() const;
    };
}
#endif
