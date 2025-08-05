CC := gcc
CPP := g++
CFLAGS := -Wall -Wextra -Werror -std=c11
CPPFLAGS := -Wall -Wextra -Werror -std=c++17
GCOV := -fprofile-arcs -ftest-coverage
GTEST := -lgtest -lgtest_main -lpthread
 
OS := $(shell uname -s)

ifeq ($(OS), Darwin)
	LIB_FLAGS_TET := $(shell pkg-config --static --cflags --libs check ncurses)
	LIB_FLAGS_SNK := $(shell pkg-config --cflags --libs gtkmm-3.0)
else
	LIB_FLAGS_TET := $(shell pkg-config --static --cflags --libs check ncursesw)
	LIB_FLAGS_SNK := $(shell pkg-config --cflags --libs gtkmm-3.0)
endif

PROJECT_TET := tetris_main
PROJECT_SNK := snake_main
GUI_TET := gui/cli/cli.c
MAIN_LIB_TET := brick_game/tetris/tetris.c
GUI_SNK := gui/desktop/snake_game_window.cpp
MAIN_LIB_SNK := brick_game/snake/snake.cpp
BUILD_DIR := build
TESTS_DIR := tests

#all, install, uninstall, clean, dvi, dist, tests.
#g++ -o build/snake_game snake_main.cpp gui/desktop/snake_game_window.cpp `pkg-config --cflags --libs gtkmm-3.0`
#gcc -o build/tetris_game tetris_main.c gui/cli/cli.c  brick_game/tetris/tetris.c `pkg-config --static --cflags --libs check ncursesw`


all : install

install : build_dir
	$(CC) $(CFLAGS) -o $(BUILD_DIR)/$(PROJECT_TET)  $(PROJECT_TET).c $(GUI_TET) $(MAIN_LIB_TET) $(LIB_FLAGS_TET)
	$(CPP) $(CPPFLAGS) -o $(BUILD_DIR)/$(PROJECT_SNK)  $(PROJECT_SNK).cpp $(GUI_SNK) $(LIB_FLAGS_SNK)

uninstall : clean
	rm -rf $(BUILD_DIR)

rebuild : uninstall install

clean :
	rm -rf data
	cd $(TESTS_DIR) && find . -type f ! -name '*.c' ! -name '*.cpp'  ! -name '*.h' -exec rm -f {} +

#dvi

#dist

tests: test_tet | test_snk

test_tet :
	$(CC) $(CFLAGS) -o $(TESTS_DIR)/tetris_test $(TESTS_DIR)/tetris_cli_test.c $(TESTS_DIR)/tetris_test.c $(MAIN_LIB_TET) $(GUI_TET) $(LIB_FLAGS_TET)
	./$(TESTS_DIR)/tetris_test

test_snk :
	$(CPP)  $(CPPFLAGS) -o $(TESTS_DIR)/tetris_snk  $(TESTS_DIR)/snake_test.cpp $(GUI_SNK) $(MAIN_LIB_SNK) $(LIB_FLAGS_SNK) $(GCOV) $(GTEST)
	./$(TESTS_DIR)/tetris_snk

build_dir :
	mkdir -p $(BUILD_DIR)
