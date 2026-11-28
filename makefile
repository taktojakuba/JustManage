jm: main.cpp gtk-wrapper.h
	$(CXX) -o $@ $< $(shell pkg-config --cflags --libs gtk4 gtk4-layer-shell-0)

