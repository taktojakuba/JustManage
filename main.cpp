#include <cstdlib>
#include <unistd.h>
#include "rofi-wrapper.h"



static int do_power() {
  return !rofi_menu(
      "Power",
      {
       {"Shutdown", [] { system("shutdown now"); }},
       {"Reboot", [] { system("reboot"); }},
       {"Logout", [] { system("loginctl terminate-user $USER"); }},
       {"Suspend", [] { system("loginctl suspend"); }}
      },
      NOINPUT);
}

static int do_media() {
  for (;;) {
    std::string info =
        sh("playerctl metadata --format '{{artist}} - {{title}}'");
    if (info.empty()) {
      rofi_msg("No player running");
      return 1;
    }
    if (!rofi_menu(
            info,
            {{"Play/Pause", [] { system("playerctl play-pause"); }},
             {"Next", [] { system("playerctl next"); }},
             {"Previous", [] { system("playerctl previous"); }},
             {"Stop", [] { system("playerctl stop"); }}},
            NOINPUT))
      return 0;
  }
}

static int do_vol(){
    for(;;){
        std::string info = sh("wpctl get-volume @DEFAULT_AUDIO_SINK@");
        if (info.empty()){
            rofi_msg("Cant acces Volume level");
            return 1;
        }
        if(!rofi_menu(
            info,
            {
                {"Decrease Volume", [] {system("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0.1-");}},
                {"Increase Volume", [] {system("wpctl set-volume @DEFAULT_AUDIO_SINK@ 0.1+");}},
                {"Mute Volume", [] {system("wpctl set-mute @DEFAULT_AUDIO_SINK@ toggle");}},
            },
        NOINPUT))
        return 0;
    }
}

static int do_app() {
    return system("rofi -show drun");
}
static int do_term() {
    return !rofi_menu(
        "Terminal Apps",
        {
            {"Btop", [] { execlp("weebst", "weebst", "btop", (char *)nullptr); }},
            {"Cava", [] { execlp("weebst", "weebst", "cava", (char *)nullptr); }},
            {"Ytm", [] { execlp("weebst", "weebst", "ytm", (char *)nullptr); }},
            {"Nvim", [] { execlp("weebst", "weebst", "nvim", (char *)nullptr); }},
            {"Yazi", [] { execlp("weebst", "weebst", "yazi", (char *)nullptr); }},
        },
    NOINPUT);
}

static int do_menu() {
    return !rofi_menu(
        "Menu",
        {
            {"Session Menu", [] { execlp("jr", "jr", "menu", "power", (char *)nullptr); }},
            {"Media Control", [] { execlp("jr", "jr", "menu", "media", (char *)nullptr); }},
            {"Volume Control", [] { execlp("jr", "jr", "menu", "vol", (char *)nullptr); }},
            {"App Launcher", [] { execlp("jr", "jr", "menu", "app", (char *)nullptr); }},
            {"Terminal Apps", [] { execlp("jr", "jr", "menu", "term", (char *)nullptr); }},
        },
    NOINPUT);
}

int main(int argc, char **argv) {
  std::string action;
  std::string argument;
  std::string extrarg;
  if (argc > 1) {
    action = argv[1];
    if (argc > 2) {
      argument = argv[2];
    }
    if (argc > 3) {
      extrarg = argv[3];
    }
  } else {
    return 1;
  }
  if (action == "menu") {
    if(argument.empty())
            return do_menu();
    if (argument == "power")
      return do_power();
    if (argument == "media")
      return do_media();
    if(argument == "app")
        return do_app();
    if(argument == "term")
        return do_term();
    if(argument == "vol")
        return do_vol();
  }
  return 1;
}
