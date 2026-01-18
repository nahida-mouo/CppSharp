#include "AString.h"
#include <Windows.h>
#include <cctype>
#include <cstdarg>
#include <cstring>
#include <stdio.h>

namespace CppSharp {
    namespace Text {

        AString::AString() : m_buffer()
        {
            m_buffer.Add('\0');
        }

        AString::AString(PCSTR initialValue) : m_buffer()
        {
            if (initialValue != nullptr) {
                size_t length = CalculateLength(initialValue);
                if (length > 0) {
                    m_buffer.Reserve(length + 1);
                    for (size_t i = 0; i < length; ++i) {
                        m_buffer.Add(initialValue[i]);
                    }
                }

                m_buffer.Add('\0');
            }
            else {
                m_buffer.Add('\0');
            }
        }

        AString::AString(const char* initialValue, size_t length) : m_buffer()
        {
            if (initialValue != nullptr && length > 0) {
                m_buffer.Reserve(length + 1);
                for (size_t i = 0; i < length; ++i) {
                    m_buffer.Add(initialValue[i]);
                }

                m_buffer.Add('\0');
            }
            else {
                m_buffer.Add('\0');
            }
        }

        AString::AString(const AString& other) : m_buffer(other.m_buffer)
        {

        }

        AString::AString(AString&& other) noexcept : m_buffer(std::move(other.m_buffer))
        {

        }

        AString::~AString()
        {

        }

        size_t AString::Length() const noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Length() - 1 : 0;
        }

        bool AString::IsEmpty() const noexcept
        {
            return Length() == 0;
        }

