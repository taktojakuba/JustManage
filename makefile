flags = -std=c++17 -O2 -march=native -flto -DNDEBUG -s

jm: main.cpp rofi-wrapper.cpp rofi-wrapper.h
	g++ -o $@ main.cpp rofi-wrapper.cpp $(flags)
