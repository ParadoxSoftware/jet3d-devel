/*!
	@file jeTimer.cpp
	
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
#include "jeTimer.h"

namespace jet3d {

    Timer::Timer() : m_bRunning(false)
    {}

    void Timer::start()
    {
        m_StartTime = std::chrono::high_resolution_clock::now();
        m_PrevTime = std::chrono::high_resolution_clock::now();

        m_bRunning = true;
    }

    void Timer::stop()
    {
        m_bRunning = false;
    }

    void Timer::reset()
    {
        start();
    }

    void Timer::update()
    {
        if (!m_bRunning)
            return;

        m_PrevTime = m_StartTime;
        m_StartTime = std::chrono::high_resolution_clock::now();
    }

    double Timer::getElapsedTimeSeconds() const
    {
        if (!m_bRunning)
            return 0.0;

        std::chrono::duration<double> elapsed = m_PrevTime - m_StartTime;

        return elapsed.count();
    }

    uint64_t Timer::getElapsedTimeMilliseconds() const
    {
        if (!m_bRunning)
            return 0;

        std::chrono::duration<uint64_t, std::milli> elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(m_PrevTime - m_StartTime);
        return elapsed.count();
    }

    uint64_t Timer::getCurrentTime() const
    {
        auto currTime = std::chrono::high_resolution_clock::now();
        auto duration = currTime.time_since_epoch();
        auto millis = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();

        return millis;
    }
}
