/*!
	@file jeConsoleLogger.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief Console logger class header

	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef JE_CONSOLE_LOGGER_H
#define JE_CONSOLE_LOGGER_H

#include <fstream>
#include <memory>
#include "jeLogger.h"

namespace jet3d
{
	class ConsoleLogger;
	typedef std::shared_ptr<ConsoleLogger>			ConsoleLoggerPtr;

	class ConsoleLogger : public Logger
	{
	private:
		
	protected:
		bool openLog() override
		{
			_logOpen = true;
			return(true);
		}

		bool flushLog() override
		{
			return(true);
		}

		bool closeLog() override
		{
			_logOpen = false;
			return(true);
		}


		void _logMessage(const LogThreshold& level, const std::string& message) override
		{
			std::string logLevelName(getLogLevelName(level));
			std::string curTimeStamp(getTimeStamp());

			std::cout << logLevelName << "\t" << curTimeStamp.substr(0, curTimeStamp.length()-2)  << "\t" << message << std::endl;
		}

		ConsoleLogger() {};
		ConsoleLogger(const ConsoleLogger&) = delete;
		ConsoleLogger(ConsoleLogger&&) = delete;
		ConsoleLogger& operator=(const ConsoleLogger&) = delete;
		ConsoleLogger& operator=(ConsoleLogger&&) = delete;

	public:
		ConsoleLogger(const std::string& name, unsigned short threshold) : 
			Logger(name, threshold)
		{
			_logMessage(LogInfo, "Logging started");
			openLog();
		}

		~ConsoleLogger()
		{
			_logMessage(LogInfo, "Logging ended");
			closeLog();
		}

		static ConsoleLoggerPtr create(const std::string& name, unsigned short threshold)
		{
			return std::make_shared<ConsoleLogger>(name, threshold);
		}
	};	
}

#endif //PDX_CONSOLE_LOGGER_H
