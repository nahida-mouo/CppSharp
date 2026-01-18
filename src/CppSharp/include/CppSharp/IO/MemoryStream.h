#pragma once

#include "Stream.h"
#include "../Collections/List.h"

namespace CppSharp {
    namespace IO {

        class MemoryStream : public Stream
        {
        private:
            Collections::List<byte> _buffer;
            int _position;
            int _length;
            bool _expandable;
            bool _writable;
            bool _exposable;
            bool _isOpen;

            void EnsureCapacity(int value);
            void EnsureWritable();
            void EnsureSeekable();
            void EnsureOpen();
            void EnsureOpen() const;

        public:
            MemoryStream();
            MemoryStream(int capacity);
            MemoryStream(const byte* buffer, int count);
            MemoryStream(const Collections::List<byte>& buffer);

            virtual ~MemoryStream();

            virtual int Read(byte* buffer, int offset, int count) override;
            virtual void Write(const byte* buffer, int offset, int count) override;
            virtual long long Seek(long long offset, SeekOrigin origin) override;
            virtual void SetLength(long long value) override;
            virtual void Flush() override;
            virtual void Close() override;

            virtual bool CanRead() const override { return _isOpen; }
            virtual bool CanWrite() const override { return _isOpen && _writable; }
            virtual bool CanSeek() const override { return _isOpen; }
            virtual long long Length() const override { return _length; }
            virtual long long Position() const override { return _position; }
            virtual void SetPosition(long long value) override;

            int Capacity() const;
            void SetCapacity(int value);

            Collections::List<byte> ToArray() const;
            const byte* GetBuffer() const;
            void WriteTo(Stream* stream);

            virtual int ReadByte() override;
            virtual void WriteByte(byte value) override;
        };

    } // namespace IO
} // namespace CppSharp
