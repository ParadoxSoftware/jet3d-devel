#ifndef _WIN32
#include <sys/param.h>
#else
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#define MAXPATHLEN MAX_PATH
#if !defined(NOMINMAX) && defined(_MSC_VER)
#define NOMINMAX
#endif
#include <direct.h>
#include <io.h>
#endif

#include <sys/stat.h>
#include "PEFSReal.h"
#include "PESearchOps.h"
#include "PEApp.h"
#include "PEFileSystem.h"

static bool is_reserved_dir(const char* fn)
{
    return (fn[0] == '.' && (fn[1] == 0 || (fn[1] =='.' && fn[2] == 0)));
}

static bool is_absolute_path(const char* path)
{
    return path[0] == '/' || path[0] == '\\';
}

static std::string concatenate_path(const std::string& base, const std::string& name)
{
    if (base.empty() || is_absolute_path(name.c_str()))
        return name;
    else
        return base + '/' + name;
}

namespace PE {
    DataStreamPtr _openFileStream(const std::string& full_path, std::ios::openmode mode, const std::string& name)
    {
        struct stat tagStat;
        int ret = stat(full_path.c_str(), &tagStat);

        size_t st_size = ret == 0 ? tagStat.st_size : 0;

        std::istream* baseStream = nullptr;
        std::ifstream* roStream = nullptr;
        std::fstream* rwStream = nullptr;

        if (mode & std::ios::out)
        {
            rwStream = new std::fstream();
            rwStream->open(full_path.c_str(), mode);
            baseStream = rwStream;
        }
        else
        {
            roStream = new std::ifstream();
            roStream->open(full_path.c_str(), mode);
            baseStream = roStream;
        }

        if (baseStream->fail())
        {
            PE_SAFE_DELETE(roStream);
            PE_SAFE_DELETE(rwStream);
            LOG(LogFatal, "[FSRealArchive] Cannot open file: " + full_path);
            return nullptr;
        }

        FileDataStream* stream = nullptr;
        const std::string& streamname = name.empty() ? full_path : name;
        if (rwStream)
        {
            stream = new FileDataStream(streamname, rwStream, st_size);
        }
        else
        {
            stream = new FileDataStream(streamname, roStream, st_size);
        }

        return DataStreamPtr(stream);
    }

    class FSRealArchive : public Archive
    {
    protected:
        void findFiles(const std::string& pattern, bool recursive, bool dirs, StringVector* simpleList, FileInfoVector* detailList) const;

    public:
        FSRealArchive(const std::string& name, const std::string& type, bool readOnly);
        ~FSRealArchive();

        bool isCaseSensitive() const override;

        void load() override;
        void unload() override;

        DataStreamPtr open(const std::string& filename, bool bReadOnly = true) const override;
        DataStreamPtr create(const std::string& filename) override;
        void remove(const std::string& filename) override;

        StringVectorPtr list(bool recursive = true, bool dirs = false) const override;
        FileInfoVectorPtr listFileInfo(bool recursive = true, bool dirs = false) const override;

        StringVectorPtr find(const std::string& pattern , bool recursive = true, bool dirs = false) const override;
        FileInfoVectorPtr findFileInfo(const std::string& pattern, bool recursive = true, bool dirs = false) const override;

        bool exists(const std::string& filename) const override;
        time_t getModifiedTime(const std::string& filename) const override;
    };

    FSRealArchive::FSRealArchive(const std::string& name, const std::string& type, bool bReadOnly) :
        Archive(name, type)
    {
        m_bReadOnly = bReadOnly;
        LOG(LogInfo, "[FSRealArchive] Created FSRealArchive: " + name + ", ReadOnly=" + (bReadOnly ? "true" : "false"));
    }

    bool FSRealArchive::isCaseSensitive() const
    {
        return true;
    }

