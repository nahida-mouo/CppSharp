#include "Converter.h"
#include "Collections/List.h"
#include "Exceptions/ArgumentException.h"
#include "Exceptions/InvalidOperationException.h"
#include <cwchar>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <algorithm>

#undef max
#undef min

namespace CppSharp {
    // 辅助函数实现
    bool Converter::TryParseInt(const wchar_t* str, long long& result, int base) {
        if (!str || !*str) return false;

        wchar_t* endPtr = nullptr;
        errno = 0;
        result = wcstoll(str, &endPtr, base);

        if (errno == ERANGE) return false;
        if (endPtr == str) return false;
        while (*endPtr == L' ' || *endPtr == L'\t') endPtr++;
        return *endPtr == L'\0';
    }

    bool Converter::TryParseUInt(const wchar_t* str, unsigned long long& result, int base) {
        if (!str || !*str) return false;

        wchar_t* endPtr = nullptr;
        errno = 0;
        result = wcstoull(str, &endPtr, base);

        if (errno == ERANGE) return false;
        if (endPtr == str) return false;
        while (*endPtr == L' ' || *endPtr == L'\t') endPtr++;
        return *endPtr == L'\0';
    }

    bool Converter::TryParseFloat(const wchar_t* str, double& result) {
        if (!str || !*str) return false;

        wchar_t* endPtr = nullptr;
        errno = 0;
        result = wcstod(str, &endPtr);

        if (errno == ERANGE) return false;
        if (endPtr == str) return false;
        while (*endPtr == L' ' || *endPtr == L'\t') endPtr++;
        return *endPtr == L'\0';
    }

    bool Converter::TryParseBool(const wchar_t* str, bool& result) {
        if (!str) return false;

        Text::String s(str);
        s = s.Trim().ToLower();

        if (s == L"true" || s == L"1" || s == L"yes" || s == L"on") {
            result = true;
            return true;
        }
        if (s == L"false" || s == L"0" || s == L"no" || s == L"off") {
            result = false;
            return true;
        }

        return false;
    }

    Text::String Converter::IntToString(long long value, int base) {
        if (base < 2 || base > 36) base = 10;

        wchar_t buffer[65];
        _i64tow_s(value, buffer, 65, base);
        return Text::String(buffer);
    }

    Text::String Converter::UIntToString(unsigned long long value, int base) {
        if (base < 2 || base > 36) base = 10;

        wchar_t buffer[65];
        _ui64tow_s(value, buffer, 65, base);
        return Text::String(buffer);
    }

    Text::String Converter::FloatToString(double value, int precision) {
        if (precision < 0) precision = 15;
        if (precision > 30) precision = 30;

        wchar_t format[32];
        swprintf_s(format, 32, L"%%.%dlg", precision);

        wchar_t buffer[256];
        swprintf_s(buffer, 256, format, value);

        return Text::String(buffer);
    }

    wchar_t Converter::HexDigitToChar(int digit) {
        if (digit >= 0 && digit <= 9) return L'0' + digit;
        if (digit >= 10 && digit <= 15) return L'A' + (digit - 10);
        return L'0';
    }

    int Converter::CharToHexDigit(wchar_t ch) {
        if (ch >= L'0' && ch <= L'9') return ch - L'0';
        if (ch >= L'A' && ch <= L'F') return 10 + (ch - L'A');
        if (ch >= L'a' && ch <= L'f') return 10 + (ch - L'a');
        return -1;
    }

    // 字符串转换方法
    bool Converter::ToBoolean(const Text::String& value) {
        bool result = false;
        if (!ToBoolean(value, result)) {
            throw ArgumentException(L"Invalid boolean string");
        }
        return result;
    }

    bool Converter::ToBoolean(const Text::String& value, bool& result) {
        return TryParseBool(value.Data(), result);
    }

    byte Converter::ToByte(const Text::String& value) {
        byte result = 0;
        if (!ToByte(value, result)) {
            throw ArgumentException(L"Invalid byte string");
        }
        return result;
    }

