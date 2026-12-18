#ifndef TEXT_UTILS_H
#define TEXT_UTILS_H

#include <algorithm>
#include <cctype>
#include <string>

// Ham tien ich xu ly chuoi dung chung cho CategoryManager va SearchEngine.
namespace TextUtils {

// Chuyen chuoi ve chu thuong (chi tac dong len ky tu ASCII A-Z).
inline std::string toLower(const std::string& s) {
    std::string result = s;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return result;
}

// Bo khoang trang o dau va cuoi chuoi.
inline std::string trim(const std::string& s) {
    const char* spaces = " \t\r\n";
    std::size_t start = s.find_first_not_of(spaces);
    if (start == std::string::npos) {
        return "";
    }
    std::size_t end = s.find_last_not_of(spaces);
    return s.substr(start, end - start + 1);
}

// So sanh hai chuoi khong phan biet hoa thuong.
inline bool equalsIgnoreCase(const std::string& a, const std::string& b) {
    return toLower(a) == toLower(b);
}

// Kiem tra 'text' co chua 'keyword' hay khong.
inline bool contains(const std::string& text, const std::string& keyword,
                     bool caseSensitive = false) {
    if (caseSensitive) {
        return text.find(keyword) != std::string::npos;
    }
    return toLower(text).find(toLower(keyword)) != std::string::npos;
}

} // namespace TextUtils

#endif // TEXT_UTILS_H
