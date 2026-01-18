#pragma once

#include "Text/String.h"
#include "Text/AString.h"
#include "SharpTypes.h"
#include <cmath>

namespace CppSharp {
    class Converter
    {
    public:
        // 字符串转换
        static bool ToBoolean(const Text::String& value);
        static bool ToBoolean(const Text::String& value, bool& result);
        
        static byte ToByte(const Text::String& value);
        static byte ToByte(const Text::String& value, byte& result);
        
        static short ToInt16(const Text::String& value);
        static short ToInt16(const Text::String& value, short& result);
        
        static int ToInt32(const Text::String& value);
        static int ToInt32(const Text::String& value, int& result);
        
        static long long ToInt64(const Text::String& value);
        static long long ToInt64(const Text::String& value, long long& result);
        
        static unsigned short ToUInt16(const Text::String& value);
        static unsigned short ToUInt16(const Text::String& value, unsigned short& result);
        
        static unsigned int ToUInt32(const Text::String& value);
        static unsigned int ToUInt32(const Text::String& value, unsigned int& result);
        
        static unsigned long long ToUInt64(const Text::String& value);
        static unsigned long long ToUInt64(const Text::String& value, unsigned long long& result);
        
        static float ToSingle(const Text::String& value);
        static float ToSingle(const Text::String& value, float& result);
        
        static double ToDouble(const Text::String& value);
        static double ToDouble(const Text::String& value, double& result);
        
        // 基础类型转换
        static Text::String ToString(bool value);
        static Text::String ToString(byte value);
        static Text::String ToString(short value);
        static Text::String ToString(int value);
        static Text::String ToString(long long value);
        static Text::String ToString(unsigned short value);
        static Text::String ToString(unsigned int value);
        static Text::String ToString(unsigned long long value);
        static Text::String ToString(float value);
        static Text::String ToString(double value);
        static Text::String ToString(const wchar_t* value);
        static Text::String ToString(const char* value);
        
        // 类型间转换
        static byte ToByte(int value);
        static short ToInt16(int value);
        static int ToInt32(long long value);
        static long long ToInt64(double value);
        
        static unsigned short ToUInt16(unsigned int value);
        static unsigned int ToUInt32(unsigned long long value);
        
        static float ToSingle(double value);
        static double ToDouble(float value);
        
        // 检查转换是否可能
        static bool IsNumeric(const Text::String& value);
        static bool IsInteger(const Text::String& value);
        static bool IsFloat(const Text::String& value);
        static bool IsBoolean(const Text::String& value);
        
        // 进制转换
        static Text::String ToBase64String(const byte* bytes, int length);
        static Collections::List<byte> FromBase64String(const Text::String& base64);
        
        static Text::String ToHexString(const byte* bytes, int length);
        static Collections::List<byte> FromHexString(const Text::String& hex);
        
        // 字符编码转换
        static Text::String ToUnicode(const Text::AString& ansi);
        static Text::AString ToAnsi(const Text::String& unicode);
        
        // 字节序转换
        static short SwapEndian(short value);
        static int SwapEndian(int value);
        static long long SwapEndian(long long value);
        static unsigned short SwapEndian(unsigned short value);
        static unsigned int SwapEndian(unsigned int value);
        static unsigned long long SwapEndian(unsigned long long value);
        static float SwapEndian(float value);
        static double SwapEndian(double value);
        
    private:
        // 辅助函数
        static bool TryParseInt(const wchar_t* str, long long& result, int base = 10);
        static bool TryParseUInt(const wchar_t* str, unsigned long long& result, int base = 10);
        static bool TryParseFloat(const wchar_t* str, double& result);
        static bool TryParseBool(const wchar_t* str, bool& result);
        
        static Text::String IntToString(long long value, int base = 10);
        static Text::String UIntToString(unsigned long long value, int base = 10);
        static Text::String FloatToString(double value, int precision = 15);
        
        // 字符转换
        static wchar_t HexDigitToChar(int digit);
        static int CharToHexDigit(wchar_t ch);
    };
}