    byte Converter::ToByte(const Text::String& value, byte& result) {
        long long temp = 0;
        if (!TryParseInt(value.Data(), temp)) {
            return false;
        }
        if (temp < 0 || temp > 255) {
            return false;
        }
        result = static_cast<byte>(temp);
        return true;
    }

    short Converter::ToInt16(const Text::String& value) {
        short result = 0;
        if (!ToInt16(value, result)) {
            throw ArgumentException(L"Invalid Int16 string");
        }
        return result;
    }

    short Converter::ToInt16(const Text::String& value, short& result) {
        long long temp = 0;
        if (!TryParseInt(value.Data(), temp)) {
            return false;
        }
        if (temp < std::numeric_limits<short>::min() || temp > std::numeric_limits<short>::max()) {
            return false;
        }
        result = static_cast<short>(temp);
        return true;
    }

    int Converter::ToInt32(const Text::String& value) {
        int result = 0;
        if (!ToInt32(value, result)) {
            throw ArgumentException(L"Invalid Int32 string");
        }
        return result;
    }

    int Converter::ToInt32(const Text::String& value, int& result) {
        long long temp = 0;
        if (!TryParseInt(value.Data(), temp)) {
            return false;
        }
        if (temp < std::numeric_limits<int>::min() || temp > std::numeric_limits<int>::max()) {
            return false;
        }
        result = static_cast<int>(temp);
        return true;
    }

    long long Converter::ToInt64(const Text::String& value) {
        long long result = 0;
        if (!ToInt64(value, result)) {
            throw ArgumentException(L"Invalid Int64 string");
        }
        return result;
    }

    long long Converter::ToInt64(const Text::String& value, long long& result) {
        return TryParseInt(value.Data(), result);
    }

    unsigned short Converter::ToUInt16(const Text::String& value) {
        unsigned short result = 0;
        if (!ToUInt16(value, result)) {
            throw ArgumentException(L"Invalid UInt16 string");
        }
        return result;
    }

    unsigned short Converter::ToUInt16(const Text::String& value, unsigned short& result) {
        unsigned long long temp = 0;
        if (!TryParseUInt(value.Data(), temp)) {
            return false;
        }
        if (temp > std::numeric_limits<unsigned short>::max()) {
            return false;
        }
        result = static_cast<unsigned short>(temp);
        return true;
    }

    unsigned int Converter::ToUInt32(const Text::String& value) {
        unsigned int result = 0;
        if (!ToUInt32(value, result)) {
            throw ArgumentException(L"Invalid UInt32 string");
        }
        return result;
    }

    unsigned int Converter::ToUInt32(const Text::String& value, unsigned int& result) {
        unsigned long long temp = 0;
        if (!TryParseUInt(value.Data(), temp)) {
            return false;
        }
        if (temp > std::numeric_limits<unsigned int>::max()) {
            return false;
        }
        result = static_cast<unsigned int>(temp);
        return true;
    }

    unsigned long long Converter::ToUInt64(const Text::String& value) {
        unsigned long long result = 0;
        if (!ToUInt64(value, result)) {
            throw ArgumentException(L"Invalid UInt64 string");
        }
        return result;
    }

    unsigned long long Converter::ToUInt64(const Text::String& value, unsigned long long& result) {
        return TryParseUInt(value.Data(), result);
    }

    float Converter::ToSingle(const Text::String& value) {
        float result = 0.0f;
        if (!ToSingle(value, result)) {
            throw ArgumentException(L"Invalid Single string");
        }
        return result;
    }

    float Converter::ToSingle(const Text::String& value, float& result) {
        double temp = 0.0;
        if (!TryParseFloat(value.Data(), temp)) {
            return false;
        }
        if (temp < -std::numeric_limits<float>::max() || temp > std::numeric_limits<float>::max()) {
            return false;
        }
        result = static_cast<float>(temp);
        return true;
    }

    double Converter::ToDouble(const Text::String& value) {
        double result = 0.0;
        if (!ToDouble(value, result)) {
            throw ArgumentException(L"Invalid Double string");
        }
        return result;
    }

    double Converter::ToDouble(const Text::String& value, double& result) {
        return TryParseFloat(value.Data(), result);
    }

