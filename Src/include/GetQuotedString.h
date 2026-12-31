// Small text parsers (SimJP.exe, next to BreakWhitespacedString).
#ifndef GETQUOTEDSTRING_H
#define GETQUOTEDSTRING_H

namespace Toshi {
class TVector3;
}

__declspec(dllexport) bool __stdcall GetQuotedString(const char* const text, char* result);
__declspec(dllexport) bool __stdcall ConvertWhitespacedStringToVector3(char* text, Toshi::TVector3& vector);

#endif
