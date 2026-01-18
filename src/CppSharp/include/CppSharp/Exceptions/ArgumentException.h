#pragma once

#include "Exception.h"

namespace CppSharp {
    class ArgumentException : public Exception
    {
    private:
        Text::String _paramName;
        
    public:
        ArgumentException();
        explicit ArgumentException(const Text::String& message);
        ArgumentException(const Text::String& message, const Text::String& paramName);
        ArgumentException(const Text::String& message, const Text::String& paramName, const Exception& innerException);
        
        virtual const Text::String& ParamName() const;
        virtual Text::String GetTypeName() const override;
        virtual Text::String ToString() const override;
    };
}
