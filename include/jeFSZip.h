/*
	@file PEFSZip.h
	@author Anthony Rufrano (paradoxnj)
	@brief Zip File system

	Software distributed under the License is distributed on an "AS IS"
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See
	the License for the specific language governing rights and limitations
	under the License.

	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef __PE_FSZIP_H__
#define __PE_FSZIP_H__

#include "PECommon.h"
#include "PEFileSystem.h"

namespace PE {

    class FSZipArchiveFactory : public ArchiveFactory
    {
    public:
        const std::string& getType() const override { static std::string type = "Zip"; return type; }

        Archive* createInstance(const std::string& name, bool readOnly = true) override;
        void destroyInstance(Archive* pArch) { PE_SAFE_DELETE(pArch); }
    };
}

#endif