    // 基础类型转换
    Text::String Converter::ToString(bool value) {
        return value ? Text::String(L"True") : Text::String(L"False");
    }

    Text::String Converter::ToString(byte value) {
        return IntToString(value);
    }

    Text::String Converter::ToString(short value) {
        return IntToString(value);
    }

    Text::String Converter::ToString(int value) {
        return IntToString(value);
    }

    Text::String Converter::ToString(long long value) {
        return IntToString(value);
    }

    Text::String Converter::ToString(unsigned short value) {
        return UIntToString(value);
    }

    Text::String Converter::ToString(unsigned int value) {
        return UIntToString(value);
    }

    Text::String Converter::ToString(unsigned long long value) {
        return UIntToString(value);
    }

    Text::String Converter::ToString(float value) {
        return FloatToString(value, 7);
    }

    Text::String Converter::ToString(double value) {
        return FloatToString(value, 15);
    }

    Text::String Converter::ToString(const wchar_t* value) {
        return Text::String(value);
    }

    Text::String Converter::ToString(const char* value) {
        // 将ANSI字符串转换为宽字符串
        if (!value) return Text::String();

        size_t len = strlen(value);
        if (len == 0) return Text::String();

        wchar_t* buffer = new wchar_t[len + 1];
        size_t converted = 0;
        mbstowcs_s(&converted, buffer, len + 1, value, len);
        Text::String result(buffer);
        delete[] buffer;
        return result;
    }

    // 类型间转换
    byte Converter::ToByte(int value) {
        if (value < 0 || value > 255) {
            throw InvalidOperationException(L"Value out of byte range");
        }
        return static_cast<byte>(value);
    }

    short Converter::ToInt16(int value) {
        if (value < std::numeric_limits<short>::min() || value > std::numeric_limits<short>::max()) {
            throw InvalidOperationException(L"Value out of Int16 range");
        }
        return static_cast<short>(value);
    }

    int Converter::ToInt32(long long value) {
        if (value < std::numeric_limits<int>::min() || value > std::numeric_limits<int>::max()) {
            throw InvalidOperationException(L"Value out of Int32 range");
        }
        return static_cast<int>(value);
    }

    long long Converter::ToInt64(double value) {
        if (value < static_cast<double>(std::numeric_limits<long long>::min()) ||
            value > static_cast<double>(std::numeric_limits<long long>::max())) {
            throw InvalidOperationException(L"Value out of Int64 range");
        }
        return static_cast<long long>(value);
    }

    unsigned short Converter::ToUInt16(unsigned int value) {
        if (value > std::numeric_limits<unsigned short>::max()) {
            throw InvalidOperationException(L"Value out of UInt16 range");
        }
        return static_cast<unsigned short>(value);
    }

    unsigned int Converter::ToUInt32(unsigned long long value) {
        if (value > std::numeric_limits<unsigned int>::max()) {
            throw InvalidOperationException(L"Value out of UInt32 range");
        }
        return static_cast<unsigned int>(value);
    }

    float Converter::ToSingle(double value) {
        if (value < -std::numeric_limits<float>::max() || value > std::numeric_limits<float>::max()) {
            throw InvalidOperationException(L"Value out of Single range");
        }
        return static_cast<float>(value);
    }

    double Converter::ToDouble(float value) {
        return static_cast<double>(value);
    }

    // 检查转换是否可能
    bool Converter::IsNumeric(const Text::String& value) {
        double temp = 0.0;
        return TryParseFloat(value.Data(), temp);
    }

    bool Converter::IsInteger(const Text::String& value) {
        long long temp = 0;
        return TryParseInt(value.Data(), temp);
    }

    bool Converter::IsFloat(const Text::String& value) {
        double temp = 0.0;
        if (!TryParseFloat(value.Data(), temp)) {
            return false;
        }
        // 检查是否包含小数点或科学计数法
        const wchar_t* str = value.Data();
        while (*str) {
            if (*str == L'.' || *str == L'e' || *str == L'E') {
                return true;
            }
            str++;
        }
        return false;
    }

