#include "Stream.h"
#include <algorithm>

namespace CppSharp {
    namespace IO {

        void Stream::CheckDisposed() const {
            if (m_disposed) {
                // 应该抛出异常，这里简单处理
                // throw ObjectDisposedException("Stream");
            }
        }

        int Stream::ReadByte() {
            CheckDisposed();
            
            if (!CanRead()) {
                return -1;
            }
            
            byte buffer[1];
            int bytesRead = Read(buffer, 0, 1);
            if (bytesRead == 0) {
                return -1;
            }
            
            return buffer[0];
        }

        void Stream::WriteByte(byte value) {
            CheckDisposed();
            
            if (!CanWrite()) {
                return;
            }
            
            byte buffer[1] = { value };
            Write(buffer, 0, 1);
        }

        void Stream::WriteTo(Stream& destination) {
            CheckDisposed();
            destination.CheckDisposed();
            
            if (!CanRead() || !destination.CanWrite()) {
                return;
            }
            
            CopyTo(destination);
        }

        int Stream::CopyTo(Stream& destination, int bufferSize) {
            CheckDisposed();
            destination.CheckDisposed();
            
            if (bufferSize <= 0) {
                bufferSize = 81920;
            }
            
            if (!CanRead() || !destination.CanWrite()) {
                return 0;
            }
            
            Collections::List<byte> buffer(bufferSize);
            int totalBytesRead = 0;
            int bytesRead;
            
            do {
                bytesRead = Read(buffer.Data(), 0, bufferSize);
                if (bytesRead > 0) {
                    destination.Write(buffer.Data(), 0, bytesRead);
                    totalBytesRead += bytesRead;
                }
            } while (bytesRead > 0);
            
            return totalBytesRead;
        }

    } // namespace IO
} // namespace CppSharp
