CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -Wpedantic
SOURCES = main.c input.c analysis.c control.c report.c
HEADERS = common.h input.h analysis.h control.h report.h
TARGET = wsn_monitor
PYTHON = python3

ifeq ($(OS),Windows_NT)
TARGET := wsn_monitor.exe
PYTHON = python
endif

.PHONY: all clean test
all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $@

test: $(TARGET)
	$(PYTHON) run_tests.py

clean:
ifeq ($(OS),Windows_NT)
ifneq (,$(findstring mingw,$(MAKE_HOST)))
	@cmd.exe /D /C "if exist wsn_monitor.exe del /Q wsn_monitor.exe"
else
	rm -f wsn_monitor.exe
endif
else
	rm -f wsn_monitor
endif
