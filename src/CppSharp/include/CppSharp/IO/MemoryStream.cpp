#include "MemoryStream.h"
#include <memory.h>

namespace CppSharp {
    namespace IO {

        MemoryStream::MemoryStream()
            : _buffer(0), _position(0), _length(0), _expandable(true),
            _writable(true), _exposable(false), _isOpen(true)
        {
        }

        MemoryStream::MemoryStream(int capacity)
            : _buffer(capacity), _position(0), _length(0), _expandable(true),
            _writable(true), _exposable(true), _isOpen(true)
        {
            if (capacity < 0)
            {
                // 抛出异常
            }
        }

        MemoryStream::MemoryStream(const byte* buffer, int count)
            : _buffer(count), _position(0), _length(count), _expandable(false),
            _writable(false), _exposable(true), _isOpen(true)
        {
            if (!buffer || count < 0)
            {
                // 抛出异常
            }

            for (int i = 0; i < count; i++)
            {
                _buffer.Add(buffer[i]);
            }
        }

        MemoryStream::MemoryStream(const Collections::List<byte>& buffer)
            : _buffer(buffer), _position(0), _length(buffer.Count()), _expandable(false),
            _writable(false), _exposable(true), _isOpen(true)
        {
        }

        MemoryStream::~MemoryStream()
        {
            Close();
        }

        void MemoryStream::EnsureOpen()
        {
            if (!_isOpen)
            {
                // 抛出异常：流已关闭
            }
        }

        void MemoryStream::EnsureOpen() const
        {
            if (!_isOpen)
            {
                // 抛出异常：流已关闭
            }
        }

        void MemoryStream::EnsureWritable()
        {
            EnsureOpen();
            if (!_writable)
            {
                // 抛出异常：流不可写
            }
        }

        void MemoryStream::EnsureSeekable()
        {
            EnsureOpen();
            if (!CanSeek())
            {
                // 抛出异常：流不支持查找
            }
        }

        void MemoryStream::EnsureCapacity(int value)
        {
            if (value > _buffer.Capacity())
            {
                _buffer.Capacity(value);
            }
        }

        int MemoryStream::Read(byte* buffer, int offset, int count)
        {
            EnsureOpen();

            if (!buffer || offset < 0 || count < 0)
            {
                // 抛出异常
                return 0;
            }

            int n = _length - _position;
            if (n > count) n = count;
            if (n <= 0) return 0;

            if (n <= 8)
            {
                int byteCount = n;
                while (--byteCount >= 0)
                {
                    buffer[offset + byteCount] = _buffer[_position + byteCount];
                }
            }
            else
            {
                for (int i = 0; i < n; i++)
                {
                    buffer[offset + i] = _buffer[_position + i];
                }
            }

            _position += n;
            return n;
        }

        void MemoryStream::Write(const byte* buffer, int offset, int count)
        {
            EnsureWritable();

            if (!buffer || offset < 0 || count < 0)
            {
                // 抛出异常
                return;
            }

            int newPosition = _position + count;
            if (newPosition < 0)
            {
                // 抛出异常
                return;
            }

            if (newPosition > _length)
            {
                bool mustZero = _position > _length;
                if (newPosition > _buffer.Capacity())
                {
                    EnsureCapacity(newPosition);
                }

                if (mustZero)
                {
                    for (int i = _length; i < _position; i++)
                    {
                        _buffer[i] = 0;
                    }
                }

                _length = newPosition;
            }

            for (int i = 0; i < count; i++)
            {
                _buffer[_position + i] = buffer[offset + i];
            }

            _position = newPosition;
        }

        long long MemoryStream::Seek(long long offset, SeekOrigin origin)
        {
            EnsureSeekable();

            long long newPosition;
            switch (origin)
            {
            case SeekOrigin::Begin:
                newPosition = offset;
                break;
            case SeekOrigin::Current:
                newPosition = _position + offset;
                break;
            case SeekOrigin::End:
                newPosition = _length + offset;
                break;
            default:
                // 抛出异常
                return _position;
            }

            if (newPosition < 0 || newPosition > _length)
            {
                // 抛出异常
                return _position;
            }

            _position = (int)newPosition;
            return newPosition;
        }

        void MemoryStream::SetLength(long long value)
        {
            EnsureWritable();
            EnsureSeekable();

            if (value < 0 || value > 0x7FFFFFFF)
            {
                // 抛出异常
                return;
            }

            int newLength = (int)value;

            if (newLength > _buffer.Capacity())
            {
                EnsureCapacity(newLength);
            }

            if (newLength > _length)
            {
                for (int i = _length; i < newLength; i++)
                {
                    _buffer[i] = 0;
                }
            }

            _length = newLength;
            if (_position > newLength)
            {
                _position = newLength;
            }
        }

        void MemoryStream::Flush()
        {
            // MemoryStream不需要刷新
        }

        void MemoryStream::Close()
        {
            _isOpen = false;
            _writable = false;
            _expandable = false;
        }

        void MemoryStream::SetPosition(long long value)
        {
            if (value < 0 || value > _length)
            {
                // 抛出异常
                return;
            }

            _position = (int)value;
        }

        int MemoryStream::Capacity() const
        {
            return _buffer.Capacity();
        }

        void MemoryStream::SetCapacity(int value)
        {
            EnsureOpen();

            if (!_expandable && value != _buffer.Capacity())
            {
                // 抛出异常
                return;
            }

            if (value < _length)
            {
                // 抛出异常
                return;
            }

            _buffer.Capacity(value);
        }

        Collections::List<byte> MemoryStream::ToArray() const
        {
            EnsureOpen();

            Collections::List<byte> result(_length);
            for (int i = 0; i < _length; i++)
            {
                result.Add(_buffer[i]);
            }
            return result;
        }

        const byte* MemoryStream::GetBuffer() const
        {
            EnsureOpen();

            if (!_exposable)
            {
                // 抛出异常
                return nullptr;
            }

            return _buffer.Data();
        }

        void MemoryStream::WriteTo(Stream* stream)
        {
            EnsureOpen();

            if (!stream)
            {
                // 抛出异常
                return;
            }

            stream->Write(_buffer.Data(), 0, _length);
        }

        int MemoryStream::ReadByte()
        {
            EnsureOpen();

            if (_position >= _length)
            {
                return -1;
            }

            return _buffer[_position++];
        }

        void MemoryStream::WriteByte(byte value)
        {
            EnsureWritable();

            if (_position >= _buffer.Capacity())
            {
                EnsureCapacity(_position + 1);
            }

            if (_position >= _length)
            {
                _length = _position + 1;
            }

            _buffer[_position] = value;
            _position++;
        }

    } // namespace IO
} // namespace CppSharp
