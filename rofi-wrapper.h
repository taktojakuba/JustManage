#pragma once
#include <functional>
#include <string>
#include <utility>
#include <vector>

inline constexpr const char *NOINPUT =
    "-theme-str 'entry { enabled: false; }' "
    "-kb-row-up 'Up,Control+p,w' "
    "-kb-row-down 'Down,Control+n,s' "
    "-kb-accept-entry 'Control+j,Control+m,Return,KP_Enter,d' "
    "-kb-custom-1 'a'";

using MenuItem = std::pair<std::string, std::function<void()>>;

std::string sh(const std::string &cmd, int *status = nullptr);
bool copy_to_clip(const std::string &text);
std::string quote(const std::string &s);
std::string rofi(const std::string &prompt,const std::vector<std::string> &items,const std::string &args = "", int *status = nullptr);
std::string rofi_noinput(const std::string &prompt,const std::vector<std::string> &items,const std::string &args = "");
std::string rofi_input(const std::string &prompt, const bool ispassword);
void rofi_msg(const std::string &msg);
bool rofi_menu(const std::string &prompt, const std::vector<MenuItem> &items,const std::string &args = "");
