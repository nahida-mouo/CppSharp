#include "TcpClient.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdlib.h>

#pragma comment(lib, "ws2_32.lib")

namespace CppSharp {
namespace Net {

static bool winsockInitialized = false;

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

void TcpClient::InitializeWinsock()
{
    if (!winsockInitialized)
    {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
        {
            // 抛出异常
        }
        winsockInitialized = true;
    }
}

void TcpClient::CleanupWinsock()
{
    if (winsockInitialized)
    {
        WSACleanup();
        winsockInitialized = false;
    }
}

void TcpClient::Initialize()
{
    InitializeWinsock();
    _clientSocket = INVALID_SOCKET;
    _stream = nullptr;
    _active = false;
    _ownsSocket = true;
}

void TcpClient::CreateClientSocket()
{
    _clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (_clientSocket == INVALID_SOCKET)
    {
        // 抛出异常
    }
}

TcpClient::TcpClient()
{
    Initialize();
    CreateClientSocket();
}

TcpClient::TcpClient(const Text::String& hostname, int port)
{
    Initialize();
    CreateClientSocket();
    Connect(hostname, port);
}

TcpClient::TcpClient(SOCKET acceptedSocket)
{
    Initialize();
    _clientSocket = acceptedSocket;
    _active = true;
    _ownsSocket = true;
}

TcpClient::~TcpClient()
{
    Close();
    if (_stream)
    {
        delete _stream;
        _stream = nullptr;
    }
}

void TcpClient::Connect(const Text::String& hostname, int port)
{
    if (_active)
    {
        Close();
    }
    
    if (_clientSocket == INVALID_SOCKET)
    {
        CreateClientSocket();
    }
    
    // 将主机名转换为ANSI字符串
    char hostnameAnsi[256];
    int length = (int)hostname.Length();
    for (int i = 0; i < length && i < 255; i++)
    {
        // 使用显式调用String的operator[]来避免歧义
        hostnameAnsi[i] = (char)hostname.operator[](i);
    }
    hostnameAnsi[length < 255 ? length : 255] = '\0';
    
    struct addrinfo hints = {0};
    struct addrinfo* result = nullptr;
    
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;
    
    char portStr[16];
    // 使用自定义的IntToString函数替代_itoa_s
    IntToString(port, portStr, 16);
    
    if (getaddrinfo(hostnameAnsi, portStr, &hints, &result) != 0)
    {
        // 抛出异常
        return;
    }
    
    if (connect(_clientSocket, result->ai_addr, (int)result->ai_addrlen) == SOCKET_ERROR)
    {
        freeaddrinfo(result);
        // 抛出异常
        return;
    }
    
    freeaddrinfo(result);
    _active = true;
}

void TcpClient::Close()
{
    if (_active)
    {
        if (_clientSocket != INVALID_SOCKET)
        {
            if (_ownsSocket)
            {
                closesocket(_clientSocket);
            }
            _clientSocket = INVALID_SOCKET;
        }
        _active = false;
    }
    
    if (_stream)
    {
        delete _stream;
        _stream = nullptr;
    }
}

NetworkStream* TcpClient::GetStream()
{
    if (!_active)
    {
        // 抛出异常
        return nullptr;
    }
    
    if (!_stream)
    {
        _stream = new NetworkStream(_clientSocket, false);
    }
    
    return _stream;
}

int TcpClient::Available() const
{
    if (!_active || _clientSocket == INVALID_SOCKET)
    {
        return 0;
    }
    
    u_long available = 0;
    if (ioctlsocket(_clientSocket, FIONREAD, &available) == SOCKET_ERROR)
    {
        return 0;
    }
    
    return (int)available;
}

void TcpClient::SetSocketOption(int optionLevel, int optionName, int optionValue)
{
    if (_clientSocket != INVALID_SOCKET)
    {
        setsockopt(_clientSocket, optionLevel, optionName, 
                  (const char*)&optionValue, sizeof(optionValue));
    }
}

} // namespace Net
} // namespace CppSharp
