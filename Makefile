CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra

SRC   = main.cpp board.cpp piece.cpp score.cpp render.cpp platform.cpp
LOGIC = board.cpp piece.cpp score.cpp
TESTS = $(basename $(notdir $(wildcard tests/test_*.cpp)))

tetris: $(SRC) game.h platform.h
	$(CXX) $(CXXFLAGS) $(SRC) -o $@

# Build and run every tests/test_*.cpp against the game logic (no screen code).
test: $(addprefix build/,$(TESTS))
	@fail=0; for t in $^; do ./$$t || fail=1; done; exit $$fail

build/test_%: tests/test_%.cpp tests/check.h $(LOGIC) game.h
	@mkdir -p build
	$(CXX) $(CXXFLAGS) $< $(LOGIC) -o $@

# Play a short scripted game in a pseudo-terminal (macOS / Linux, needs python3).
test-terminal: tetris
	python3 tests/terminal_test.py ./tetris

clean:
	rm -rf build tetris tetris.exe

.PHONY: test test-terminal clean
