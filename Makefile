CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# everything except the two main() files
CORE_SRC = $(filter-out src/main.cpp, $(wildcard src/*.cpp))
UI_SRC   = $(wildcard src/ui/*.cpp)
HDR      = $(wildcard include/*.hpp) $(wildcard include/ui/*.hpp)
SFML     = -lsfml-graphics -lsfml-window -lsfml-system

# console game (no SFML needed)
ludo: $(CORE_SRC) src/main.cpp $(HDR)
	$(CXX) $(CXXFLAGS) $(CORE_SRC) src/main.cpp -o ludo

# graphical game (needs SFML; src/ui/main_gui.cpp holds its main())
ludo_gui: $(CORE_SRC) $(UI_SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $(CORE_SRC) $(UI_SRC) -o ludo_gui $(SFML)

# any tests/test_NAME.cpp: make test_NAME (builds and runs it)
test_%: tests/test_%.cpp $(CORE_SRC) $(HDR)
	$(CXX) $(CXXFLAGS) $< $(CORE_SRC) -o $@
	./$@

clean:
	rm -f ludo ludo.exe ludo_gui ludo_gui.exe test_* out.txt out4.txt

.PHONY: clean