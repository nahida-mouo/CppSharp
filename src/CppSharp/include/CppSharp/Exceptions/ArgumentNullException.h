#pragma once

#include "ArgumentException.h"

namespace CppSharp {
    class ArgumentNullException : public ArgumentException
    {
    public:
        ArgumentNullException();
        explicit ArgumentNullException(const Text::String& paramName);
        ArgumentNullException(const Text::String& paramName, const Text::String& message);
        ArgumentNullException(const Text::String& paramName, const Text::String& message, const Exception& innerException);
        
        virtual Text::String GetTypeName() const override;
    };
}
