#include "gtk-wrapper.h"
#include <filesystem>
#include <cstdlib>


static int do_power() {
  return !menu(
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
      msg("No player running");
      return 1;
    }
    if (!menu(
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
            msg("Cant acces Volume level");
            return 1;
        }
        if(!menu(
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
            if(!menu(
                "Not Recording...",
                {{"Start Recording without audio", [] {system("wf-recorder & touch /tmp/jm-recording");}},
                {"Start Recording with audio", [] {system("wf-recorder --audio='$(pactl get-default-sink).monitor' & touch /tmp/jm-recording");}}},
                NOINPUT))
                return 0;
        } else if(!menu(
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
    return !menu(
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
  return !menu(
      "Menu",
      {
          {"Media Control", [] { do_media(); }},
          {"Session Menu", [] { do_power(); }},
          {"Volume Control", [] { do_vol(); }},
          {"App Launcher", [] { do_app(); }},
          {"Terminal Apps", [] { do_term(); }},
          {"Screen Recording", [] { do_recording(); }},
      },
      NOINPUT);
}



int main() {
  gtk_init();
  return do_menu();
}
