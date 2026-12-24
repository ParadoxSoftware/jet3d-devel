#include <sys/stat.h>
#include "PEFSZip.h"
#include "zip.h"
#include "PEApp.h"
#include "PEFSReal.h"

namespace PE {

    class ZipArchive : public Archive
    {
    protected:
        zip_t* m_ZipFile;
        MemoryDataStreamPtr m_Buffer;
        FileInfoVector m_FileList;

    public:
        ZipArchive(const std::string& name, const std::string& type, const uint8_t* externBuffer = nullptr, size_t externBufferSize = 0);
        ~ZipArchive();

        bool isCaseSensitive() const override { return true; }

        //void findFiles(const std::string& pattern, bool recursive, bool dirs, StringVector* simpleList, FileInfoVector* detailList) const override;

        void load() override;
        void unload() override;

        DataStreamPtr open(const std::string& filename, bool bReadOnly) const override;
        DataStreamPtr create(const std::string& filename) override;
        void remove(const std::string& filename) override;

        StringVectorPtr list(bool recursive = true, bool dirs = false) const override;
        FileInfoVectorPtr listFileInfo(bool recursive, bool dirs) const override;

        StringVectorPtr find(const std::string& pattern, bool recursive = true, bool dirs = false) const override;
        FileInfoVectorPtr findFileInfo(const std::string& pattern, bool recursive = true, bool dirs = false) const override;

        bool exists(const std::string& filename) const override;
        time_t getModifiedTime(const std::string& filename) const override;
    };

    ZipArchive::ZipArchive(const std::string& name, const std::string& type, const uint8_t* externBuffer, size_t externBufferSize) :
        Archive(name, type), m_ZipFile(nullptr)
    {
        if (externBuffer && externBufferSize > 0)
        {
            m_Buffer = std::make_shared<MemoryDataStream>(name, const_cast<uint8_t*>(externBuffer), externBufferSize);
        }

        LOG(LogInfo, "[FSZip] Created FSZipArchive: " + name);
    }

    ZipArchive::~ZipArchive()
    {
        unload();
    }

    void ZipArchive::load()
    {
        if (!m_ZipFile)
        {
            m_Buffer = std::make_shared<MemoryDataStream>(_openFileStream(m_Name, std::ios::binary));
            LOG(LogInfo, "[FSZip] Loaded ZIP archive into memory: " + m_Name);
        }
        else
        {
            LOG(LogWarn, "[FSZip] ZIP archive already loaded: " + m_Name);
            return;
        }
        
        m_ZipFile = zip_stream_open((const char*)m_Buffer->getPtr(), m_Buffer->size(), 0, 'r');
        LOG(LogInfo, "[FSZip] Opened ZIP archive: " + m_Name);

        ssize_t n = zip_entries_total(m_ZipFile);
        for (ssize_t i = 0; i < n; ++i)
        {
            FileInfo info;
            info.archive = this;

            zip_entry_openbyindex(m_ZipFile, (int)i);
            info.filename = zip_entry_name(m_ZipFile);
            //LOG(LogInfo, "[FSZip] " + info.filename);
            stringSplitFileName(info.filename, info.basename, info.path);
            info.uncompressedSize = zip_entry_size(m_ZipFile);
            info.compressedSize = zip_entry_comp_size(m_ZipFile);

            if (zip_entry_isdir(m_ZipFile))
            {
                info.filename = info.filename.substr(0, info.filename.length() - 1);
                stringSplitFileName(info.filename, info.basename, info.path);
                info.compressedSize = size_t(-1);
            }
            else
            {
                info.filename = info.basename;
            }

            zip_entry_close(m_ZipFile);
            m_FileList.push_back(info);
        }
    }

    void ZipArchive::unload()
    {
        if (m_ZipFile)
        {
            zip_close(m_ZipFile);
            m_ZipFile = nullptr;
            m_FileList.clear();
            m_Buffer.reset();
        }
    }

