#include "TcpListener.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>

#pragma comment(lib, "ws2_32.lib")

namespace CppSharp {
namespace Net {

// 辅助函数：将整数转换为字符串
static void IntToString(int value, char* buffer, int bufferSize)
{
    if (bufferSize <= 0) return;
    
    // 处理负数
    bool negative = false;
    if (value < 0)
    {
        negative = true;
        value = -value;
    }
    
    // 转换数字
    int i = 0;
    do
    {
        buffer[i++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0 && i < bufferSize - 1);
    
    // 添加负号
    if (negative && i < bufferSize - 1)
    {
        buffer[i++] = '-';
    }
    
    // 反转字符串
    for (int j = 0; j < i / 2; j++)
    {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }
    
    // 添加空终止符
    buffer[i] = '\0';
}

void TcpListener::Initialize()
{
    TcpClient::InitializeWinsock();
    _serverSocket = INVALID_SOCKET;
    _active = false;
    memset(&_localEndpoint, 0, sizeof(_localEndpoint));
}

void TcpListener::CreateServerSocket()
{
    _serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_serverSocket == INVALID_SOCKET)
    {
        // 抛出异常
    }
}

TcpListener::TcpListener()
{
    Initialize();
    _localEndpoint.sin_family = AF_INET;
    _localEndpoint.sin_addr.s_addr = INADDR_ANY;
    _localEndpoint.sin_port = 0; // 让系统选择端口
}

TcpListener::TcpListener(int port)
{
    Initialize();
    _localEndpoint.sin_family = AF_INET;
    _localEndpoint.sin_addr.s_addr = INADDR_ANY;
    _localEndpoint.sin_port = htons((u_short)port);
}

TcpListener::TcpListener(const Text::String& localaddr, int port)
{
    Initialize();
    
    _localEndpoint.sin_family = AF_INET;
    _localEndpoint.sin_port = htons((u_short)port);
    
    // 将IP地址字符串转换为ANSI
    char ipStr[256];
    int length = (int)localaddr.Length();
    for (int i = 0; i < length && i < 255; i++)
    {
        // 使用显式调用String的operator[]来避免歧义
        ipStr[i] = (char)localaddr.operator[](i);
    }
    ipStr[length < 255 ? length : 255] = '\0';
    
    // 使用inet_pton替代已弃用的inet_addr
    if (inet_pton(AF_INET, ipStr, &_localEndpoint.sin_addr) != 1)
    {
        // 尝试使用getaddrinfo解析主机名
        struct addrinfo hints = {0};
        struct addrinfo* result = nullptr;
        
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;
        
        char portStr[16];
        IntToString(port, portStr, 16);
        
        if (getaddrinfo(ipStr, portStr, &hints, &result) == 0 && result != nullptr)
        {
            sockaddr_in* addr = (sockaddr_in*)result->ai_addr;
            _localEndpoint.sin_addr = addr->sin_addr;
            freeaddrinfo(result);
        }
        else
        {
            // 抛出异常：无效的IP地址
        }
    }
}

TcpListener::~TcpListener()
{
    Stop();
}

void TcpListener::Start()
{
    Start(10); // 默认backlog为10
}

void TcpListener::Start(int backlog)
{
    if (_active)
    {
        return;
    }
    
    if (_serverSocket == INVALID_SOCKET)
    {
        CreateServerSocket();
    }
    
    // 设置SO_REUSEADDR选项
    int reuse = 1;
    setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse));
    
    if (bind(_serverSocket, (sockaddr*)&_localEndpoint, sizeof(_localEndpoint)) == SOCKET_ERROR)
    {
        // 抛出异常
        return;
    }
    
    if (listen(_serverSocket, backlog) == SOCKET_ERROR)
    {
        // 抛出异常
        return;
    }
    
    _active = true;
    
    // 获取实际绑定的地址
    sockaddr_in actualAddr;
    int addrLen = sizeof(actualAddr);
    getsockname(_serverSocket, (sockaddr*)&actualAddr, &addrLen);
    _localEndpoint = actualAddr;
}

void TcpListener::Stop()
{
    if (_active)
    {
        if (_serverSocket != INVALID_SOCKET)
        {
            closesocket(_serverSocket);
            _serverSocket = INVALID_SOCKET;
        }
        _active = false;
    }
}

TcpClient* TcpListener::AcceptTcpClient()
{
    if (!_active)
    {
        // 抛出异常
        return nullptr;
    }
    
    sockaddr_in clientAddr;
    int addrLen = sizeof(clientAddr);
    
    SOCKET clientSocket = accept(_serverSocket, (sockaddr*)&clientAddr, &addrLen);
    if (clientSocket == INVALID_SOCKET)
    {
        // 抛出异常
        return nullptr;
    }
    
    return new TcpClient(clientSocket);
}

bool TcpListener::Pending() const
{
    if (!_active || _serverSocket == INVALID_SOCKET)
    {
        return false;
    }
    
    fd_set readSet;
    FD_ZERO(&readSet);
    FD_SET(_serverSocket, &readSet);
    
    timeval timeout;
    timeout.tv_sec = 0;
    timeout.tv_usec = 0;
    
    int result = select(0, &readSet, nullptr, nullptr, &timeout);
    if (result == SOCKET_ERROR)
    {
        return false;
    }
    
    return result > 0 && FD_ISSET(_serverSocket, &readSet);
}

Text::String TcpListener::LocalEndpoint() const
{
    if (!_active)
    {
        return Text::String();
    }
    
    char ipStr[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &_localEndpoint.sin_addr, ipStr, INET_ADDRSTRLEN);
    
    Text::String result;
    for (int i = 0; ipStr[i] != '\0'; i++)
    {
        result += (wchar_t)ipStr[i];
    }
    
    result += L":";
    
    int port = ntohs(_localEndpoint.sin_port);
    char portStr[16];
    IntToString(port, portStr, 16);
    
    for (int i = 0; portStr[i] != '\0'; i++)
    {
        result += (wchar_t)portStr[i];
    }
    
    return result;
}

void TcpListener::InitializeWinsock()
{
    TcpClient::InitializeWinsock();
}

void TcpListener::CleanupWinsock()
{
    TcpClient::CleanupWinsock();
}

} // namespace Net
} // namespace CppSharp
