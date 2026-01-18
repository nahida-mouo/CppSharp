#include "Console.h"
#include <cstdarg>
#include <corecrt_wstdio.h>

namespace CppSharp {

    HANDLE Console::GetOutputHandle()
    {
        static HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        return hConsole;
    }

    HANDLE Console::GetInputHandle()
    {
        static HANDLE hConsole = GetStdHandle(STD_INPUT_HANDLE);
        return hConsole;
    }

    WORD Console::ConvertColorToAttributes(ConsoleColor color)
    {
        switch (color)
        {
        case ConsoleColor::Black: return 0;
        case ConsoleColor::DarkBlue: return FOREGROUND_BLUE;
        case ConsoleColor::DarkGreen: return FOREGROUND_GREEN;
        case ConsoleColor::DarkCyan: return FOREGROUND_GREEN | FOREGROUND_BLUE;
        case ConsoleColor::DarkRed: return FOREGROUND_RED;
        case ConsoleColor::DarkMagenta: return FOREGROUND_RED | FOREGROUND_BLUE;
        case ConsoleColor::DarkYellow: return FOREGROUND_RED | FOREGROUND_GREEN;
        case ConsoleColor::Gray: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
        case ConsoleColor::DarkGray: return 0; // 需要与背景结合
        case ConsoleColor::Blue: return FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case ConsoleColor::Green: return FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case ConsoleColor::Cyan: return FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case ConsoleColor::Red: return FOREGROUND_RED | FOREGROUND_INTENSITY;
        case ConsoleColor::Magenta: return FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        case ConsoleColor::Yellow: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
        case ConsoleColor::White: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
        default: return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
        }
    }

    ConsoleColor Console::ConvertAttributesToColor(WORD attributes, bool isForeground)
    {
        if (isForeground)
        {
            WORD fg = attributes & 0x0F;
            switch (fg)
            {
            case 0: return ConsoleColor::Black;
            case FOREGROUND_BLUE: return ConsoleColor::DarkBlue;
            case FOREGROUND_GREEN: return ConsoleColor::DarkGreen;
            case FOREGROUND_GREEN | FOREGROUND_BLUE: return ConsoleColor::DarkCyan;
            case FOREGROUND_RED: return ConsoleColor::DarkRed;
            case FOREGROUND_RED | FOREGROUND_BLUE: return ConsoleColor::DarkMagenta;
            case FOREGROUND_RED | FOREGROUND_GREEN: return ConsoleColor::DarkYellow;
            case FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE: return ConsoleColor::Gray;
            case FOREGROUND_BLUE | FOREGROUND_INTENSITY: return ConsoleColor::Blue;
            case FOREGROUND_GREEN | FOREGROUND_INTENSITY: return ConsoleColor::Green;
            case FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY: return ConsoleColor::Cyan;
            case FOREGROUND_RED | FOREGROUND_INTENSITY: return ConsoleColor::Red;
            case FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY: return ConsoleColor::Magenta;
            case FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY: return ConsoleColor::Yellow;
            case FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY: return ConsoleColor::White;
            default: return ConsoleColor::Gray;
            }
        }
        else
        {
            WORD bg = (attributes & 0xF0) >> 4;
            switch (bg)
            {
            case 0: return ConsoleColor::Black;
            case BACKGROUND_BLUE: return ConsoleColor::DarkBlue;
            case BACKGROUND_GREEN: return ConsoleColor::DarkGreen;
            case BACKGROUND_GREEN | BACKGROUND_BLUE: return ConsoleColor::DarkCyan;
            case BACKGROUND_RED: return ConsoleColor::DarkRed;
            case BACKGROUND_RED | BACKGROUND_BLUE: return ConsoleColor::DarkMagenta;
            case BACKGROUND_RED | BACKGROUND_GREEN: return ConsoleColor::DarkYellow;
            case BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE: return ConsoleColor::Gray;
            case BACKGROUND_BLUE | BACKGROUND_INTENSITY: return ConsoleColor::Blue;
            case BACKGROUND_GREEN | BACKGROUND_INTENSITY: return ConsoleColor::Green;
            case BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY: return ConsoleColor::Cyan;
            case BACKGROUND_RED | BACKGROUND_INTENSITY: return ConsoleColor::Red;
            case BACKGROUND_RED | BACKGROUND_BLUE | BACKGROUND_INTENSITY: return ConsoleColor::Magenta;
            case BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_INTENSITY: return ConsoleColor::Yellow;
            case BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY: return ConsoleColor::White;
            default: return ConsoleColor::Black;
            }
        }
    }