    void FSRealArchive::findFiles(const std::string& pattern, bool recursive, bool dirs, StringVector* simpleList, FileInfoVector* detailList) const
    {
        intptr_t lHandle, res;
        struct _finddata_t tagData;

        size_t pos1 = pattern.rfind('/');
        size_t pos2 = pattern.rfind('\\');
        if (pos1 == pattern.npos || ((pos2 != pattern.npos) && (pos1 < pos2)))
            pos1 = pos2;

        std::string directory;
        if (pos1 != pattern.npos)
            directory = pattern.substr(0, pos1 + 1);

        std::string full_pattern = m_Name + "/" + pattern;
        lHandle = _findfirst(full_pattern.c_str(), &tagData);
        res = 0;
        while (lHandle != -1 && res != -1)
        {
            if ((dirs == ((tagData.attrib & _A_SUBDIR) != 0)) && 
                ((tagData.attrib & _A_HIDDEN) == 0) &&
                (!dirs || !is_reserved_dir(tagData.name)))
            {
                if (simpleList)
                {
                    simpleList->push_back(directory + tagData.name);
                }
                else if (detailList)
                {
                    FileInfo fi;
                    fi.archive = this;
                    fi.filename = directory + tagData.name;
                    fi.basename = tagData.name;
                    fi.path = directory;
                    fi.compressedSize = tagData.size;
                    fi.uncompressedSize = tagData.size;
                    detailList->push_back(fi);
                }
            }

            res = _findnext(lHandle, &tagData);
        }

        if (lHandle != -1)
            _findclose(lHandle);

        if (recursive)
        {
            std::string base_dir = m_Name;
            if (!directory.empty())
            {
                base_dir = concatenate_path(m_Name, directory);
                base_dir.erase(base_dir.length() - 1);
            }
            base_dir.append("/");

            std::string mask("/");
            if (pos1 != pattern.npos)
                mask.append(pattern.substr(pos1+1));
            else
                mask.append(pattern);
            
            lHandle = _findfirst(base_dir.c_str(), &tagData);

            res = 0;
            while (lHandle != -1 && res != -1)
            {
                if ((tagData.attrib & _A_SUBDIR) &&
                    ((tagData.attrib & _A_HIDDEN) == 0) &&
                    !is_reserved_dir(tagData.name))
                {
                    base_dir = directory;
                    base_dir.append(tagData.name).append(mask);

                    findFiles(base_dir, recursive, dirs, simpleList, detailList);
                }

                res = _findnext(lHandle, &tagData);
            }

            if (lHandle != -1)
                _findclose(lHandle);
        }
    }

    FSRealArchive::~FSRealArchive()
    {
        unload();
    }

    void FSRealArchive::load()
    {

    }

    void FSRealArchive::unload()
    {

    }

    DataStreamPtr FSRealArchive::open(const std::string& filename, bool bReadonly) const
    {
        if (!bReadonly && isReadOnly())
        {
            LOG(LogError, "[FSRealArchive] Cannot open a file in RW mode in an RO archive!!!");
            return nullptr;
        }

        std::ios::openmode mode = std::ios::in | std::ios::binary;
        return _openFileStream(concatenate_path(m_Name, filename), mode, filename);
    }

    DataStreamPtr FSRealArchive::create(const std::string& filename)
    {
        if (isReadOnly())
        {
            LOG(LogError, "[FSRealArchive] Cannot create a file in a read only archive!!");
            return nullptr;
        }

        std::string full_path = concatenate_path(m_Name, filename);

        std::ios::openmode mode = std::ios::out | std::ios::binary;
        std::fstream* rwStream = new std::fstream();
        rwStream->open(full_path.c_str(), mode);

        if (rwStream->fail())
        {
            PE_SAFE_DELETE(rwStream);
            LOG(LogFatal, "[FSRealArchive] Cannot open file: " + filename);
            return nullptr;
        }

        FileDataStream* stream = new FileDataStream(filename, rwStream, 0, true);
        return DataStreamPtr(stream);
    }

    void FSRealArchive::remove(const std::string& filename)
    {
        if (isReadOnly())
        {
            LOG(LogError, "[FSRealArchive] Cannot remove a file from a read-only archive!!");
            return;
        }

        std::string full_path = concatenate_path(m_Name, filename);
        ::remove(full_path.c_str());
    }

    StringVectorPtr FSRealArchive::list(bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<StringVector>();
        findFiles("*", recursive, dirs, ret.get(), nullptr);
        return ret;
    }

    FileInfoVectorPtr FSRealArchive::listFileInfo(bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<FileInfoVector>();
        findFiles("*", recursive, dirs, nullptr, ret.get());
        return ret;
    }

    StringVectorPtr FSRealArchive::find(const std::string& pattern, bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<StringVector>();
        findFiles(pattern, recursive, dirs, ret.get(), nullptr);
        return ret;
    }

    FileInfoVectorPtr FSRealArchive::findFileInfo(const std::string& pattern, bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<FileInfoVector>();
        findFiles(pattern, recursive, dirs, nullptr, ret.get());
        return ret;
    }

    bool FSRealArchive::exists(const std::string& filename) const
    {
        if (filename.empty())
            return false;

        std::string full_path = concatenate_path(m_Name, filename);
        struct stat tagStat;
        bool ret = (stat(full_path.c_str(), &tagStat) == 0);

        if (ret && is_absolute_path(filename.c_str()))
        {
            ret = stringStartsWith(full_path, m_Name, false);
        }

        return ret;
    }

    time_t FSRealArchive::getModifiedTime(const std::string& filename) const
    {
        std::string full_path = concatenate_path(m_Name, filename);

        struct stat tagStat;
        bool ret = (stat(full_path.c_str(), &tagStat) == 0);
        if (ret)
            return tagStat.st_mtime;
        else
            return 0;
    }

    Archive* FSRealArchiveFactory::createInstance(const std::string& name, bool bReadOnly)
    {
        return new FSRealArchive(name, "Real", bReadOnly);
    }
}