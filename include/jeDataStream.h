/*!
	@file jeDataStream.h
	
	@author Anthony Rufrano (paradoxnj)
	@brief Represents an open file or memory ptr

	@par
	Software distributed under the License is distributed on an "AS IS"           
	basis, WITHOUT WARRANTY OF ANY KIND, either express or implied.  See           
	the License for the specific language governing rights and limitations          
	under the License.                                                               
                                                                                  
	@par
	The Original Code is Paradox Engine
	Copyright (C) 2025 Paradox Software. All Rights Reserved
*/
#ifndef __JE_DATASTREAM_H__
#define __JE_DATASTREAM_H__

#include "Basetype.h"

namespace jet3d {
    
    class DataStream
    {
    public:
        enum AccessMode
        {
            READ = 0,
            WRITE
        };

    protected:
        std::string m_Name;
        size_t m_Size;
        uint16_t m_Access;

    public:
        DataStream(uint16_t accessMode = READ) : m_Size(0), m_Access(accessMode) {}
        DataStream(const std::string& name, uint16_t accessMode = READ) : m_Name(name), m_Access(accessMode), m_Size(0) {}
        virtual ~DataStream() = default;

        const std::string& getName() const { return m_Name; }
        uint16_t getAccessMode() const { return m_Access; }

        virtual bool isReadable() const { return (m_Access & READ) != 0; }
        virtual bool isWritable() const { return (m_Access & WRITE) != 0; }

        template <typename T>
        DataStream& operator >>(T& val);

        virtual size_t read(void* buffer, size_t count) = 0;
        virtual size_t write(const void* buffer, size_t count) { return 0; }

        virtual size_t readLine(char* buffer, size_t maxCount, const std::string& delim = "\n");
        virtual std::string getLine(bool bTrimAfter = true);

        virtual std::string getAsString();
        virtual size_t skipLine(const std::string& delim = "\n");
        virtual void skip(long count) = 0;
        virtual void seek(size_t pos) = 0;
        virtual size_t tell() const = 0;
        virtual bool eof() const = 0;
        size_t size() const { return m_Size; }
        virtual void close() = 0;
    };

    typedef std::shared_ptr<DataStream>                    DataStreamPtr;
    typedef std::list<DataStreamPtr>                       DataStreamList;

    class MemoryDataStream : public DataStream
    {
    protected:
        uint8_t* m_Data;
        uint8_t* m_Pos;
        uint8_t* m_End;
        bool m_bFreeOnClose;

    public:
        MemoryDataStream(void* data, size_t size, bool bFreeOnbClose = false, bool bReadOnly = false);
        MemoryDataStream(const std::string& name, void* data, size_t size, bool bFreeOnbClose = false, bool bReadOnly = false);
        MemoryDataStream(DataStream& srcStream, bool bFreeOnClose = true, bool bReadOnly = false);
        MemoryDataStream(const DataStreamPtr& srcStream, bool bFreeOnClose = true, bool bReadOnly = false);
        MemoryDataStream(const std::string& name, DataStream& srcStream, bool bFreeOnClose = true, bool bReadOnly = false);
        MemoryDataStream(const std::string& name, const DataStreamPtr& srcStream, bool bFreeOnClose = true, bool bReadOnly = false);
        MemoryDataStream(size_t size, bool bFreeOnClose = true, bool bReadOnly = false);
        MemoryDataStream(const std::string& name, size_t size, bool bFreeOnClose = true, bool bReadOnly = false);
        ~MemoryDataStream();

        uint8_t* getPtr() { return m_Data; }
        uint8_t* getCurrentPtr() { return m_Pos; }

        size_t read(void* buffer, size_t count) override;
        size_t write(const void* buffer, size_t count) override;
        size_t readLine(char* buffer, size_t maxCount, const std::string& delim = "\n") override;
        size_t skipLine(const std::string& delim = "\n") override;
        void skip(long count) override;
        void seek(size_t pos) override;
        size_t tell() const override;
        bool eof() const override;
        void close() override;

        void setFreeOnClose(bool bFree) { m_bFreeOnClose = bFree; }
    };

    typedef std::shared_ptr<MemoryDataStream>           MemoryDataStreamPtr;

    class FileDataStream : public DataStream
    {
    protected:
        std::istream* m_InStream;
        std::ifstream* m_FStreamRO;
        std::fstream* m_FStream;
        bool m_bFreeOnClose;

        void determineAccess();

    public:
        FileDataStream(std::ifstream* s, bool bFreeOnClose = true);
        FileDataStream(std::fstream* s, bool bFreeOnClose = true);
        FileDataStream(const std::string& name, std::ifstream* s, bool bFreeOnClose = true);
        FileDataStream(const std::string& name, std::fstream* s, bool bFreeOnClose = true);
        FileDataStream(const std::string& name, std::ifstream* s, size_t size, bool bFreeOnClose = true);
        FileDataStream(const std::string& name, std::fstream* s, size_t size, bool bFreeOnClose = true);
        ~FileDataStream();

        size_t read(void* buffer, size_t count) override;
        size_t write(const void* buffer, size_t count) override;

        size_t readLine(char* buffer, size_t maxCount, const std::string& delim = "\n") override;
        void skip(long count) override;
        void seek(size_t pos) override;
        size_t tell() const override;
        bool eof() const override;
        void close() override;
    };

    class FileHandleDataStream : public DataStream
    {
    protected:
        FILE* m_FileHandle;

    public:
        FileHandleDataStream(FILE* s, uint16_t accessMode = READ);
        FileHandleDataStream(const std::string& name, FILE* s, uint16_t accessMode = READ);
        ~FileHandleDataStream();

        size_t read(void* buffer, size_t count) override;
        size_t write(const void* buffer, size_t count) override;

        void skip(long count) override;
        void seek(size_t pos) override;
        size_t tell() const override;
        bool eof() const override;
        void close() override;
    };
}

#endif
