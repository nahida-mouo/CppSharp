#include "String.h"
#include "AString.h"
#include <Windows.h>
#include <cwctype>
#include <cstdarg>
#include <cwchar>

namespace CppSharp {
    namespace Text {
        String::String() : m_buffer()
        {
            m_buffer.Add(L'\0');
        }

        String::String(PCWSTR initialValue) : m_buffer()
        {
            if (initialValue != nullptr) {
                size_t length = CalculateLength(initialValue);
                if (length > 0) {
                    m_buffer.Reserve(length + 1);

                    for (size_t i = 0; i < length; ++i) {
                        m_buffer.Add(initialValue[i]);
                    }
                }
                m_buffer.Add(L'\0');
            }
            else {
                m_buffer.Add(L'\0');
            }
        }

        String::String(const wchar_t* initialValue, size_t length) : m_buffer()
        {
            if (initialValue != nullptr && length > 0) {
                m_buffer.Reserve(length + 1);

                for (size_t i = 0; i < length; ++i) {
                    m_buffer.Add(initialValue[i]);
                }

                m_buffer.Add(L'\0');
            }
            else {
                m_buffer.Add(L'\0');
            }
        }

        String::String(const String& other) : m_buffer(other.m_buffer)
        {

        }

        String::String(String&& other) noexcept : m_buffer(std::move(other.m_buffer))
        {

        }

        String::~String()
        {

        }

        size_t String::Length() const noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Length() - 1 : 0;
        }

        bool String::IsEmpty() const noexcept
        {
            return Length() == 0;
        }

