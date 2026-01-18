#pragma once

#include "../Collections/List.h"
#include "AString.h"
#include <Windows.h>
#include <cstdint>

namespace CppSharp {
    namespace Text {

        class String
        {
        public:
            String();
            String(PCWSTR initialValue);
            String(const wchar_t* initialValue, size_t length);
            String(const String& other);
            String(String&& other) noexcept;

            ~String();

            size_t Length() const noexcept;
            bool IsEmpty() const noexcept;
            const wchar_t* Data() const noexcept;
            wchar_t* Data() noexcept;

            void Clear();
            void Append(PCWSTR value);
            void Append(const wchar_t* value, size_t length);
            void Append(const String& value);
            void Append(wchar_t ch);
            void EnsureCapacity(size_t newCapacity);

            int CompareTo(const String& other) const;
            bool Equals(const String& other) const;

            String ToUpper() const;
            String ToLower() const;
            String Substring(size_t start, size_t length) const;
            String Substring(size_t start) const;
            
            // 转换方法
            Text::AString ToAnsi() const;
            void Reserve(size_t capacity);

            bool Contains(PCWSTR value) const;
            bool Contains(const String& value) const;
            int IndexOf(wchar_t ch) const;
            int IndexOf(wchar_t ch, size_t startIndex) const;
            int IndexOf(PCWSTR value) const;
            int LastIndexOf(wchar_t ch) const;
            int LastIndexOf(wchar_t ch, size_t startIndex) const;
            String Replace(wchar_t oldChar, wchar_t newChar) const;
            String Replace(PCWSTR oldValue, PCWSTR newValue) const;
            String Trim() const;
            String TrimStart() const;
            String TrimEnd() const;
            Collections::List<String> Split(wchar_t separator) const;
            bool StartsWith(PCWSTR value) const;
            bool EndsWith(PCWSTR value) const;

            String& operator=(const String& other);
            String& operator=(String&& other) noexcept;
            String& operator=(PCWSTR other);
            String operator+(const String& other) const;
            String operator+(PCWSTR other) const;
            String operator+(wchar_t ch) const;
            String& operator+=(const String& other);
            String& operator+=(PCWSTR other);
            String& operator+=(wchar_t ch);
            bool operator==(const String& other) const;
            bool operator==(PCWSTR other) const;
            bool operator!=(const String& other) const;
            bool operator!=(PCWSTR other) const;
            bool operator<(const String& other) const;
            bool operator>(const String& other) const;
            bool operator<=(const String& other) const;
            bool operator>=(const String& other) const;
            wchar_t operator[](size_t index) const;
            wchar_t& operator[](size_t index);

            operator LPCWSTR() const noexcept;

            static String Format(PCWSTR format, ...);
            static bool IsNullOrEmpty(const String& str);
            static String Join(const Collections::List<String>& values, PCWSTR separator);

        private:
            Collections::List<wchar_t> m_buffer;

            void UpdateNullTerminator();
            static size_t CalculateLength(PCWSTR str);
            void InternalAppend(PCWSTR value, size_t length);
        };

        // 非成员运算符重载，支持 PCWSTR + String
        inline String operator+(PCWSTR lhs, const String& rhs)
        {
            String result(lhs);
            result.Append(rhs);
            return result;
        }

    } // namespace Text
} // namespace CppSharp
