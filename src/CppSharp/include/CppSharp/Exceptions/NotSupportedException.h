#pragma once

#include "Exception.h"

namespace CppSharp {
    class NotSupportedException : public Exception
    {
    public:
        NotSupportedException();
        explicit NotSupportedException(const Text::String& message);
        NotSupportedException(const Text::String& message, const Exception& innerException);
        
        virtual Text::String GetTypeName() const override;
    };
}
