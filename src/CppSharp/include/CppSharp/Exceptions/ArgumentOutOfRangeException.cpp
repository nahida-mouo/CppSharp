#include "ArgumentOutOfRangeException.h"

namespace CppSharp {
    ArgumentOutOfRangeException::ArgumentOutOfRangeException() 
        : ArgumentException(L"Specified argument was out of the range of valid values.", L"") {}
    
    ArgumentOutOfRangeException::ArgumentOutOfRangeException(const Text::String& paramName)
        : ArgumentException(L"Specified argument was out of the range of valid values.", paramName) {}
    
    ArgumentOutOfRangeException::ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& message)
        : ArgumentException(message, paramName) {}
    
    ArgumentOutOfRangeException::ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& actualValue, const Text::String& message)
        : ArgumentException(message, paramName), _actualValue(actualValue) {}
    
    ArgumentOutOfRangeException::ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& message, const Exception& innerException)
        : ArgumentException(message, paramName, innerException) {}
    
    const Text::String& ArgumentOutOfRangeException::ActualValue() const { 
        return _actualValue; 
    }
    
    Text::String ArgumentOutOfRangeException::GetTypeName() const {
        return L"CppSharp.ArgumentOutOfRangeException";
    }
    
    Text::String ArgumentOutOfRangeException::ToString() const {
        Text::String result = Exception::ToString();
        if (!ParamName().IsEmpty()) {
            result += L"\nParameter name: " + ParamName();
        }
        if (!ActualValue().IsEmpty()) {
            result += L"\nActual value: " + ActualValue();
        }
        return result;
    }
}
