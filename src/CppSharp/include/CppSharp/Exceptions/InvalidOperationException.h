#pragma once

#include "Exception.h"

namespace CppSharp {
    class InvalidOperationException : public Exception
    {
    public:
        InvalidOperationException();
        explicit InvalidOperationException(const Text::String& message);
        InvalidOperationException(const Text::String& message, const Exception& innerException);
        
        virtual Text::String GetTypeName() const override;
    };
}
