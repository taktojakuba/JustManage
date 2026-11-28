// gtk-wrapper.h
#pragma once
#include <gtk/gtk.h>
#include <gtk4-layer-shell.h>
#include <cstdio>
#include <functional>
#include <string>
#include <sys/wait.h>
#include <vector>

struct Item { std::string label; std::function<void()> run; };
constexpr int NOINPUT = 1;

struct State { GMainLoop *loop; int chosen = -1; };

static std::string sh(const std::string &cmd, int *status = nullptr) {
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

static void on_activated(GtkListBox *, GtkListBoxRow *row, State *s) {
  s->chosen = gtk_list_box_row_get_index(row);
  g_main_loop_quit(s->loop);
}

static gboolean on_key(GtkEventControllerKey *, guint key, guint, GdkModifierType, State *s) {
  if (key != GDK_KEY_Escape) return FALSE;
  g_main_loop_quit(s->loop);
  return TRUE;
}

static bool menu(const std::string &title, const std::vector<Item> &items, int = 0) {
  State s{g_main_loop_new(nullptr, FALSE)};

  GtkWindow *win = GTK_WINDOW(gtk_window_new());
  gtk_layer_init_for_window(win);
  gtk_layer_set_layer(win, GTK_LAYER_SHELL_LAYER_OVERLAY);
  gtk_layer_set_keyboard_mode(win, GTK_LAYER_SHELL_KEYBOARD_MODE_EXCLUSIVE);
  gtk_window_set_default_size(win, 300, -1);

  GtkWidget *list = gtk_list_box_new();
  for (auto &it : items)
    gtk_list_box_append(GTK_LIST_BOX(list), gtk_label_new(it.label.c_str()));
  g_signal_connect(list, "row-activated", G_CALLBACK(on_activated), &s);

  GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
  gtk_box_append(GTK_BOX(box), gtk_label_new(title.c_str()));
  gtk_box_append(GTK_BOX(box), list);
  gtk_window_set_child(win, box);

  GtkEventController *key = gtk_event_controller_key_new();
  g_signal_connect(key, "key-pressed", G_CALLBACK(on_key), &s);
  gtk_widget_add_controller(GTK_WIDGET(win), key);

  GtkListBoxRow *first = gtk_list_box_get_row_at_index(GTK_LIST_BOX(list), 0);
  gtk_list_box_select_row(GTK_LIST_BOX(list), first);
  gtk_widget_grab_focus(GTK_WIDGET(first));
  gtk_window_present(win);

  g_main_loop_run(s.loop);
  gtk_window_destroy(win);
  g_main_loop_unref(s.loop);

  if (s.chosen < 0) return false;
  items[s.chosen].run();
  return true;
}

static void msg(const std::string &m) {
  menu(m, {{"OK", [] {}}});
}