        const char* AString::Data() const noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Data() : "";
        }

        char* AString::Data() noexcept
        {
            return m_buffer.Length() > 0 ? m_buffer.Data() : const_cast<char*>("");
        }

        void AString::Clear()
        {
            m_buffer.Clear();
            m_buffer.Add('\0');
        }

        void AString::Append(PCSTR value)
        {
            if (value == nullptr || value[0] == '\0') {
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

            m_buffer.Add('\0');
        }

        void AString::Append(const AString& value)
        {
            if (value.IsEmpty()) {
                return;
            }

            if (m_buffer.Length() > 0) {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            const char* valueData = value.Data();
            size_t valueLength = value.Length();
            for (size_t i = 0; i < valueLength; ++i) {
                m_buffer.Add(valueData[i]);
            }

            m_buffer.Add('\0');
        }

        int AString::CompareTo(const AString& other) const
        {
            const char* thisData = Data();
            const char* otherData = other.Data();

            if (thisData == nullptr && otherData == nullptr) {
                return 0;
            }
            if (thisData == nullptr) {
                return -1;
            }
            if (otherData == nullptr) {
                return 1;
            }

            return strcmp(thisData, otherData);
        }

        bool AString::Equals(const AString& other) const
        {
            return CompareTo(other) == 0;
        }

        AString AString::ToUpper() const
        {
            AString result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const char* data = Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                result.m_buffer.Add(toupper(static_cast<unsigned char>(data[i])));
            }
            result.m_buffer.Add('\0');

            return result;
        }

        AString AString::ToLower() const
        {
            AString result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const char* data = Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                result.m_buffer.Add(tolower(static_cast<unsigned char>(data[i])));
            }
            result.m_buffer.Add('\0');

            return result;
        }

        AString AString::Substring(size_t start, size_t length) const
        {
            AString result;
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

            const char* data = Data();

            if (result.m_buffer.Length() > 0) {
                result.m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            result.m_buffer.Reserve(actualLength + 1);

            for (size_t i = 0; i < actualLength; ++i) {
                result.m_buffer.Add(data[start + i]);
            }
            result.m_buffer.Add('\0');

            return result;
        }

        AString AString::Substring(size_t start) const {
            return Substring(start, Length() - start);
        }

        bool AString::Contains(PCSTR value) const
        {
            if (value == nullptr || value[0] == '\0') {
                return true;
            }

            const char* thisData = Data();
            if (thisData == nullptr || thisData[0] == '\0') {
                return false;
            }

            return strstr(thisData, value) != nullptr;
        }

        bool AString::Contains(const AString& value) const
        {
            return Contains(value.Data());
        }

        int AString::IndexOf(char ch) const
        {
            return IndexOf(ch, 0);
        }

        int AString::IndexOf(char ch, size_t startIndex) const
        {
            size_t len = Length();
            if (startIndex >= len) {
                return -1;
            }

            const char* data = Data();
            for (size_t i = startIndex; i < len; ++i) {
                if (data[i] == ch) {
                    return static_cast<int>(i);
                }
            }

            return -1;
        }

        int AString::IndexOf(PCSTR value) const
        {
            if (value == nullptr || value[0] == '\0') {
                return 0;
            }

            const char* thisData = Data();
            if (thisData == nullptr || thisData[0] == '\0') {
                return -1;
            }

            const char* found = strstr(thisData, value);
            if (found == nullptr) {
                return -1;
            }

            return static_cast<int>(found - thisData);
        }

        int AString::LastIndexOf(char ch) const
        {
            size_t len = Length();
            if (len == 0) {
                return -1;
            }

            return LastIndexOf(ch, len - 1);
        }

        int AString::LastIndexOf(char ch, size_t startIndex) const
        {
            size_t len = Length();
            if (len == 0 || startIndex >= len) {
                return -1;
            }

            const char* data = Data();
            for (size_t i = startIndex + 1; i > 0; --i) {
                if (data[i - 1] == ch) {
                    return static_cast<int>(i - 1);
                }
            }

            return -1;
        }

        AString AString::Replace(char oldChar, char newChar) const
        {
            AString result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const char* data = Data();
            result.m_buffer.Reserve(len + 1);

            for (size_t i = 0; i < len; ++i) {
                char c = data[i];
                result.m_buffer.Add(c == oldChar ? newChar : c);
            }
            result.m_buffer.Add('\0');

            return result;
        }

        AString AString::Replace(PCSTR oldValue, PCSTR newValue) const
        {
            AString result;
            const char* thisData = Data();

            if (oldValue == nullptr || oldValue[0] == '\0') {
                result = *this;
                return result;
            }

            const char* found = strstr(thisData, oldValue);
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

        AString AString::Trim() const
        {
            return TrimStart().TrimEnd();
        }

        AString AString::TrimStart() const
        {
            AString result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const char* data = Data();
            size_t start = 0;

            while (start < len && isspace(static_cast<unsigned char>(data[start]))) {
                ++start;
            }

            if (start >= len) {
                return result;
            }

            return Substring(start, len - start);
        }

        AString AString::TrimEnd() const
        {
            AString result;
            size_t len = Length();
            if (len == 0) {
                return result;
            }

            const char* data = Data();
            size_t end = len;

            while (end > 0 && isspace(static_cast<unsigned char>(data[end - 1]))) {
                --end;
            }

            if (end == 0) {
                return result;
            }

            return Substring(0, end);
        }

        Collections::List<AString> AString::Split(char separator) const
        {
            Collections::List<AString> result;
            size_t len = Length();
            if (len == 0) {
                result.Add(AString());
                return result;
            }

            const char* data = Data();
            size_t start = 0;

            for (size_t i = 0; i <= len; ++i) {
                if (i == len || data[i] == separator) {
                    size_t partLength = i - start;
                    if (partLength > 0 || (i > 0 && data[i - 1] == separator)) {
                        result.Add(Substring(start, partLength));
                    }
                    start = i + 1;
                }
            }

            return result;
        }

        bool AString::StartsWith(PCSTR value) const
        {
            if (value == nullptr || value[0] == '\0') {
                return true;
            }

            const char* thisData = Data();
            if (thisData == nullptr) {
                return false;
            }

            size_t valueLen = CalculateLength(value);
            if (valueLen > Length()) {
                return false;
            }

            return strncmp(thisData, value, valueLen) == 0;
        }

        bool AString::EndsWith(PCSTR value) const
        {
            if (value == nullptr || value[0] == '\0') {
                return true;
            }

            const char* thisData = Data();
            if (thisData == nullptr) {
                return false;
            }

            size_t thisLen = Length();
            size_t valueLen = CalculateLength(value);
            if (valueLen > thisLen) {
                return false;
            }

            return strncmp(thisData + thisLen - valueLen, value, valueLen) == 0;
        }

        AString& AString::operator=(const AString& other)
        {
            if (this != &other) {
                m_buffer = other.m_buffer;
            }
            return *this;
        }

        AString& AString::operator=(AString&& other) noexcept
        {
            if (this != &other) {
                m_buffer = std::move(other.m_buffer);
            }
            return *this;
        }

        AString& AString::operator=(PCSTR other)
        {
            Clear();
            if (other != nullptr) {
                Append(other);
            }
            return *this;
        }

        AString AString::operator+(const AString& other) const
        {
            AString result = *this;
            result.Append(other);
            return result;
        }

        AString AString::operator+(PCSTR other) const
        {
            AString result = *this;
            result.Append(other);
            return result;
        }

        AString& AString::operator+=(const AString& other)
        {
            Append(other);
            return *this;
        }

        AString& AString::operator+=(PCSTR other)
        {
            Append(other);
            return *this;
        }

        bool AString::operator==(const AString& other) const
        {
            return Equals(other);
        }

        bool AString::operator==(PCSTR other) const
        {
            if (other == nullptr) {
                return IsEmpty();
            }

            const char* thisData = Data();
            if (thisData == nullptr) {
                return other[0] == '\0';
            }

            return strcmp(thisData, other) == 0;
        }

        bool AString::operator!=(const AString& other) const
        {
            return !Equals(other);
        }

        bool AString::operator!=(PCSTR other) const
        {
            return !(*this == other);
        }

        bool AString::operator<(const AString& other) const
        {
            return CompareTo(other) < 0;
        }

        bool AString::operator>(const AString& other) const
        {
            return CompareTo(other) > 0;
        }

        bool AString::operator<=(const AString& other) const
        {
            return CompareTo(other) <= 0;
        }

        bool AString::operator>=(const AString& other) const
        {
            return CompareTo(other) >= 0;
        }

        char AString::operator[](size_t index) const
        {
            size_t len = Length();
            if (index >= len) {
                return '\0';
            }
            return Data()[index];
        }

        char& AString::operator[](size_t index)
        {
            static char dummy = '\0';
            size_t len = Length();
            if (index >= len) {
                return dummy;
            }
            return m_buffer[index];
        }

        AString::operator LPCSTR() const noexcept
        {
            return Data();
        }

        AString AString::Format(PCSTR format, ...)
        {
            if (format == nullptr) {
                return AString();
            }

            va_list args;
            va_start(args, format);

            int neededSize = _vscprintf(format, args);
            if (neededSize < 0) {
                va_end(args);
                return AString();
            }

            size_t bufferSize = static_cast<size_t>(neededSize) + 1;
            char* buffer = new char[bufferSize];

            int result = vsprintf_s(buffer, bufferSize, format, args);
            va_end(args);

            if (result < 0) {
                delete[] buffer;
                return AString();
            }

            AString str(buffer);
            delete[] buffer;

            return str;
        }

        bool AString::IsNullOrEmpty(const AString& str)
        {
            return str.IsEmpty();
        }

        AString AString::Join(const Collections::List<AString>& values, PCSTR separator)
        {
            AString result;
            if (values.Length() == 0) {
                return result;
            }

            size_t separatorLength = separator ? CalculateLength(separator) : 0;

            size_t totalLength = 0;
            for (size_t i = 0; i < values.Length(); ++i) {
                totalLength += values[i].Length();
            }

            if (separatorLength > 0 && values.Length() > 1) {
                totalLength += separatorLength * (values.Length() - 1);
            }

            result.m_buffer.Reserve(totalLength + 1);

            for (size_t i = 0; i < values.Length(); ++i) {
                if (i > 0 && separatorLength > 0) {
                    result.InternalAppend(separator, separatorLength);
                }

                const AString& value = values[i];
                if (!value.IsEmpty()) {
                    result.InternalAppend(value.Data(), value.Length());
                }
            }

            result.UpdateNullTerminator();

            return result;
        }

        void AString::EnsureCapacity(size_t newCapacity)
        {
            if (newCapacity > m_buffer.Capacity()) {
                m_buffer.Reserve(newCapacity);
            }
        }

        void AString::UpdateNullTerminator()
        {
            if (m_buffer.Length() == 0) {
                m_buffer.Add('\0');
            }
            else {
                if (m_buffer[m_buffer.Length() - 1] != '\0') {
                    m_buffer.Add('\0');
                }
            }
        }

        size_t AString::CalculateLength(PCSTR str)
        {
            if (str == nullptr) {
                return 0;
            }

            size_t length = 0;
            while (str[length] != '\0') {
                ++length;
            }

            return length;
        }

        void AString::InternalAppend(PCSTR value, size_t length)
        {
            if (value == nullptr || length == 0) {
                return;
            }

            if (m_buffer.Length() > 0 && m_buffer[m_buffer.Length() - 1] == '\0') {
                m_buffer.RemoveAt(m_buffer.Length() - 1);
            }

            for (size_t i = 0; i < length; ++i) {
                m_buffer.Add(value[i]);
            }

            m_buffer.Add('\0');
        }
    } // namespace Text
} // namespace CppSharp
