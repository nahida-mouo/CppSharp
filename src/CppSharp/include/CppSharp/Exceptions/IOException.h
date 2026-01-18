#pragma once

#include "Exception.h"
#include <windows.h>

namespace CppSharp {
    class IOException : public Exception
    {
    private:
        DWORD _errorCode;
        
    public:
        IOException();
        explicit IOException(const Text::String& message);
        IOException(const Text::String& message, DWORD errorCode);
        IOException(const Text::String& message, const Exception& innerException);
        IOException(const Text::String& message, DWORD errorCode, const Exception& innerException);
        
        virtual DWORD ErrorCode() const;
        virtual Text::String GetTypeName() const override;
        virtual Text::String ToString() const override;
    };
}
