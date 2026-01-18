#include "ArgumentNullException.h"

namespace CppSharp {
    ArgumentNullException::ArgumentNullException() 
        : ArgumentException(L"Value cannot be null.", L"") {}
    
    ArgumentNullException::ArgumentNullException(const Text::String& paramName)
        : ArgumentException(L"Value cannot be null.", paramName) {}
    
    ArgumentNullException::ArgumentNullException(const Text::String& paramName, const Text::String& message)
        : ArgumentException(message, paramName) {}
    
    ArgumentNullException::ArgumentNullException(const Text::String& paramName, const Text::String& message, const Exception& innerException)
        : ArgumentException(message, paramName, innerException) {}
    
    Text::String ArgumentNullException::GetTypeName() const {
        return L"CppSharp.ArgumentNullException";
    }
}
