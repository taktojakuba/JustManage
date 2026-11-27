#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include "rofi-wrapper.h"
#include "json.hpp"
#include "httplib.h"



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

static int do_recording(){
    for(;;){
        if(!std::filesystem::exists("/tmp/jm-recording")){
            if(!rofi_menu(
                "Not Recording...",
                {{"Start Recording without audio", [] {system("wf-recorder & touch /tmp/jm-recording");}},
                {"Start Recording with audio", [] {system("wf-recorder --audio='$(pactl get-default-sink).monitor' & touch /tmp/jm-recording");}}},
                NOINPUT))
                return 0;
        } else if(!rofi_menu(
            "Recording...",
            {{"Stop Recording", [] {system("pkill -INT wf-recorder; rm /tmp/jm-recording");}}},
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
            {"Session Menu", [] { execlp("jm", "jm", "menu", "power", (char *)nullptr); }},
            {"Media Control", [] { execlp("jm", "jm", "menu", "media", (char *)nullptr); }},
            {"Volume Control", [] { execlp("jm", "jm", "menu", "vol", (char *)nullptr); }},
            {"App Launcher", [] { execlp("jm", "jm", "menu", "app", (char *)nullptr); }},
            {"Terminal Apps", [] { execlp("jm", "jm", "menu", "term", (char *)nullptr); }},
            {"Screen Recording", [] { execlp("jm", "jm", "menu", "record", (char *)nullptr); }},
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
    if(argument == "record")
        return do_recording();
  }
  return 1;
}
