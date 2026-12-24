/*!
	@file jeFileSystem.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief File system

	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef __PE_FILESYSTEM_H__
#define __PE_FILESYSTEM_H__

#include "Basetype.h"
#include "jeDataStream.h"

namespace jet3d {

    class Directory;

    typedef struct FileInfo
    {
        const Directory* archive;
        std::string filename;
        std::string path;
        std::string basename;
        size_t compressedSize;
        size_t uncompressedSize;
    } FileInfo;

    typedef std::vector<FileInfo>                       FileInfoVector;
    typedef std::shared_ptr<FileInfoVector>             FileInfoVectorPtr;

    class Directory
    {
    public:
        Directory(const std::string& name, const std::string& archtype) :
            m_Name(name), m_Type(archtype), m_bReadOnly(true) {}
        virtual ~Directory() = default;
        
        const std::string& getName() const { return m_Name; }
        virtual bool isCaseSensitive() const = 0;

        virtual void load() = 0;
        virtual void unload() = 0;

        virtual bool isReadOnly() const { return m_bReadOnly; }
        virtual DataStreamPtr open(const std::string& filename, bool bReadOnly = true) const = 0;
        virtual DataStreamPtr create(const std::string& filename) { return nullptr; };
        virtual void remove(const std::string& filename) {};

        virtual StringVectorPtr list(bool bRecursive = true, bool bDirs = false) const = 0;
        virtual FileInfoVectorPtr listFileInfo(bool bRecursive = true, bool bDirs = false) const = 0;

        virtual StringVectorPtr find(const std::string& pattern, bool bRecursive = true, bool bDirs = false) const = 0;
        virtual bool exists(const std::string& filename) const = 0;
        virtual time_t getModifiedTime(const std::string& filename) const = 0;

        virtual FileInfoVectorPtr findFileInfo(const std::string& pattern, bool bRecursive = true, bool bDirs = false) const = 0;
        const std::string& getType() const { return m_Type; }

    protected:
        std::string m_Name;
        std::string m_Type;
        bool m_bReadOnly;
    };

    typedef std::map<std::string, Directory*>           DirectoryMap;
    typedef DirectoryMap::iterator                      DirectoryMapItr;

    class DirectoryFactory
    {
    public:
        virtual ~DirectoryFactory() = default;

        virtual Directory* createInstance(const std::string& name, bool readOnly) = 0;
        virtual void destroyInstance(Directory* pArch) = 0;

        virtual const std::string& getType() const = 0;
    };

    typedef std::map<std::string, DirectoryFactory*>      DirectoryFactoryMap;

    class DirectoryManager : public Singleton<DirectoryManager>
    {
    public:
        DirectoryManager();
        ~DirectoryManager();

        Directory* load(const std::string& name, const std::string& type, bool readOnly = true);
        void unload(Directory* archive);
        void unload(const std::string& filename);

        Directory* getArchive(const std::string& filename);
        DirectoryMapItr getArchiveIterator();
        void addArchiveFactory(DirectoryFactory* factory);

        inline const DirectoryFactoryMap& getArchiveFactories() const { return m_ArchiveFactories; }
        inline const DirectoryMap& getArchives() const { return m_Archives; }
        
    protected:
        DirectoryFactoryMap m_ArchiveFactories;
        DirectoryMap m_Archives;
    };
}

#endif
