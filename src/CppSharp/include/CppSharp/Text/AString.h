#pragma once

#include "../Collections/List.h"
#include <Windows.h>
#include <cstdint>

namespace CppSharp {
    namespace Text {

        class AString
        {
        public:
            AString();
            AString(PCSTR initialValue);
            AString(const char* initialValue, size_t length);
            AString(const AString& other);
            AString(AString&& other) noexcept;
            
            ~AString();

            size_t Length() const noexcept;
            bool IsEmpty() const noexcept;
            const char* Data() const noexcept;
            char* Data() noexcept;
            
            void Clear();
            void Append(PCSTR value);
            void Append(const AString& value);
            
            int CompareTo(const AString& other) const;
            bool Equals(const AString& other) const;
            
            AString ToUpper() const;
            AString ToLower() const;
            AString Substring(size_t start, size_t length) const;
            AString Substring(size_t start) const;
            
            bool Contains(PCSTR value) const;
            bool Contains(const AString& value) const;
            int IndexOf(char ch) const;
            int IndexOf(char ch, size_t startIndex) const;
            int IndexOf(PCSTR value) const;
            int LastIndexOf(char ch) const;
            int LastIndexOf(char ch, size_t startIndex) const;
            AString Replace(char oldChar, char newChar) const;
            AString Replace(PCSTR oldValue, PCSTR newValue) const;
            AString Trim() const;
            AString TrimStart() const;
            AString TrimEnd() const;
            Collections::List<AString> Split(char separator) const;
            bool StartsWith(PCSTR value) const;
            bool EndsWith(PCSTR value) const;
            
            AString& operator=(const AString& other);
            AString& operator=(AString&& other) noexcept;
            AString& operator=(PCSTR other);
            AString operator+(const AString& other) const;
            AString operator+(PCSTR other) const;
            AString& operator+=(const AString& other);
            AString& operator+=(PCSTR other);
            bool operator==(const AString& other) const;
            bool operator==(PCSTR other) const;
            bool operator!=(const AString& other) const;
            bool operator!=(PCSTR other) const;
            bool operator<(const AString& other) const;
            bool operator>(const AString& other) const;
            bool operator<=(const AString& other) const;
            bool operator>=(const AString& other) const;
            char operator[](size_t index) const;
            char& operator[](size_t index);
            
            operator LPCSTR() const noexcept;
            
            static AString Format(PCSTR format, ...);
            static bool IsNullOrEmpty(const AString& str);
            static AString Join(const Collections::List<AString>& values, PCSTR separator);

        private:
            Collections::List<char> m_buffer;
            
            void EnsureCapacity(size_t newCapacity);
            void UpdateNullTerminator();
            static size_t CalculateLength(PCSTR str);
            void InternalAppend(PCSTR value, size_t length);
        };

    } // namespace Text
} // namespace CppSharp
