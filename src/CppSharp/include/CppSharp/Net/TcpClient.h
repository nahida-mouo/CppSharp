#ifndef CPPSHARP_NET_TCPCLIENT_H
#define CPPSHARP_NET_TCPCLIENT_H

#include "NetworkStream.h"
#include "../Text/String.h"
#include <winsock2.h>

namespace CppSharp {
namespace Net {

class TcpClient
{
private:
    SOCKET _clientSocket;
    NetworkStream* _stream;
    bool _active;
    bool _ownsSocket;
    
    void Initialize();
    void CreateClientSocket();

public:
    TcpClient();
    TcpClient(const Text::String& hostname, int port);
    TcpClient(SOCKET acceptedSocket);
    ~TcpClient();
    
    void Connect(const Text::String& hostname, int port);
    void Close();
    
    NetworkStream* GetStream();
    
    bool Connected() const { return _active; }
    int Available() const;
    
    void SetSocketOption(int optionLevel, int optionName, int optionValue);
    
    SOCKET GetClientSocket() const { return _clientSocket; }
    
    static void InitializeWinsock();
    static void CleanupWinsock();
};

} // namespace Net
} // namespace CppSharp

#endif // CPPSHARP_NET_TCPCLIENT_H
