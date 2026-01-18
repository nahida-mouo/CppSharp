#pragma once

#include "Text/String.h"
#include "ConsoleColor.h"
#include <Windows.h>

namespace CppSharp {
    class Console
    {
    public:
        static void Write(const Text::String& value);
        static void WriteLine(const Text::String& value);
        static void WriteLine();
        
        static void WriteFormat(const wchar_t* format, ...);
        static void WriteLineFormat(const wchar_t* format, ...);
        
        static void Write(const Text::String& value, ConsoleColor foreground);
        static void Write(const Text::String& value, ConsoleColor foreground, ConsoleColor background);
        static void WriteLine(const Text::String& value, ConsoleColor foreground);
        static void WriteLine(const Text::String& value, ConsoleColor foreground, ConsoleColor background);
        
        static ConsoleColor GetForegroundColor();
        static void SetForegroundColor(ConsoleColor color);
        static ConsoleColor GetBackgroundColor();
        static void SetBackgroundColor(ConsoleColor color);
        
        static int GetWindowWidth();
        static int GetWindowHeight();
        static void SetWindowSize(int width, int height);
        static void SetBufferSize(int width, int height);
        
        static void SetCursorPosition(int left, int top);
        static int GetCursorLeft();
        static int GetCursorTop();
        
        static Text::String ReadLine();
        static int Read();
        static Text::String ReadKey();
        static bool KeyAvailable();
        
        static void Clear();
        
        static void Beep();
        static void Beep(int frequency, int duration);
        
        static Text::String GetTitle();
        static void SetTitle(const Text::String& title);
        
        static void SetCursorVisible(bool visible);
        static bool GetCursorVisible();
        
    private:
        static HANDLE GetOutputHandle();
        static HANDLE GetInputHandle();
        static WORD ConvertColorToAttributes(ConsoleColor color);
        static ConsoleColor ConvertAttributesToColor(WORD attributes, bool isForeground);
    };
}