    bool Converter::IsBoolean(const Text::String& value) {
        bool temp = false;
        return TryParseBool(value.Data(), temp);
    }

    // 进制转换
    Text::String Converter::ToBase64String(const byte* bytes, int length) {
        if (!bytes || length <= 0) return Text::String();

        static const char* base64_chars =
            "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
            "abcdefghijklmnopqrstuvwxyz"
            "0123456789+/";

        Text::String result;
        int i = 0;
        int j = 0;
        unsigned char char_array_3[3];
        unsigned char char_array_4[4];

        while (length--) {
            char_array_3[i++] = *(bytes++);
            if (i == 3) {
                char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
                char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
                char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
                char_array_4[3] = char_array_3[2] & 0x3f;

                for (i = 0; i < 4; i++) {
                    result += base64_chars[char_array_4[i]];
                }
                i = 0;
            }
        }

        if (i) {
            for (j = i; j < 3; j++) {
                char_array_3[j] = '\0';
            }

            char_array_4[0] = (char_array_3[0] & 0xfc) >> 2;
            char_array_4[1] = ((char_array_3[0] & 0x03) << 4) + ((char_array_3[1] & 0xf0) >> 4);
            char_array_4[2] = ((char_array_3[1] & 0x0f) << 2) + ((char_array_3[2] & 0xc0) >> 6);
            char_array_4[3] = char_array_3[2] & 0x3f;

            for (j = 0; j < i + 1; j++) {
                result += base64_chars[char_array_4[j]];
            }

            while (i++ < 3) {
                result += '=';
            }
        }

        return result;
    }

    Collections::List<byte> Converter::FromBase64String(const Text::String& base64) {
        Collections::List<byte> result;
        if (base64.IsEmpty()) return result;

        static const int base64_index[256] = {
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,62,-1,-1,-1,63,
            52,53,54,55,56,57,58,59,60,61,-1,-1,-1,-1,-1,-1,
            -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,
            15,16,17,18,19,20,21,22,23,24,25,-1,-1,-1,-1,-1,
            -1,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,
            41,42,43,44,45,46,47,48,49,50,51,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
            -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1
        };

        const wchar_t* str = base64.Data();
        int len = base64.Length();
        int i = 0;
        int j = 0;
        unsigned char char_array_4[4], char_array_3[3];

        while (len-- && str[i] != '=') {
            char_array_4[j++] = static_cast<unsigned char>(str[i]);
            if (j == 4) {
                for (j = 0; j < 4; j++) {
                    char_array_4[j] = static_cast<unsigned char>(base64_index[char_array_4[j]]);
                }

                char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
                char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
                char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

                for (j = 0; j < 3; j++) {
                    result.Add(char_array_3[j]);
                }
                j = 0;
            }
            i++;
        }

        if (j) {
            for (int k = j; k < 4; k++) {
                char_array_4[k] = 0;
            }

            for (int k = 0; k < 4; k++) {
                char_array_4[k] = static_cast<unsigned char>(base64_index[char_array_4[k]]);
            }

            char_array_3[0] = (char_array_4[0] << 2) + ((char_array_4[1] & 0x30) >> 4);
            char_array_3[1] = ((char_array_4[1] & 0xf) << 4) + ((char_array_4[2] & 0x3c) >> 2);
            char_array_3[2] = ((char_array_4[2] & 0x3) << 6) + char_array_4[3];

            for (int k = 0; k < j - 1; k++) {
                result.Add(char_array_3[k]);
            }
        }

        return result;
    }

    Text::String Converter::ToHexString(const byte* bytes, int length) {
        if (!bytes || length <= 0) return Text::String();

        Text::String result;
        result.Reserve(length * 2);

        for (int i = 0; i < length; i++) {
            byte b = bytes[i];
            result += HexDigitToChar((b >> 4) & 0x0F);
            result += HexDigitToChar(b & 0x0F);
        }

        return result;
    }

