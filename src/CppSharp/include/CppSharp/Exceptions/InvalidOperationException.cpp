#include "InvalidOperationException.h"

namespace CppSharp {
    InvalidOperationException::InvalidOperationException() 
        : Exception(L"Operation is not valid due to the current state of the object.") {}
    
    InvalidOperationException::InvalidOperationException(const Text::String& message) 
        : Exception(message) {}
    
    InvalidOperationException::InvalidOperationException(const Text::String& message, const Exception& innerException)
        : Exception(message, innerException) {}
    
    Text::String InvalidOperationException::GetTypeName() const {
        return L"CppSharp.InvalidOperationException";
    }
}