        const wchar_t* String::Data() const noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Data() : L"";
        }

        wchar_t* String::Data() noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Data() : const_cast<wchar_t*>(L"");
        }

        void String::Clear()
        {
            m_buffer.Clear();
            m_buffer.Add(L'\0');
        }

        void String::Append(PCWSTR value)
        {
            if (value == nullptr || value[0] == L'\0') {
                return;
            }

            size_t valueLength = CalculateLength(value);
            if (valueLength == 0) {
                return;
            }

            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            for (size_t i = 0; i < valueLength; ++i) {
                m_buffer.Add(value[i]);
            }

            m_buffer.Add(L'\0');
        }

        void String::Append(const wchar_t* value, size_t length)
        {
            if (value == nullptr || length == 0) {
                return;
            }

            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            for (size_t i = 0; i < length; ++i) {
                m_buffer.Add(value[i]);
            }

            m_buffer.Add(L'\0');
        }

        void String::Append(const String& value)
        {
            if (value.IsEmpty()) {
                return;
            }

            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            const wchar_t* valueData = value.Data();
            size_t valueLength = value.Length();
            for (size_t i = 0; i < valueLength; ++i) {
                m_buffer.Add(valueData[i]);
            }

            m_buffer.Add(L'\0');
        }

        int String::CompareTo(const String& other) const
        {
            const wchar_t* thisData = this->Data();
            const wchar_t* otherData = other.Data();

            if (thisData == nullptr && otherData == nullptr) {
                return 0;
            }
            if (thisData == nullptr) {
                return -1;
            }
            if (otherData == nullptr) {
                return 1;
            }

            return wcscmp(thisData, otherData);
        }

        bool String::Equals(const String& other) const
        {
            return CompareTo(other) == 0;
        }

        // 转换操作
        String String::ToUpper() const
        {
            String result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                result.m_buffer.Add(towupper(thisData[i]));
            }
            result.m_buffer.Add(L'\0');

            return result;
        }

        String String::ToLower() const
        {
            String result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                result.m_buffer.Add(towlower(thisData[i]));
            }
            result.m_buffer.Add(L'\0');

            return result;
        }

        String String::Substring(size_t start, size_t length) const
        {
            String result;
            size_t thisLength = Length();

            if (start >= thisLength) {
                return result;
            }

            size_t actualLength = length;
            if (start + length > thisLength) {
                actualLength = thisLength - start;
            }

            if (actualLength == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();

            if (result.m_buffer.Length() > 0) {
                result.m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            result.m_buffer.Reserve(actualLength + 1);

            for (size_t i = 0; i < actualLength; ++i) {
                result.m_buffer.Add(thisData[start + i]);
            }
            result.m_buffer.Add(L'\0');

            return result;
        }

        String String::Substring(size_t start) const {
            return Substring(start, Length() - start);
        }

        // 转换方法
        Text::AString String::ToAnsi() const
        {
            if (IsEmpty()) {
                return Text::AString();
            }

            const wchar_t* src = Data();
            int src_len = static_cast<int>(Length());

            // 计算所需缓冲区大小
            int required_size = WideCharToMultiByte(CP_ACP, 0, src, src_len, nullptr, 0, nullptr, nullptr);
            if (required_size <= 0) {
                return Text::AString();
            }

            char* buffer = new char[required_size + 1];
            WideCharToMultiByte(CP_ACP, 0, src, src_len, buffer, required_size, nullptr, nullptr);
            buffer[required_size] = '\0';

            Text::AString result(buffer);
            delete[] buffer;
            return result;
        }

        void String::Reserve(size_t capacity)
        {
            EnsureCapacity(capacity);
        }

        // C#风格字符串方法
        bool String::Contains(PCWSTR value) const
        {
            if (value == nullptr || value[0] == L'\0') {
                return true;
            }

            const wchar_t* thisData = this->Data();
            if (thisData == nullptr || thisData[0] == L'\0') {
                return false;
            }

            return wcsstr(thisData, value) != nullptr;
        }

        bool String::Contains(const String& value) const
        {
            return Contains(value.Data());
        }

        int String::IndexOf(wchar_t ch) const
        {
            return IndexOf(ch, 0);
        }

        int String::IndexOf(wchar_t ch, size_t startIndex) const
        {
            size_t len = Length();
            if (startIndex >= len) {
                return -1;
            }

            const wchar_t* thisData = this->Data();
            for (size_t i = startIndex; i < len; ++i) {
                if (thisData[i] == ch) {
                    return static_cast<int>(i);
                }
            }

            return -1;
        }

        int String::IndexOf(PCWSTR value) const
        {
            if (value == nullptr || value[0] == L'\0') {
                return 0;
            }

            const wchar_t* thisData = this->Data();
            if (thisData == nullptr || thisData[0] == L'\0') {
                return -1;
            }

            const wchar_t* found = wcsstr(thisData, value);
            if (found == nullptr) {
                return -1;
            }

            return static_cast<int>(found - thisData);
        }

        int String::LastIndexOf(wchar_t ch) const
        {
            size_t len = Length();
            if (len == 0) {
                return -1;
            }

            return LastIndexOf(ch, len - 1);
        }

        int String::LastIndexOf(wchar_t ch, size_t startIndex) const
        {
            size_t len = Length();
            if (len == 0 || startIndex >= len) {
                return -1;
            }

            const wchar_t* thisData = this->Data();
            for (size_t i = startIndex + 1; i > 0; --i) {
                if (thisData[i - 1] == ch) {
                    return static_cast<int>(i - 1);
                }
            }

            return -1;
        }

        String String::Replace(wchar_t oldChar, wchar_t newChar) const
        {
            String result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                wchar_t c = thisData[i];
                result.m_buffer.Add(c == oldChar ? newChar : c);
            }
            result.m_buffer.Add(L'\0');

            return result;
        }

        String String::Replace(PCWSTR oldValue, PCWSTR newValue) const
        {
            String result;
            const wchar_t* thisData = this->Data();

            if (oldValue == nullptr || oldValue[0] == L'\0') {
                result = *this;
                return result;
            }

            const wchar_t* found = wcsstr(thisData, oldValue);
            if (found == nullptr) {
                result = *this;
                return result;
            }

            size_t oldLen = CalculateLength(oldValue);
            size_t newLen = newValue ? CalculateLength(newValue) : 0;

            size_t pos = found - thisData;
            result.Append(Substring(0, pos));
            if (newValue != nullptr) {
                result.Append(newValue);
            }
            result.Append(Substring(pos + oldLen, Length() - (pos + oldLen)));

            return result;
        }

        String String::Trim() const
        {
            return TrimStart().TrimEnd();
        }

        String String::TrimStart() const
        {
            String result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();
            size_t start = 0;

            while (start < len && iswspace(thisData[start])) {
                ++start;
            }

            if (start >= len) {
                return result;
            }

            return Substring(start, len - start);
        }

        String String::TrimEnd() const
        {
            String result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const wchar_t* thisData = this->Data();
            size_t end = len;

            while (end > 0 && iswspace(thisData[end - 1])) {
                --end;
            }

            if (end == 0) {
                return result;
            }

            return Substring(0, end);
        }

        Collections::List<String> String::Split(wchar_t separator) const
        {
            Collections::List<String> result;
            size_t len = Length();
            if (len == 0) {
                result.Add(String());
                return result;
            }

            const wchar_t* thisData = this->Data();
            size_t start = 0;

            for (size_t i = 0; i <= len; ++i) {
                if (i == len || thisData[i] == separator) {
                    size_t partLength = i - start;
                    if (partLength > 0 || (i > 0 && thisData[i - 1] == separator)) {
                        result.Add(Substring(start, partLength));
                    }
                    start = i + 1;
                }
            }

            return result;
        }

        bool String::StartsWith(PCWSTR value) const
        {
            if (value == nullptr || value[0] == L'\0') {
                return true;
            }

            const wchar_t* thisData = this->Data();
            if (thisData == nullptr) {
                return false;
            }

            size_t valueLen = CalculateLength(value);
            if (valueLen > Length()) {
                return false;
            }

            return wcsncmp(thisData, value, valueLen) == 0;
        }

        bool String::EndsWith(PCWSTR value) const
        {
            if (value == nullptr || value[0] == L'\0') {
                return true;
            }

            const wchar_t* thisData = this->Data();
            if (thisData == nullptr) {
                return false;
            }

            size_t thisLen = Length();
            size_t valueLen = CalculateLength(value);
            if (valueLen > thisLen) {
                return false;
            }

            return wcsncmp(thisData + thisLen - valueLen, value, valueLen) == 0;
        }

        String& String::operator=(const String& other)
        {
            if (this != &other) {
                m_buffer = other.m_buffer;
            }
            return *this;
        }

        String& String::operator=(String&& other) noexcept
        {
            if (this != &other) {
                m_buffer = std::move(other.m_buffer);
            }
            return *this;
        }

        String& String::operator=(PCWSTR other)
        {
            Clear();
            if (other != nullptr) {
                Append(other);
            }
            return *this;
        }

        String String::operator+(const String& other) const
        {
            String result = *this;
            result.Append(other);
            return result;
        }

        String String::operator+(PCWSTR other) const
        {
            String result = *this;
            result.Append(other);
            return result;
        }

        String& String::operator+=(const String& other)
        {
            Append(other);
            return *this;
        }

        String& String::operator+=(PCWSTR other)
        {
            Append(other);
            return *this;
        }

        bool String::operator==(const String& other) const
        {
            return Equals(other);
        }

        bool String::operator==(PCWSTR other) const
        {
            if (other == nullptr) {
                return IsEmpty();
            }

            const wchar_t* thisData = this->Data();
            if (thisData == nullptr) {
                return other[0] == L'\0';
            }

            return wcscmp(thisData, other) == 0;
        }

        bool String::operator!=(const String& other) const
        {
            return !Equals(other);
        }

        bool String::operator!=(PCWSTR other) const
        {
            return !(*this == other);
        }

        bool String::operator<(const String& other) const
        {
            return CompareTo(other) < 0;
        }

        bool String::operator>(const String& other) const
        {
            return CompareTo(other) > 0;
        }

        bool String::operator<=(const String& other) const
        {
            return CompareTo(other) <= 0;
        }

        bool String::operator>=(const String& other) const
        {
            return CompareTo(other) >= 0;
        }

        wchar_t String::operator[](size_t index) const
        {
            size_t len = Length();
            if (index >= len) {
                return L'\0';
            }
            return this->Data()[index];
        }

        wchar_t& String::operator[](size_t index)
        {
            static wchar_t dummy = L'\0';
            size_t len = Length();
            if (index >= len) {
                return dummy;
            }
            return m_buffer[index];
        }

        String::operator LPCWSTR() const noexcept
        {
            return Data();
        }

        String String::Format(PCWSTR format, ...)
        {
            if (format == nullptr) {
                return String();
            }

            va_list args;
            va_start(args, format);

            int needed = _vscwprintf(format, args);
            if (needed < 0) {
                va_end(args);
                return String();
            }

            wchar_t* buffer = new wchar_t[needed + 1];
            vswprintf_s(buffer, needed + 1, format, args);
            va_end(args);

            String result(buffer);
            delete[] buffer;

            return result;
        }

        bool String::IsNullOrEmpty(const String& str)
        {
            return str.IsEmpty();
        }

        String String::Join(const Collections::List<String>& values, PCWSTR separator)
        {
            String result;

            if (values.Length() == 0) {
                return result;
            }

            size_t totalLength = 0;
            size_t separatorLength = separator ? CalculateLength(separator) : 0;

            for (size_t i = 0; i < values.Length(); ++i) {
                totalLength += values[i].Length();
                if (i < values.Length() - 1 && separatorLength > 0) {
                    totalLength += separatorLength;
                }
            }

            result.m_buffer.Reserve(totalLength + 1);

            for (size_t i = 0; i < values.Length(); ++i) {
                const String& value = values[i];
                result.Append(value.Data());

                if (i < values.Length() - 1 && separatorLength > 0) {
                    result.Append(separator);
                }
            }

            return result;
        }

        size_t String::CalculateLength(PCWSTR str)
        {
            if (str == nullptr) {
                return 0;
            }

            size_t length = 0;
            while (str[length] != L'\0') {
                ++length;
            }

            return length;
        }

        void String::EnsureCapacity(size_t newCapacity)
        {
            if (newCapacity > m_buffer.Capacity()) {
                m_buffer.Reserve(newCapacity);
            }
        }

        void String::UpdateNullTerminator()
        {
            if (m_buffer.Length() == 0 || m_buffer[m_buffer.Length() - 1] != L'\0') {
                m_buffer.Add(L'\0');
            }
        }

        void String::InternalAppend(PCWSTR value, size_t length)
        {
            if (value == nullptr || length == 0) {
                return;
            }

            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            for (size_t i = 0; i < length; ++i) {
                m_buffer.Add(value[i]);
            }

            m_buffer.Add(L'\0');
        }

        void String::Append(wchar_t ch)
        {
            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }
            m_buffer.Add(ch);
            m_buffer.Add(L'\0');
        }

        String String::operator+(wchar_t ch) const
        {
            String result = *this;
            result.Append(ch);
            return result;
        }

        String& String::operator+=(wchar_t ch)
        {
            Append(ch);
            return *this;
        }
    } // namespace Text
} // namespace CppSharp
