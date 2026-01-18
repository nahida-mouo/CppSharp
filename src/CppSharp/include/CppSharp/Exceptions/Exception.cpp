#include "Exception.h"
#include "../Text/AString.h"

namespace CppSharp {
    Exception::Exception() : _message(L"Exception of type 'CppSharp.Exception' was thrown.") {}
    
    Exception::Exception(const Text::String& message) : _message(message) {}
    
    Exception::Exception(const Text::String& message, const Exception& innerException) 
        : _message(message), _innerException(std::make_shared<Exception>(innerException)) {}
    
    Exception::~Exception() noexcept = default;
    
    const Text::String& Exception::Message() const { 
        return _message; 
    }
    
    const Exception* Exception::InnerException() const { 
        return _innerException ? _innerException.get() : nullptr; 
    }
    
    const Text::String& Exception::StackTrace() const { 
        return _stackTrace; 
    }
    
    const char* Exception::what() const noexcept {
        static Text::AString ansiMessage;
        ansiMessage = Message().ToAnsi();
        return ansiMessage.Data();
    }
    
    Text::String Exception::ToString() const {
        Text::String result = GetTypeName() + L": " + Message();
        if (InnerException() != nullptr) {
            result += L"\n ---> " + InnerException()->ToString();
        }
        if (!StackTrace().IsEmpty()) {
            result += L"\n" + StackTrace();
        }
        return result;
    }
    
    Text::String Exception::GetTypeName() const {
        return L"CppSharp.Exception";
    }
    
    void Exception::SetStackTrace(const Text::String& stackTrace) {
        _stackTrace = stackTrace;
    }
}
