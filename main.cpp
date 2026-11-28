#include <filesystem>
#include <cstdlib>
#include <unistd.h>
#include <chrono>
#include <thread>
#include "rofi-wrapper.h"
#include "json.hpp"
#include "httplib.h"

using nlohmann::json;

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

static int do_bitwarden() {
    const std::string host = "127.0.0.1";
    const std::string port = "8087";
    httplib::Client cli("http://" + host + ":" + port); 
    cli.set_read_timeout(5, 0);

    httplib::Result res = cli.Get("/status");

    if (!res || res->status != 200) {
        int status = 0;
        sh("bw serve --hostname " + host + " --port " + port + " >/dev/null 2>&1 &", &status);
        if (status != 0) return 1;

        bool ready = false;
        for (int i = 0; i < 50; ++i) {
            res = cli.Get("/status");
            if (res && res->status == 200) {
                ready = true;
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }

        if (!ready) {
            return 1;
        }
    }

    
    json status_body = json::parse(res->body, nullptr, false);
    if (status_body.is_discarded()) return 1;

    std::string vault_status = "";
    if (status_body.contains("data") && status_body["data"].contains("template")) {
        vault_status = status_body["data"]["template"].value("status", "");
    }
    
    if (vault_status != "unlocked") {
        const std::string master_pass = rofi_input("", true);
        if (master_pass == "") return 1;

        json payload = {{"password", master_pass}};
        res = cli.Post("/unlock", payload.dump(), "application/json");

        if (!res || res->status != 200) return 1;

        json unlock_body = json::parse(res->body, nullptr, false);
        if (unlock_body.is_discarded()) return 1;

        const bool unlocked = unlock_body.value("success", false);
        if (!unlocked) return 1;
    }

    res = cli.Get("/list/object/items");
    if (!res || res->status != 200) return 1;

    json items_body = json::parse(res->body, nullptr, false);
    if (items_body.is_discarded()) return 1;

    std::vector<MenuItem> logins;
    for (const auto &item : items_body["data"]["data"]) {
        if (item.value("type", 0) != 1 || !item["login"].is_object()) continue;
        const auto &login = item["login"];
        if (!login["password"].is_string() || login["password"] == "") continue;
        
        const std::string item_id = item.value("id", "");
        logins.push_back({
            item.value("name", "") + "(" + login.value("username", "") + ")",
            [item_id, &cli] {
                if (auto res = cli.Get("/object/password/" + item_id)) {
                    if (res->status == 200) {
                        json pass_body = json::parse(res->body, nullptr, false);
                        if (!pass_body.is_discarded() && pass_body["data"]["data"].is_string())
                            copy_to_clip(pass_body["data"]["data"]);
                    }
                }
            }
        });
    }

    return !rofi_menu("", logins);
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
            {"Passwords", [] { execlp("jm", "jm", "menu", "password", (char *)nullptr); }},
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
    if(argument == "password")
        return do_bitwarden();
  }
  return 1;
}
