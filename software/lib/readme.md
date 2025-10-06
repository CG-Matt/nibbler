# Libraries

This folder is meant for `.a` library files for static linking.

## Notes

The makefile will generate its own copy of the libcpu.a file required to run the emulators.

If you would like to use the GUI based emulator in place of the terminal based one, you must provide your own copy of `libraylib.a` in this folder for linking as well as having `raylib.h` in an include folder so that the program can compile.