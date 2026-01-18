#include "include/CppSharp/CppSharp.h"

using namespace CppSharp::IO;
using namespace CppSharp::Net;
using namespace CppSharp::Text;
using namespace CppSharp::Collections;
using namespace CppSharp;

// 辅助函数：将宽字符串转换为UTF-8字节数组
List<byte> WideStringToUtf8(const String& wideStr)
{
    int wideLen = wideStr.Length();
    if (wideLen == 0)
    {
        return List<byte>();
    }
    
    // 计算所需的UTF-8缓冲区大小
    int utf8Len = WideCharToMultiByte(CP_UTF8, 0, wideStr.Data(), wideLen, nullptr, 0, nullptr, nullptr);
    if (utf8Len <= 0)
    {
        return List<byte>();
    }
    
    // 分配缓冲区
    List<byte> result(utf8Len);
    
    // 执行转换
    WideCharToMultiByte(CP_UTF8, 0, wideStr.Data(), wideLen, (char*)result.Data(), utf8Len, nullptr, nullptr);
    
    return result;
}

// 辅助函数：将UTF-8字节数组转换为宽字符串
String Utf8ToWideString(const byte* utf8Bytes, int length)
{
    if (length == 0 || utf8Bytes == nullptr)
    {
        return String();
    }
    
    // 计算所需的宽字符缓冲区大小
    int wideLen = MultiByteToWideChar(CP_UTF8, 0, (const char*)utf8Bytes, length, nullptr, 0);
    if (wideLen <= 0)
    {
        return String();
    }
    
    // 分配缓冲区并执行转换
    wchar_t* wideBuffer = new wchar_t[wideLen + 1];
    MultiByteToWideChar(CP_UTF8, 0, (const char*)utf8Bytes, length, wideBuffer, wideLen);
    wideBuffer[wideLen] = L'\0';
    
    String result(wideBuffer);
    delete[] wideBuffer;
    
    return result;
}

void DemoMemoryStream()
{
    Console::WriteLine(L"=== MemoryStream 演示 ===");
    
    // 创建MemoryStream
    MemoryStream stream;
    
    // 写入数据
    byte data[] = { 0x41, 0x42, 0x43, 0x44, 0x45 }; // A, B, C, D, E
    stream.Write(data, 0, 5);
    
    Console::WriteFormat(L"写入5字节后位置: %d\n", stream.Position());
    Console::WriteFormat(L"流长度: %d\n", stream.Length());
    
    // 重置位置并读取
    stream.Seek(0, SeekOrigin::Begin);
    
    byte buffer[5];
    int bytesRead = stream.Read(buffer, 0, 5);
    
    Console::WriteFormat(L"读取的字节数: %d\n", bytesRead);
    
    String dataStr = L"读取的数据: ";
    for (int i = 0; i < bytesRead; i++)
    {
        wchar_t ch = buffer[i];
        dataStr.Append(ch);
        dataStr.Append(L' ');
    }
    Console::WriteLine(dataStr);
    
    // 演示ToArray
    List<byte> array = stream.ToArray();
    String toArrayStr = L"ToArray结果: ";
    for (int i = 0; i < array.Count(); i++)
    {
        wchar_t ch = array[i];
        toArrayStr.Append(ch);
        toArrayStr.Append(L' ');
    }
    Console::WriteLine(toArrayStr);
    
    // 演示GetBuffer
    const byte* bufferPtr = stream.GetBuffer();
    if (bufferPtr)
    {
        String getBufferStr = L"GetBuffer结果: ";
        for (int i = 0; i < stream.Length(); i++)
        {
            wchar_t ch = bufferPtr[i];
            getBufferStr.Append(ch);
            getBufferStr.Append(L' ');
        }
        Console::WriteLine(getBufferStr);
    }
    
    Console::WriteLine(L"MemoryStream演示完成\n");
}

void DemoTcpClientServer()
{
    Console::WriteLine(L"=== TCP客户端/服务器演示 ===");
    
    // 注意：在实际使用中，这应该在单独的线程中运行
    // 这里我们只演示基本用法
    
    Console::WriteLine(L"1. 创建TcpListener监听端口12345");
    TcpListener listener(12345);
    listener.Start();
    
    Console::WriteLine(L"2. 创建TcpClient连接到服务器");
    TcpClient client;
    client.Connect(L"127.0.0.1", 12345);
    
    Console::WriteLine(L"3. 服务器接受连接");
    TcpClient* serverClient = listener.AcceptTcpClient();
    
    Console::WriteLine(L"4. 获取网络流");
    NetworkStream* clientStream = client.GetStream();
    NetworkStream* serverStream = serverClient->GetStream();
    
    // 客户端发送数据
    String message = L"Hello from client!";
    List<byte> messageBytes = WideStringToUtf8(message);
    
    Console::WriteFormat(L"5. 客户端发送消息: %s\n", message.Data());
    clientStream->Write(messageBytes.Data(), 0, messageBytes.Count());
    
    // 服务器接收数据
    byte receiveBuffer[256];
    int received = serverStream->Read(receiveBuffer, 0, 256);
    
    Console::WriteFormat(L"6. 服务器收到 %d 字节: ", received);
    String receivedMessage = Utf8ToWideString(receiveBuffer, received);
    Console::WriteLine(receivedMessage);
    
    // 服务器回复
    String reply = L"Hello from server!";
    List<byte> replyBytes = WideStringToUtf8(reply);
    
    Console::WriteFormat(L"7. 服务器回复: %s\n", reply.Data());
    serverStream->Write(replyBytes.Data(), 0, replyBytes.Count());
    
    // 客户端接收回复
    received = clientStream->Read(receiveBuffer, 0, 256);
    
    Console::WriteFormat(L"8. 客户端收到 %d 字节: ", received);
    String receivedReply = Utf8ToWideString(receiveBuffer, received);
    Console::WriteLine(receivedReply);
    
    // 清理
    clientStream->Close();
    serverStream->Close();
    client.Close();
    serverClient->Close();
    delete serverClient;
    
    listener.Stop();
    
    Console::WriteLine(L"TCP演示完成\n");
}

int main()
{
    Console::WriteLine(L"CppSharp Stream和TCP库演示程序");
    Console::WriteLine(L"===============================\n");
    
    try
    {
        // 演示MemoryStream
        DemoMemoryStream();
        
        // 演示TCP通信
        DemoTcpClientServer();
        
        Console::WriteLine(L"所有演示完成！");
    }
    catch (const char* error)
    {
        Console::WriteFormat(L"错误: %s\n", error);
        return 1;
    }
    catch (...)
    {
        Console::WriteLine(L"未知错误发生");
        return 1;
    }
    
    return 0;
}
