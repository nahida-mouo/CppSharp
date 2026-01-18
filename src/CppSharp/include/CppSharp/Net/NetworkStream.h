#pragma once

#include "../IO/Stream.h"
#include <winsock2.h>

namespace CppSharp {
    namespace Net {

        class NetworkStream : public IO::Stream
        {
        private:
            SOCKET _socket;
            bool _ownsSocket;
            bool _readable;
            bool _writable;
            bool _isOpen;

            void EnsureOpen();
            void EnsureReadable();
            void EnsureWritable();

        public:
            NetworkStream(SOCKET socket);
            NetworkStream(SOCKET socket, bool ownsSocket);
            NetworkStream(SOCKET socket, IO::FileAccess access);
            NetworkStream(SOCKET socket, bool ownsSocket, IO::FileAccess access);

            virtual ~NetworkStream();

            virtual int Read(byte* buffer, int offset, int count) override;
            virtual void Write(const byte* buffer, int offset, int count) override;
            virtual long long Seek(long long offset, IO::SeekOrigin origin) override;
            virtual void SetLength(long long value) override;
            virtual void Flush() override;
            virtual void Close() override;

            virtual bool CanRead() const override { return _isOpen && _readable; }
            virtual bool CanWrite() const override { return _isOpen && _writable; }
            virtual bool CanSeek() const override { return false; }
            virtual long long Length() const override;
            virtual long long Position() const override;
            virtual void SetPosition(long long value) override;

            SOCKET GetSocket() const { return _socket; }
            bool DataAvailable() const;

            void SetSocketTimeout(int timeout);
        };

    } // namespace Net
} // namespace CppSharp