    void Console::Write(const Text::String& value)
    {
        HANDLE hConsole = GetOutputHandle();
        DWORD charsWritten;
        WriteConsoleW(hConsole, value.Data(), (DWORD)value.Length(), &charsWritten, nullptr);
    }

    void Console::WriteLine(const Text::String& value)
    {
        Write(value);
        WriteLine();
    }

    void Console::WriteLine()
    {
        HANDLE hConsole = GetOutputHandle();
        DWORD charsWritten;
        WriteConsoleW(hConsole, L"\r\n", 2, &charsWritten, nullptr);
    }

    void Console::WriteFormat(const wchar_t* format, ...)
    {
        va_list args;
        va_start(args, format);
        
        wchar_t buffer[1024];
        _vsnwprintf_s(buffer, sizeof(buffer) / sizeof(wchar_t), _TRUNCATE, format, args);
        
        va_end(args);
        
        Write(Text::String(buffer));
    }

    void Console::WriteLineFormat(const wchar_t* format, ...)
    {
        va_list args;
        va_start(args, format);
        
        wchar_t buffer[1024];
        _vsnwprintf_s(buffer, sizeof(buffer) / sizeof(wchar_t), _TRUNCATE, format, args);
        
        va_end(args);
        
        WriteLine(Text::String(buffer));
    }

    void Console::Write(const Text::String& value, ConsoleColor foreground)
    {
        ConsoleColor oldFg = GetForegroundColor();
        SetForegroundColor(foreground);
        Write(value);
        SetForegroundColor(oldFg);
    }

    void Console::Write(const Text::String& value, ConsoleColor foreground, ConsoleColor background)
    {
        ConsoleColor oldFg = GetForegroundColor();
        ConsoleColor oldBg = GetBackgroundColor();
        SetForegroundColor(foreground);
        SetBackgroundColor(background);
        Write(value);
        SetForegroundColor(oldFg);
        SetBackgroundColor(oldBg);
    }

    void Console::WriteLine(const Text::String& value, ConsoleColor foreground)
    {
        Write(value, foreground);
        WriteLine();
    }

    void Console::WriteLine(const Text::String& value, ConsoleColor foreground, ConsoleColor background)
    {
        Write(value, foreground, background);
        WriteLine();
    }

