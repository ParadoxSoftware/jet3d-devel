#include <string.h>
#include "PEDataStream.h"

#define PE_STREAM_TEMP_SIZE         128

namespace PE {

    template <typename T>
    DataStream& DataStream::operator >>(T& val)
    {
        read(static_cast<void*>(&val), sizeof(T));
        return *this;
    }

    std::string DataStream::getLine(bool bTrimAfter)
    {
        char tmpBuffer[PE_STREAM_TEMP_SIZE];
        std::string retString;
        size_t readCount = 0;

        while ((readCount = read(tmpBuffer, PE_STREAM_TEMP_SIZE-1)) != 0)
        {
            tmpBuffer[readCount] = '\0';

            char* p = strchr(tmpBuffer, '\n');
            if (p != 0)
            {
                skip((long)(p + 1 - tmpBuffer - readCount));
                *p = '\0';
            }

            retString += tmpBuffer;
            if (p != 0)
            {
                if (retString.length() && retString[retString.length()-1] == '\r')
                {
                    retString.erase(retString.length()-1, 1);
                }

                break;
            }
        }

        if (bTrimAfter)
        {
            retString = trimString(retString);
        }

        return retString;
    }

    size_t DataStream::readLine(char* buffer, size_t maxCount, const std::string& delim)
    {
        bool trimCR = false;
        if (delim.find_first_of('\n') != std::string::npos)
        {
            trimCR = true;
        }

        char tmpBuffer[PE_STREAM_TEMP_SIZE];
        size_t chunkSize = std::min(maxCount, (size_t)PE_STREAM_TEMP_SIZE-1);
        size_t totalCount = 0;
        size_t readCount = 0;

        while (chunkSize && (readCount = read(tmpBuffer, chunkSize)) != 0)
        {
            tmpBuffer[readCount] = '\0';
            size_t pos = strcspn(tmpBuffer, delim.c_str());

            if (pos < readCount)
            {
                skip((long)(pos + 1 - readCount));
            }

            if (buffer)
            {
                memcpy(buffer+totalCount, tmpBuffer, pos);
            }

            totalCount += pos;

            if (pos < readCount)
            {
                if (trimCR && totalCount && buffer && buffer[totalCount-1] == '\r')
                {
                    --totalCount;
                }

                break;
            }

            chunkSize = std::min(maxCount-totalCount, (size_t)PE_STREAM_TEMP_SIZE-1);
        }

        if (buffer)
            buffer[totalCount] = '\0';

        return totalCount;
    }

    size_t DataStream::skipLine(const std::string& delim)
    {
        char tmpBuffer[PE_STREAM_TEMP_SIZE];
        size_t total = 0;
        size_t readCount = 0;

        while ((readCount = read(tmpBuffer, PE_STREAM_TEMP_SIZE-1)) != 0)
        {
            tmpBuffer[readCount] = '\0';

            size_t pos = strcspn(tmpBuffer, delim.c_str());
            if (pos < readCount)
            {
                skip((long)(pos + 1 - readCount));

                total += pos + 1;
                break;
            }

            total += readCount;
        }

        return total;
    }

    std::string DataStream::getAsString()
    {
        size_t bufferSize = (m_Size > 0 ? m_Size : 4096);
        char* pBuffer = new char[bufferSize];

        seek(0);
        std::string result;

        while (!eof())
        {
            size_t nr = read(pBuffer, bufferSize);
            result.append(pBuffer, nr);
        }

        PE_SAFE_DELETE_ARRAY(pBuffer);
        return result;
    }

