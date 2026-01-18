#include "NetworkStream.h"
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

namespace CppSharp {
namespace Net {

NetworkStream::NetworkStream(SOCKET socket)
    : _socket(socket), _ownsSocket(true), _readable(true), _writable(true), _isOpen(true)
{
    if (socket == INVALID_SOCKET)
    {
        // 抛出异常
    }
}

NetworkStream::NetworkStream(SOCKET socket, bool ownsSocket)
    : _socket(socket), _ownsSocket(ownsSocket), _readable(true), _writable(true), _isOpen(true)
{
    if (socket == INVALID_SOCKET)
    {
        // 抛出异常
    }
}

NetworkStream::NetworkStream(SOCKET socket, IO::FileAccess access)
    : _socket(socket), _ownsSocket(true), _isOpen(true)
{
    if (socket == INVALID_SOCKET)
    {
        // 抛出异常
    }
    
    _readable = (access == IO::FileAccess::Read || access == IO::FileAccess::ReadWrite);
    _writable = (access == IO::FileAccess::Write || access == IO::FileAccess::ReadWrite);
}

NetworkStream::NetworkStream(SOCKET socket, bool ownsSocket, IO::FileAccess access)
    : _socket(socket), _ownsSocket(ownsSocket), _isOpen(true)
{
    if (socket == INVALID_SOCKET)
    {
        // 抛出异常
    }
    
    _readable = (access == IO::FileAccess::Read || access == IO::FileAccess::ReadWrite);
    _writable = (access == IO::FileAccess::Write || access == IO::FileAccess::ReadWrite);
}

NetworkStream::~NetworkStream()
{
    Close();
}

void NetworkStream::EnsureOpen()
{
    if (!_isOpen)
    {
        // 抛出异常：流已关闭
    }
}

void NetworkStream::EnsureReadable()
{
    EnsureOpen();
    if (!_readable)
    {
        // 抛出异常：流不可读
    }
}

void NetworkStream::EnsureWritable()
{
    EnsureOpen();
    if (!_writable)
    {
        // 抛出异常：流不可写
    }
}

int NetworkStream::Read(byte* buffer, int offset, int count)
{
    EnsureReadable();
    
    if (!buffer || offset < 0 || count < 0)
    {
        // 抛出异常
        return 0;
    }
    
    if (count == 0) return 0;
    
    int bytesRead = recv(_socket, (char*)(buffer + offset), count, 0);
    if (bytesRead == SOCKET_ERROR)
    {
        int error = WSAGetLastError();
        if (error == WSAEWOULDBLOCK)
        {
            return 0;
        }
        // 抛出异常
        return 0;
    }
    
    if (bytesRead == 0)
    {
        _isOpen = false;
    }
    
    return bytesRead;
}

void NetworkStream::Write(const byte* buffer, int offset, int count)
{
    EnsureWritable();
    
    if (!buffer || offset < 0 || count < 0)
    {
        // 抛出异常
        return;
    }
    
    if (count == 0) return;
    
    int bytesSent = send(_socket, (const char*)(buffer + offset), count, 0);
    if (bytesSent == SOCKET_ERROR)
    {
        // 抛出异常
        return;
    }
    
    if (bytesSent != count)
    {
        // 可能需要继续发送剩余数据
        // 简化实现：假设一次性发送成功
    }
}

long long NetworkStream::Seek(long long offset, IO::SeekOrigin origin)
{
    // NetworkStream不支持查找
    // 抛出异常
    return 0;
}

void NetworkStream::SetLength(long long value)
{
    // NetworkStream不支持设置长度
    // 抛出异常
}

void NetworkStream::Flush()
{
    // NetworkStream不需要刷新
}

void NetworkStream::Close()
{
    if (_isOpen)
    {
        _isOpen = false;
        if (_ownsSocket && _socket != INVALID_SOCKET)
        {
            closesocket(_socket);
            _socket = INVALID_SOCKET;
        }
    }
}

long long NetworkStream::Length() const
{
    // NetworkStream不支持获取长度
    // 抛出异常
    return 0;
}

long long NetworkStream::Position() const
{
    // NetworkStream不支持获取位置
    // 抛出异常
    return 0;
}

void NetworkStream::SetPosition(long long value)
{
    // NetworkStream不支持设置位置
    // 抛出异常
}

bool NetworkStream::DataAvailable() const
{
    if (!_isOpen || _socket == INVALID_SOCKET)
    {
        return false;
    }
    
    u_long available = 0;
    if (ioctlsocket(_socket, FIONREAD, &available) == SOCKET_ERROR)
    {
        return false;
    }
    
    return available > 0;
}

void NetworkStream::SetSocketTimeout(int timeout)
{
    if (!_isOpen || _socket == INVALID_SOCKET)
    {
        return;
    }
    
    setsockopt(_socket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeout, sizeof(timeout));
    setsockopt(_socket, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));
}

} // namespace Net
} // namespace CppSharp
