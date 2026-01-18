#pragma once

#include "../Text/String.h"
#include <exception>
#include <memory>

namespace CppSharp {
    class Exception : public std::exception
    {
    private:
        Text::String _message;
        std::shared_ptr<Exception> _innerException;
        Text::String _stackTrace;
        
    public:
        Exception();
        explicit Exception(const Text::String& message);
        Exception(const Text::String& message, const Exception& innerException);
        virtual ~Exception() noexcept;
        
        virtual const Text::String& Message() const;
        virtual const Exception* InnerException() const;
        virtual const Text::String& StackTrace() const;
        
        virtual const char* what() const noexcept override;
        virtual Text::String ToString() const;
        virtual Text::String GetTypeName() const;
        
    protected:
        void SetStackTrace(const Text::String& stackTrace);
    };
}
