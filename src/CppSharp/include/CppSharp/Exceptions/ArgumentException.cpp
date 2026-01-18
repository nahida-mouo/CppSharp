#include "ArgumentException.h"

namespace CppSharp {
    ArgumentException::ArgumentException() 
        : Exception(L"Value does not fall within the expected range.") {}
    
    ArgumentException::ArgumentException(const Text::String& message) 
        : Exception(message) {}
    
    ArgumentException::ArgumentException(const Text::String& message, const Text::String& paramName)
        : Exception(message), _paramName(paramName) {}
    
    ArgumentException::ArgumentException(const Text::String& message, const Text::String& paramName, const Exception& innerException)
        : Exception(message, innerException), _paramName(paramName) {}
    
    const Text::String& ArgumentException::ParamName() const { 
        return _paramName; 
    }
    
    Text::String ArgumentException::GetTypeName() const {
        return L"CppSharp.ArgumentException";
    }
    
    Text::String ArgumentException::ToString() const {
        Text::String result = Exception::ToString();
        if (!ParamName().IsEmpty()) {
            result += L"\nParameter name: " + ParamName();
        }
        return result;
    }
}
