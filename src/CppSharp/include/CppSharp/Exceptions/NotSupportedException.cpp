#include "NotSupportedException.h"

namespace CppSharp {
    NotSupportedException::NotSupportedException() 
        : Exception(L"Specified method is not supported.") {}
    
    NotSupportedException::NotSupportedException(const Text::String& message) 
        : Exception(message) {}
    
    NotSupportedException::NotSupportedException(const Text::String& message, const Exception& innerException)
        : Exception(message, innerException) {}
    
    Text::String NotSupportedException::GetTypeName() const {
        return L"CppSharp.NotSupportedException";
    }
}
