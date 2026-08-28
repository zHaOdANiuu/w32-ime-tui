#include <SDKDDKVer.h>
#define UNICODE
#define NOMINMAX
#define VC_EXTRALEAN
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

auto main() -> int {
  auto input  = GetStdHandle(STD_INPUT_HANDLE);
  auto output = GetStdHandle(STD_OUTPUT_HANDLE);
  WriteConsoleW(output, L"[TEST]\n", 8, nullptr, nullptr);

  INPUT_RECORD records[128];
  auto         count = DWORD{};
  while (ReadConsoleInputW(input, records, 128, &count)) {
    for (auto i = DWORD{}; i < count; i++) {
      if (records[i].EventType != KEY_EVENT)
        continue;

      auto& e = records[i].Event.KeyEvent;
      if (!e.bKeyDown)
        continue;

      if (e.wVirtualKeyCode == VK_ESCAPE)
        return 0;

      wchar_t msg[64];
      if (e.uChar.UnicodeChar < 128) {
        auto len = wsprintfW(msg, L"> A '%c' %d\n", e.uChar.AsciiChar, e.wVirtualKeyCode);
        WriteConsoleW(output, msg, len, nullptr, nullptr);
      } else if (e.uChar.UnicodeChar > 0) {
        auto len = wsprintfW(msg, L"> W '%c' %d\n", e.uChar.UnicodeChar, e.wVirtualKeyCode);
        WriteConsoleW(output, msg, len, nullptr, nullptr);
      }
    }
  }
}