    DataStreamPtr ZipArchive::open(const std::string& filename, bool bReadOnly) const
    {
        std::string lookupFileName = filename;
        LOG(LogInfo, "[FSZip] Opening file from ZIP archive: " + filename);

        int zopen = zip_entry_open(m_ZipFile, lookupFileName.c_str(), false);
        if (zopen < 0)
        {
            std::string basename, path;
            stringSplitFileName(lookupFileName, basename, path);
            LOG(LogWarn, "[FSZip] Could not open " + lookupFileName + " directly, trying to find by basename " + basename);
            const FileInfoVectorPtr fileNfo = findFileInfo(basename, true);
            if (fileNfo->size() == 1)
            {
                LOG(LogInfo, "[FSZip] Found file by basename: " + fileNfo->at(0).filename);
                FileInfo info = fileNfo->at(0);
                lookupFileName = info.path + info.basename;
                LOG(LogInfo, "[FSZip] Attempting to open " + lookupFileName);
                zopen = zip_entry_open(m_ZipFile, lookupFileName.c_str(), false);
            }
        }

        if (zopen < 0)
        {
            LOG(LogFatal, "[FSZip] Could not open " + lookupFileName);
            return nullptr;
        }

        auto ret = std::make_shared<MemoryDataStream>(lookupFileName, zip_entry_size(m_ZipFile), true, true);
        if (zip_entry_noallocread(m_ZipFile, ret->getPtr(), ret->size()) < 0)
        {
            LOG(LogFatal, "[FSZip] Could not read " + lookupFileName);
            ret.reset();
            return nullptr;
        }

        zip_entry_close(m_ZipFile);
        return ret;
    }

    DataStreamPtr ZipArchive::create(const std::string& filename)
    {
        LOG(LogFatal, "[FSZip] Modification of zipped archives is not implemented");
        return nullptr;
    }

    void ZipArchive::remove(const std::string& filename)
    {
        LOG(LogFatal, "[FSZip] Modification of zipped archives is not implemented");
    }

    StringVectorPtr ZipArchive::list(bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<StringVector>();

        for (auto& f : m_FileList)
        {
            if ((dirs == (f.compressedSize == size_t(-1))) &&
                (recursive || f.path.empty()))
                ret->push_back(f.filename);
        }

        return ret;
    }

    FileInfoVectorPtr ZipArchive::listFileInfo(bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<FileInfoVector>();
        for (auto& f : m_FileList)
        {
            if ((dirs == (f.compressedSize == size_t(-1))) &&
                (recursive || f.path.empty()))
                ret->push_back(f);
        }

        return ret;
    }

    StringVectorPtr ZipArchive::find(const std::string& pattern, bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<StringVector>();

        bool full_match = (pattern.find('/') != std::string::npos) ||
                            (pattern.find('\\') != std::string::npos);

        bool wildCard = pattern.find('*') != std::string::npos;

        for (auto& f : m_FileList)
        {
            if ((dirs == (f.compressedSize == size_t(-1))) && 
                (recursive || full_match || wildCard))
            {
                if (stringMatch(full_match ? f.filename : f.basename, pattern, false))
                    ret->push_back(f.filename);
            }
        }

        return ret;
    }

    FileInfoVectorPtr ZipArchive::findFileInfo(const std::string& pattern, bool recursive, bool dirs) const
    {
        auto ret = std::make_shared<FileInfoVector>();

        bool full_match = (pattern.find('/') != std::string::npos) ||
                            (pattern.find('\\') != std::string::npos);

        bool wildCard = pattern.find('*') != std::string::npos;

        for (auto& f : m_FileList)
        {
            if ((dirs == (f.compressedSize == size_t(-1))) && 
                (recursive || full_match || wildCard))
            {
                if (stringMatch(full_match ? f.filename : f.basename, pattern, false))
                    ret->push_back(f);
            }
        }

        return ret;
    }

    bool ZipArchive::exists(const std::string& filename) const
    {
        /*std::string cleanName = filename;
        return std::find_if(m_FileList.begin(), m_FileList.end(), [&cleanName](const FileInfo& fi) {
            return fi.filename == cleanName;
        }) != m_FileList.end();*/

        for (auto& f : m_FileList)
        {
            if (f.filename == filename)
                return true;
            
            if ((f.path + f.basename) == filename)
                return true;
        }

        return false;
    }

    time_t ZipArchive::getModifiedTime(const std::string& filename) const
    {
        struct stat tagStat;
        bool ret = (stat(m_Name.c_str(), &tagStat) == 0);

        if (ret)
            return tagStat.st_mtime;
        else
            return 0;
    }

    Archive* FSZipArchiveFactory::createInstance(const std::string& name, bool bReadOnly)
    {
        if (!bReadOnly)
        {
            LOG(LogError, "[FSZipArchiveFactory] Cannot create writable ZipArchive: " + name);
            return nullptr;
        }

        return new ZipArchive(name, getType());
    }
}

