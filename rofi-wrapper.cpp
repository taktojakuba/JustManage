#include "rofi-wrapper.h"
#include <unistd.h>
#include <cstdio>
#include <cstdlib>

std::string sh(const std::string &cmd, int *status) {
  std::string out;
  if (FILE *p = popen(cmd.c_str(), "r")) {
    char buf[256];
    while (fgets(buf, sizeof buf, p))
      out += buf;
    int r = pclose(p);
    if (status)
      *status = WEXITSTATUS(r);
  }
  if (!out.empty() && out.back() == '\n')
    out.pop_back();
  return out;
}

bool copy_to_clip(const std::string &text) {
    if (FILE *p = popen("wl-copy", "w")) {
        size_t written = fwrite(text.data(), 1, text.size(), p);
        int r = pclose(p);
        return written == text.size() && WEXITSTATUS(r) == 0;
    }
    return false;
}

std::string quote(const std::string &s) {
  std::string r = "'";
  for (char c : s)
    r += c == '\'' ? "'\\''" : std::string(1, c);
  return r + "'";
}

std::string rofi(const std::string &prompt,
                 const std::vector<std::string> &items,
                 const std::string &args, int *status) {
  std::string cmd = "printf '%s\\n'";
  for (auto &i : items)
    cmd += " " + quote(i);
  return sh(cmd + " | rofi -dmenu " + args + " -p " + quote(prompt), status);
}

std::string rofi_noinput(const std::string &prompt,
                         const std::vector<std::string> &items,
                         const std::string &args) {
  return rofi(prompt, items, NOINPUT + (" " + args));
}

std::string rofi_input(const std::string &prompt, const bool ispassword) {
    const std::string pass_flag = ispassword ? " -password " : "";
    return sh("rofi -dmenu -theme-str 'listview { enabled: false; }'" + pass_flag +
            "-p " + quote(prompt) + " < /dev/null");
}

void rofi_msg(const std::string &msg) { sh("rofi -e " + quote(msg)); }

bool rofi_menu(const std::string &prompt, const std::vector<MenuItem> &items,
               const std::string &args) {
  std::vector<std::string> labels;
  for (auto &i : items)
    labels.push_back(i.first);
  int st = 0;
  std::string sel = rofi(prompt, labels, "-format i " + args, &st);
  if (st == 10) {
    execlp("jm", "jm", "menu", nullptr);
    exit(0);
  }
  if (sel.empty())
    return false;
  items[std::stoul(sel)].second();
  return true;
}
