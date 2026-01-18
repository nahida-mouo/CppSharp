#ifndef CPPSHARP_NET_TCPLISTENER_H
#define CPPSHARP_NET_TCPLISTENER_H

#include "TcpClient.h"
#include "../Text/String.h"
#include <winsock2.h>

namespace CppSharp {
namespace Net {

class TcpListener
{
private:
    SOCKET _serverSocket;
    bool _active;
    sockaddr_in _localEndpoint;
    
    void Initialize();
    void CreateServerSocket();

public:
    TcpListener();
    TcpListener(int port);
    TcpListener(const Text::String& localaddr, int port);
    ~TcpListener();
    
    void Start();
    void Start(int backlog);
    void Stop();
    
    TcpClient* AcceptTcpClient();
    bool Pending() const;
    
    bool Active() const { return _active; }
    Text::String LocalEndpoint() const;
    
    static void InitializeWinsock();
    static void CleanupWinsock();
};

} // namespace Net
} // namespace CppSharp

#endif // CPPSHARP_NET_TCPLISTENER_H
