# Builds the program wsn_monitor with the command: make
# Final: main.c and Modules 1-4.
ifeq ($(OS),Windows_NT)
EXE = .exe
endif
TARGET = wsn_monitor$(EXE)

$(TARGET): main.c input.c analysis.c control.c report.c common.h input.h analysis.h control.h report.h
	gcc -Wall -Wextra -std=c99 -g main.c input.c analysis.c control.c report.c -o $(TARGET)

clean:
	rm -f wsn_monitor wsn_monitor.exe

.PHONY: clean
