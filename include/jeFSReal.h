/*!
	@file jeFSReal.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief OS File system

	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef __JE_FSREAL_H__
#define __JE_FSREAL_H__

#include "Basetype.h"
#include "jeFileSystem.h"

namespace jet3d {
	DataStreamPtr _openFileStream(const std::string& full_path, std::ios::openmode mode, const std::string& name = "");
    
    class FSRealArchiveFactory : public ArchiveFactory
    {
    public:
        const std::string& getType() const override { static std::string type = "Real"; return type; }

        Archive* createInstance(const std::string& name, bool readOnly) override;
        void destroyInstance(Archive* pArch) { PE_SAFE_DELETE(pArch); }
    };
}

#endif