    Collections::List<byte> Converter::FromHexString(const Text::String& hex) {
        Collections::List<byte> result;
        if (hex.IsEmpty()) return result;

        const wchar_t* str = hex.Data();
        int len = hex.Length();

        // 如果长度是奇数，忽略最后一个字符
        if (len % 2 != 0) len--;

        for (int i = 0; i < len; i += 2) {
            int high = CharToHexDigit(str[i]);
            int low = CharToHexDigit(str[i + 1]);

            if (high == -1 || low == -1) {
                // 无效的十六进制字符
                result.Clear();
                return result;
            }

            byte b = static_cast<byte>((high << 4) | low);
            result.Add(b);
        }

        return result;
    }

    Text::String Converter::ToUnicode(const Text::AString& ansi) {
        if (ansi.IsEmpty()) return Text::String();

        const char* src = ansi.Data();
        int src_len = ansi.Length();

        // 计算所需缓冲区大小
        int required_size = MultiByteToWideChar(CP_ACP, 0, src, src_len, nullptr, 0);
        if (required_size <= 0) return Text::String();

        wchar_t* buffer = new wchar_t[required_size + 1];
        MultiByteToWideChar(CP_ACP, 0, src, src_len, buffer, required_size);
        buffer[required_size] = L'\0';

        Text::String result(buffer);
        delete[] buffer;
        return result;
    }

    Text::AString Converter::ToAnsi(const Text::String& unicode) {
        if (unicode.IsEmpty()) return Text::AString();

        const wchar_t* src = unicode.Data();
        int src_len = unicode.Length();

        // 计算所需缓冲区大小
        int required_size = WideCharToMultiByte(CP_ACP, 0, src, src_len, nullptr, 0, nullptr, nullptr);
        if (required_size <= 0) return Text::AString();

        char* buffer = new char[required_size + 1];
        WideCharToMultiByte(CP_ACP, 0, src, src_len, buffer, required_size, nullptr, nullptr);
        buffer[required_size] = '\0';

        Text::AString result(buffer);
        delete[] buffer;
        return result;
    }

    short Converter::SwapEndian(short value) {
        return ((value & 0xFF) << 8) | ((value >> 8) & 0xFF);
    }

    int Converter::SwapEndian(int value) {
        return ((value & 0xFF) << 24) |
            ((value & 0xFF00) << 8) |
            ((value >> 8) & 0xFF00) |
            ((value >> 24) & 0xFF);
    }

    long long Converter::SwapEndian(long long value) {
        return ((value & 0xFFLL) << 56) |
            ((value & 0xFF00LL) << 40) |
            ((value & 0xFF0000LL) << 24) |
            ((value & 0xFF000000LL) << 8) |
            ((value >> 8) & 0xFF000000LL) |
            ((value >> 24) & 0xFF0000LL) |
            ((value >> 40) & 0xFF00LL) |
            ((value >> 56) & 0xFFLL);
    }

    unsigned short Converter::SwapEndian(unsigned short value) {
        return static_cast<unsigned short>(((value & 0xFF) << 8) | ((value >> 8) & 0xFF));
    }

    unsigned int Converter::SwapEndian(unsigned int value) {
        return ((value & 0xFF) << 24) |
            ((value & 0xFF00) << 8) |
            ((value >> 8) & 0xFF00) |
            ((value >> 24) & 0xFF);
    }

    unsigned long long Converter::SwapEndian(unsigned long long value) {
        return ((value & 0xFFULL) << 56) |
            ((value & 0xFF00ULL) << 40) |
            ((value & 0xFF0000ULL) << 24) |
            ((value & 0xFF000000ULL) << 8) |
            ((value >> 8) & 0xFF000000ULL) |
            ((value >> 24) & 0xFF0000ULL) |
            ((value >> 40) & 0xFF00ULL) |
            ((value >> 56) & 0xFFULL);
    }

    float Converter::SwapEndian(float value) {
        union {
            float f;
            unsigned int i;
        } u;
        u.f = value;
        u.i = SwapEndian(u.i);
        return u.f;
    }

    double Converter::SwapEndian(double value) {
        union {
            double d;
            unsigned long long i;
        } u;
        u.d = value;
        u.i = SwapEndian(u.i);
        return u.d;
    }
}
