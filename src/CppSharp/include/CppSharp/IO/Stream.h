#pragma once

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#undef WIN32_LEAN_AND_MEAN

#include "../SharpTypes.h"
#include "../Collections/List.h"
#include "SeekOrigin.h"
#include "FileAccess.h"
#include <cstdint>

namespace CppSharp {
    namespace IO {

        class Stream
        {
        public:
            virtual ~Stream() {}

            virtual int Read(byte* buffer, int offset, int count) = 0;
            virtual void Write(const byte* buffer, int offset, int count) = 0;
            virtual long long Seek(long long offset, SeekOrigin origin) = 0;
            
            virtual void Flush() {}
            virtual void Close() { Dispose(true); }
            
            virtual bool CanRead() const = 0;
            virtual bool CanWrite() const = 0;
            virtual bool CanSeek() const = 0;
            virtual long long Length() const = 0;
            virtual long long Position() const = 0;
            virtual void SetPosition(long long position) = 0;
            
            virtual int ReadByte();
            virtual void WriteByte(byte value);
            
            virtual void WriteTo(Stream& destination);
            virtual int CopyTo(Stream& destination, int bufferSize = 81920);
            
            virtual void SetLength(long long length) { }
            
            bool IsDisposed() const { return m_disposed; }
            
        protected:
            Stream() : m_disposed(false) {}
            
            virtual void Dispose(bool disposing) { m_disposed = true; }
            void CheckDisposed() const;
            
            bool m_disposed;
            
        private:
            Stream(const Stream&) = delete;
            Stream& operator=(const Stream&) = delete;
        };

    } // namespace IO
} // namespace CppSharp
