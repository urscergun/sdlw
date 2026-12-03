// sdlw path helpers: UTF-8 <-> std::filesystem::path.
//
// sdlw strings are UTF-8 (Font decodes UTF-8). On Windows, path::string() and
// path(std::string) use the ANSI code page instead: string() throws for names
// outside it and path(std::string) mis-decodes UTF-8. Always convert via these.
#pragma once

#include <filesystem>
#include <string>

namespace sdlw {

inline std::string pathToUtf8(const std::filesystem::path& p) {
    std::u8string u = p.u8string();
    return std::string(reinterpret_cast<const char*>(u.data()), u.size());
}

inline std::filesystem::path utf8ToPath(const std::string& s) {
    return std::filesystem::path(std::u8string(reinterpret_cast<const char8_t*>(s.data()), s.size()));
}

} // namespace sdlw