    ConsoleColor Console::GetForegroundColor()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return ConvertAttributesToColor(csbi.wAttributes, true);
        }
        return ConsoleColor::Gray;
    }

    void Console::SetForegroundColor(ConsoleColor color)
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            WORD attributes = csbi.wAttributes;
            // 清除前景色位
            attributes &= ~(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
            // 设置新的前景色
            attributes |= ConvertColorToAttributes(color);
            SetConsoleTextAttribute(hConsole, attributes);
        }
    }

    ConsoleColor Console::GetBackgroundColor()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return ConvertAttributesToColor(csbi.wAttributes, false);
        }
        return ConsoleColor::Black;
    }

    void Console::SetBackgroundColor(ConsoleColor color)
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            WORD attributes = csbi.wAttributes;
            // 清除背景色位
            attributes &= ~(BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_BLUE | BACKGROUND_INTENSITY);
            // 设置新的背景色
            attributes |= (ConvertColorToAttributes(color) << 4);
            SetConsoleTextAttribute(hConsole, attributes);
        }
    }

    int Console::GetWindowWidth()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return csbi.srWindow.Right - csbi.srWindow.Left + 1;
        }
        return 80;
    }

    int Console::GetWindowHeight()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
        }
        return 25;
    }

    void Console::SetWindowSize(int width, int height)
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            SMALL_RECT rect = csbi.srWindow;
            rect.Right = rect.Left + width - 1;
            rect.Bottom = rect.Top + height - 1;
            SetConsoleWindowInfo(hConsole, TRUE, &rect);
        }
    }

    void Console::SetBufferSize(int width, int height)
    {
        HANDLE hConsole = GetOutputHandle();
        COORD size = { (SHORT)width, (SHORT)height };
        SetConsoleScreenBufferSize(hConsole, size);
    }

    void Console::SetCursorPosition(int left, int top)
    {
        HANDLE hConsole = GetOutputHandle();
        COORD coord = { (SHORT)left, (SHORT)top };
        SetConsoleCursorPosition(hConsole, coord);
    }

    int Console::GetCursorLeft()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return csbi.dwCursorPosition.X;
        }
        return 0;
    }

    int Console::GetCursorTop()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            return csbi.dwCursorPosition.Y;
        }
        return 0;
    }

    Text::String Console::ReadLine()
    {
        HANDLE hConsole = GetInputHandle();
        const int bufferSize = 1024;
        wchar_t buffer[bufferSize];
        DWORD charsRead;
        
        if (ReadConsoleW(hConsole, buffer, bufferSize - 1, &charsRead, nullptr))
        {
            // 移除回车换行符
            if (charsRead >= 2 && buffer[charsRead - 2] == L'\r' && buffer[charsRead - 1] == L'\n')
            {
                buffer[charsRead - 2] = L'\0';
                return Text::String(buffer, charsRead - 2);
            }
            else if (charsRead >= 1)
            {
                buffer[charsRead - 1] = L'\0';
                return Text::String(buffer, charsRead - 1);
            }
        }
        
        return Text::String();
    }

    int Console::Read()
    {
        HANDLE hConsole = GetInputHandle();
        INPUT_RECORD inputRecord;
        DWORD eventsRead;
        
        while (true)
        {
            if (ReadConsoleInputW(hConsole, &inputRecord, 1, &eventsRead))
            {
                if (inputRecord.EventType == KEY_EVENT && inputRecord.Event.KeyEvent.bKeyDown)
                {
                    return inputRecord.Event.KeyEvent.uChar.UnicodeChar;
                }
            }
        }
        
        return 0;
    }

    Text::String Console::ReadKey()
    {
        HANDLE hConsole = GetInputHandle();
        INPUT_RECORD inputRecord;
        DWORD eventsRead;
        
        while (true)
        {
            if (ReadConsoleInputW(hConsole, &inputRecord, 1, &eventsRead))
            {
                if (inputRecord.EventType == KEY_EVENT && inputRecord.Event.KeyEvent.bKeyDown)
                {
                    wchar_t ch = inputRecord.Event.KeyEvent.uChar.UnicodeChar;
                    if (ch != 0)
                    {
                        wchar_t buffer[2] = { ch, L'\0' };
                        return Text::String(buffer);
                    }
                }
            }
        }
        
        return Text::String();
    }

    bool Console::KeyAvailable()
    {
        HANDLE hConsole = GetInputHandle();
        DWORD eventsAvailable;
        GetNumberOfConsoleInputEvents(hConsole, &eventsAvailable);
        
        if (eventsAvailable > 0)
        {
            INPUT_RECORD inputRecord;
            DWORD eventsRead;
            
            // 查看下一个事件是否是按键事件
            if (PeekConsoleInputW(hConsole, &inputRecord, 1, &eventsRead))
            {
                return inputRecord.EventType == KEY_EVENT;
            }
        }
        
        return false;
    }

    void Console::Clear()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hConsole, &csbi))
        {
            COORD topLeft = { 0, 0 };
            DWORD length = csbi.dwSize.X * csbi.dwSize.Y;
            DWORD charsWritten;
            FillConsoleOutputCharacterW(hConsole, L' ', length, topLeft, &charsWritten);
            FillConsoleOutputAttribute(hConsole, csbi.wAttributes, length, topLeft, &charsWritten);
            SetCursorPosition(0, 0);
        }
    }

    void Console::Beep()
    {
        Beep(800, 200);
    }

    void Console::Beep(int frequency, int duration)
    {
        ::Beep(frequency, duration);
    }

    Text::String Console::GetTitle()
    {
        wchar_t title[1024];
        if (GetConsoleTitleW(title, sizeof(title) / sizeof(wchar_t)) > 0)
        {
            return Text::String(title);
        }
        return Text::String();
    }

    void Console::SetTitle(const Text::String& title)
    {
        SetConsoleTitleW(title.Data());
    }

    void Console::SetCursorVisible(bool visible)
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = visible;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }

    bool Console::GetCursorVisible()
    {
        HANDLE hConsole = GetOutputHandle();
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        return cursorInfo.bVisible;
    }

}