    MemoryDataStream::MemoryDataStream(void* data, size_t size, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Data = m_Pos = static_cast<uint8_t*>(data);
        m_Size = size;
        m_End = m_Data + m_Size;
        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(const std::string& name, void* data, size_t size, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Data = m_Pos = static_cast<uint8_t*>(data);
        m_Size = size;
        m_End = m_Data + m_Size;
        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(DataStream& srcStream, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = srcStream.size();
        if (m_Size == 0 && !srcStream.eof())
        {
            std::string contents = srcStream.getAsString();
            m_Size = contents.size();
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            memcpy(m_Data, contents.data(), m_Size);
            m_End = m_Data + m_Size;
        }
        else
        {
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            m_End = m_Data + srcStream.read(m_Data, m_Size);
        }

        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(const DataStreamPtr& srcStream, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = srcStream->size();
        if (m_Size == 0 && !srcStream->eof())
        {
            std::string contents = srcStream->getAsString();
            m_Size = contents.size();
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            memcpy(m_Data, contents.data(), m_Size);
            m_End = m_Data + m_Size;
        }
        else
        {
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            m_End = m_Data + srcStream->read(m_Data, m_Size);
        }

        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(const std::string& name, DataStream& srcStream, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = srcStream.size();
        if (m_Size == 0 && !srcStream.eof())
        {
            std::string contents = srcStream.getAsString();
            m_Size = contents.size();
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            memcpy(m_Data, contents.data(), m_Size);
            m_End = m_Data + m_Size;
        }
        else
        {
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            m_End = m_Data + srcStream.read(m_Data, m_Size);
        }

        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(const std::string& name, const DataStreamPtr& srcStream, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = srcStream->size();
        if (m_Size == 0 && !srcStream->eof())
        {
            std::string contents = srcStream->getAsString();
            m_Size = contents.size();
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            memcpy(m_Data, contents.data(), m_Size);
            m_End = m_Data + m_Size;
        }
        else
        {
            m_Data = new uint8_t[m_Size];
            m_Pos = m_Data;
            m_End = m_Data + srcStream->read(m_Data, m_Size);
        }

        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(size_t size, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = size;
        m_Data = new uint8_t[m_Size];
        m_Pos = m_Data;
        m_End = m_Data + m_Size;
        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::MemoryDataStream(const std::string& name, size_t size, bool bFreeOnClose, bool bReadOnly) :
        DataStream(static_cast<uint16_t>(bReadOnly ? READ : (READ | WRITE)))
    {
        m_Size = size;
        m_Data = new uint8_t[m_Size];
        m_Pos = m_Data;
        m_End = m_Data + m_Size;
        m_bFreeOnClose = bFreeOnClose;
    }

    MemoryDataStream::~MemoryDataStream()
    {
        close();
    }

    size_t MemoryDataStream::read(void* buffer, size_t count)
    {
        size_t cnt = count;
        if (m_Pos + cnt > m_End)
            cnt = m_End - m_Pos;
        
        if (cnt == 0)
            return 0;

        memcpy(buffer, m_Pos, cnt);
        m_Pos += cnt;
        return cnt;
    }

    size_t MemoryDataStream::write(const void* buffer, size_t count)
    {
        size_t written = 0;
        if (isWritable())
        {
            written = count;
            if (m_Pos + written > m_End)
                written = m_End - m_Pos;

            if (written == 0)
                return 0;

            memcpy(m_Pos, buffer, written);
            m_Pos += written;
        }

        return written;
    }

    size_t MemoryDataStream::readLine(char* buffer, size_t maxCount, const std::string& delim)
    {
        bool trimCR = false;
        if (delim.find_first_of('\n') != std::string::npos)
        {
            trimCR = true;
        }

        size_t pos = 0;

        while (pos < maxCount && m_Pos < m_End)
        {
            if (delim.find(*m_Pos) != std::string::npos)
            {
                if (trimCR && pos && buffer[pos-1] == '\r')
                {
                    --pos;
                }

                ++m_Pos;
                break;
            }

            buffer[pos++] = *m_Pos++;
        }

        buffer[pos] = '\0';
        return pos;
    }

    size_t MemoryDataStream::skipLine(const std::string& delim)
    {
        size_t pos = 0;

        while (m_Pos < m_End)
        {
            ++pos;
            if (delim.find(*m_Pos) != std::string::npos)
            {
                break;
            }
        }

        return pos;
    }

    void MemoryDataStream::skip(long count)
    {
        size_t newpos = (size_t)((m_Pos - m_Data) + count);
        m_Pos = m_Data + newpos;
    }

    void MemoryDataStream::seek(size_t pos)
    {
        m_Pos = m_Data + pos;
    }

    size_t MemoryDataStream::tell() const
    {
        return m_Pos - m_Data;
    }

    bool MemoryDataStream::eof() const
    {
        return m_Pos >= m_End;
    }

    void MemoryDataStream::close()
    {
        m_Access = 0;
        if (m_bFreeOnClose && m_Data)
        {
            PE_SAFE_DELETE_ARRAY(m_Data);
        }
    }

    FileDataStream::FileDataStream(std::ifstream* s, bool bFreeOnClose) :
        DataStream(), m_InStream(s), m_FStreamRO(s), m_FStream(0), m_bFreeOnClose(bFreeOnClose)
    {
        m_InStream->seekg(0, std::ios_base::end);
        m_Size = (size_t)m_InStream->tellg();
        m_InStream->seekg(0, std::ios_base::beg);
        determineAccess();
    }

    FileDataStream::FileDataStream(std::fstream* s, bool bFreeOnClose) :
        DataStream(false), m_InStream(s), m_FStreamRO(0), m_FStream(s), m_bFreeOnClose(bFreeOnClose)
    {
        m_InStream->seekg(0, std::ios_base::end);
        m_Size = (size_t)m_InStream->tellg();
        m_InStream->seekg(0, std::ios_base::beg);
        determineAccess();
    }

    FileDataStream::FileDataStream(const std::string& name, std::ifstream* s, bool bFreeOnClose) :
        DataStream(name), m_InStream(s), m_FStreamRO(s), m_FStream(0), m_bFreeOnClose(bFreeOnClose)
    {
        m_InStream->seekg(0, std::ios_base::end);
        m_Size = (size_t)m_InStream->tellg();
        m_InStream->seekg(0, std::ios_base::beg);
        determineAccess();
    }

    FileDataStream::FileDataStream(const std::string& name, std::fstream* s, bool bFreeOnClose) :
        DataStream(name, false), m_InStream(s), m_FStreamRO(0), m_FStream(s), m_bFreeOnClose(bFreeOnClose)
    {
        m_InStream->seekg(0, std::ios_base::end);
        m_Size = (size_t)m_InStream->tellg();
        m_InStream->seekg(0, std::ios_base::beg);
        determineAccess();
    }

    FileDataStream::FileDataStream(const std::string& name, std::ifstream* s, size_t size, bool bFreeOnClose) :
        DataStream(name), m_InStream(s), m_FStreamRO(s), m_FStream(0), m_bFreeOnClose(bFreeOnClose)
    {
        m_Size = size;
        determineAccess();
    }

    FileDataStream::FileDataStream(const std::string& name, std::fstream* s, size_t size, bool bFreeOnClose) :
        DataStream(name, false), m_InStream(s), m_FStreamRO(0), m_FStream(s), m_bFreeOnClose(bFreeOnClose)
    {
        m_Size = size;
        determineAccess();
    }

    FileDataStream::~FileDataStream()
    {
        close();
    }

    void FileDataStream::determineAccess()
    {
        m_Access = 0;
        if (m_InStream)
            m_Access |= READ;

        if (m_FStream)
            m_Access |= WRITE;
    }

    size_t FileDataStream::read(void* buffer, size_t count)
    {
        m_InStream->read(static_cast<char*>(buffer), static_cast<std::streamsize>(count));
        return (size_t)m_InStream->gcount();
    }

    size_t FileDataStream::write(const void* buffer, size_t count)
    {
        size_t written = 0;
        if (isWritable() && m_FStream)
        {
            m_FStream->write(static_cast<const char*>(buffer), static_cast<std::streamsize>(count));
            written = count;
        }

        return written;
    }

    size_t FileDataStream::readLine(char* buffer, size_t maxCount, const std::string& delim)
    {
        if (delim.empty())
            return 0;

        if (delim.size() > 1)
            return 0;

        bool trimCR = false;
        if (delim.at(0) == '\n')
        {
            trimCR = true;
        }

        m_InStream->getline(buffer, static_cast<std::streamsize>(maxCount+1), delim.at(0));
        size_t ret = (size_t)m_InStream->gcount();

        if (m_InStream->eof())
        {

        }
        else if (m_InStream->fail())
        {
            if (ret == maxCount)
                m_InStream->clear();
            else
                return 0;
        }
        else
        {
            --ret;
        }

        if (trimCR && ret && buffer[ret-1] == '\r')
        {
            --ret;
            buffer[ret] = '\0';
        }

        return ret;
    }

    void FileDataStream::skip(long count)
    {
        m_InStream->clear();
        m_InStream->seekg(static_cast<std::ifstream::pos_type>(count), std::ios::cur);
    }

    void FileDataStream::seek(size_t pos)
    {
        m_InStream->clear();
        m_InStream->seekg(static_cast<std::streamoff>(pos), std::ios::beg);
    }

    size_t FileDataStream::tell() const
    {
        m_InStream->clear();
        return (size_t)m_InStream->tellg();
    }

    bool FileDataStream::eof() const
    {
        return m_InStream->eof();
    }

    void FileDataStream::close()
    {
        m_Access = 0;
        if (m_InStream)
        {
            if (m_FStreamRO)
                m_FStreamRO->close();

            if (m_FStream)
            {
                m_FStream->flush();
                m_FStream->close();
            }

            if (m_bFreeOnClose)
            {
                PE_SAFE_DELETE(m_FStreamRO);
                PE_SAFE_DELETE(m_FStream);
            }

            m_InStream = 0;
            m_FStreamRO = 0;
            m_FStream = 0;
        }
    }

    FileHandleDataStream::FileHandleDataStream(FILE* s, uint16_t accessMode) :
        DataStream(accessMode), m_FileHandle(s)
    {
        fseek(m_FileHandle, 0, SEEK_END);
        m_Size = ftell(m_FileHandle);
        fseek(m_FileHandle, 0, SEEK_SET);
    }

    FileHandleDataStream::FileHandleDataStream(const std::string& name, FILE* s, uint16_t accessMode) :
        DataStream(name, accessMode), m_FileHandle(s)
    {
        fseek(m_FileHandle, 0, SEEK_END);
        m_Size = ftell(m_FileHandle);
        fseek(m_FileHandle, 0, SEEK_SET);
    }

    FileHandleDataStream::~FileHandleDataStream()
    {
        close();
    }

    size_t FileHandleDataStream::read(void* buffer, size_t count)
    {
        return fread(buffer, 1, count, m_FileHandle);
    }

    size_t FileHandleDataStream::write(const void* buffer, size_t count)
    {
        if (!isWritable())
            return 0;
        else
            return fwrite(buffer, 1, count, m_FileHandle);
    }

    void FileHandleDataStream::skip(long count)
    {
        fseek(m_FileHandle, count, SEEK_CUR);
    }

    void FileHandleDataStream::seek(size_t pos)
    {
        fseek(m_FileHandle, static_cast<long>(pos), SEEK_SET);
    }

    size_t FileHandleDataStream::tell() const
    {
        return ftell(m_FileHandle);
    }

    bool FileHandleDataStream::eof() const
    {
        return feof(m_FileHandle) != 0;
    }

    void FileHandleDataStream::close()
    {
        m_Access = 0;
        if (m_FileHandle != 0)
        {
            fclose(m_FileHandle);
            m_FileHandle = 0;
        }
    }
}