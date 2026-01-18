#pragma once

#include "ArgumentException.h"

namespace CppSharp {
    class ArgumentOutOfRangeException : public ArgumentException
    {
    private:
        Text::String _actualValue;
        
    public:
        ArgumentOutOfRangeException();
        explicit ArgumentOutOfRangeException(const Text::String& paramName);
        ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& message);
        ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& actualValue, const Text::String& message);
        ArgumentOutOfRangeException(const Text::String& paramName, const Text::String& message, const Exception& innerException);
        
        virtual const Text::String& ActualValue() const;
        virtual Text::String GetTypeName() const override;
        virtual Text::String ToString() const override;
    };
}
