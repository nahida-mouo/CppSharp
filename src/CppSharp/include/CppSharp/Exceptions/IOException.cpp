#include "IOException.h"

namespace CppSharp {
    IOException::IOException() 
        : Exception(L"I/O error occurred."), _errorCode(GetLastError()) {}
    
    IOException::IOException(const Text::String& message) 
        : Exception(message), _errorCode(GetLastError()) {}
    
    IOException::IOException(const Text::String& message, DWORD errorCode)
        : Exception(message), _errorCode(errorCode) {}
    
    IOException::IOException(const Text::String& message, const Exception& innerException)
        : Exception(message, innerException), _errorCode(GetLastError()) {}
    
    IOException::IOException(const Text::String& message, DWORD errorCode, const Exception& innerException)
        : Exception(message, innerException), _errorCode(errorCode) {}
    
    DWORD IOException::ErrorCode() const { 
        return _errorCode; 
    }
    
    Text::String IOException::GetTypeName() const {
        return L"CppSharp.IOException";
    }
    
    Text::String IOException::ToString() const {
        Text::String result = Exception::ToString();
        if (_errorCode != 0) {
            result += L"\nError code: " + Text::String::Format(L"%lu", _errorCode);
            
            // 获取错误消息
            wchar_t* errorMsg = nullptr;
            FormatMessageW(
                FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                nullptr,
                _errorCode,
                MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                reinterpret_cast<LPWSTR>(&errorMsg),
                0,
                nullptr
            );
            
            if (errorMsg != nullptr) {
                Text::String errorStr(errorMsg);
                errorStr = errorStr.Trim();
                result += L"\nSystem message: " + errorStr;
                LocalFree(errorMsg);
            }
        }
        return result;
    }
}
