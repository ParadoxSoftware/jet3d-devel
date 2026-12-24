/*!
	@file jeLogger.h
	
	@author Gerald LePage (darkriftx)
	@brief Abstract logger class header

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
#ifndef JE_LOGGER_H
#define JE_LOGGER_H

#include <iostream>
#include <sstream>
#include <ctime>

namespace jet3d
{

	typedef enum _LogThreshold : uint16_t
	{
		LogFatal = 0x0001,
		LogError = 0x0002,
		LogWarn  = 0x0004,
		LogInfo  = 0x0008,
		LogDebug = 0x0010,
	} LogThreshold;

	//Abstract base logging class
	class Logger
	{
	protected:
		Logger() {}
		Logger(const Logger& rhs) = delete;
		Logger(Logger&&) = delete;
		Logger& operator=(const Logger& rhs) = delete;
		Logger& operator=(Logger&&) = delete;

	protected:
		std::string _name;
		unsigned short _logThreshold;
		bool _logOpen;

	protected:
		virtual bool openLog()=0;
		virtual bool flushLog()=0;
		virtual bool closeLog()=0;
		virtual void _logMessage(const LogThreshold& level, const std::string& message)=0;

		bool isLogOpen() const noexcept
		{
			return(_logOpen);
		}
		const char* getLogLevelName(const LogThreshold& level) const noexcept
		{
			switch(level)
			{
			case LogFatal : return("FATAL");
			case LogError : return("ERROR");
			case LogWarn  : return("WARN");
			case LogInfo  : return("INFO");
			case LogDebug : return("DEBUG");
			default: return("????");
			}
		}

		const char* getTimeStamp() const noexcept
		{
			#ifdef _WIN32
			const time_t curTime = time(NULL);
			std::string o;
			char buf[64];
			ctime_s(buf, sizeof(buf), &curTime);
			o = buf;
			#else
			auto now = std::chrono::system_clock::now();
			std::time_t curTime = std::chrono::system_clock::to_time_t(now);
			std::string o = std::ctime(&curTime);
			#endif

			return o;
		}

	public:
		Logger(const std::string& name,
			     unsigned short logThreshold) :
			_name(name),
			_logThreshold(logThreshold),
			_logOpen(false)
		{
		}

		~Logger() {};
		
		void setLevelOn(const LogThreshold& level) noexcept
		{
			//Set the level on using the OR bitwise operator
			_logThreshold |= static_cast<unsigned short>(level);
		}

		void setLevelOff(const LogThreshold& level) noexcept
		{
			//Turn the level off using the exclusive OR bitwise operator
			//which sets to zero in the resultant operand any bit that was
			//set to one in both operands of the operation
			_logThreshold ^= static_cast<unsigned short>(level);
		}

		bool isLevelOn(const LogThreshold& level) const noexcept
		{
			return( (static_cast<unsigned short>(level) & _logThreshold) != 0 );
		}

		void logMessage(const LogThreshold& level, const std::string& message)
		{
			if (isLevelOn(level) && isLogOpen())
			{
				_logMessage(level, message);
			}
		}

		void logMessage(const LogThreshold& level, const char* message)
		{
			if (isLevelOn(level) && isLogOpen())
			{
				_logMessage(level, std::string(message));
			}
		}

		void logMessage(const LogThreshold& level, const std::ostringstream& oStr)
		{
			if (isLevelOn(level) && isLogOpen())
			{
				_logMessage(level, oStr.str());
			}
		}
	};

}


#endif //JE_LOGGER_H