BLOOD BANK GUI VERSION - DEV-C++

1. Keep all original .c files and bloodbank.h in this folder.
2. gui.c is the Windows GUI entry point. Do NOT compile the old main.c in
   the GUI build because it contains the console main() function.
3. For the first GUI build, create/open a project in this folder and add
   gui.c only. The original modules remain here as your reference; this
   starter GUI reads/writes the same text-file formats directly.
4. In Dev-C++ choose Windows Application if offered. In Project Options >
   Parameters / Linker, add: -mwindows
5. Use a MinGW GCC toolchain for Windows, then compile and run.
6. Run BloodBank.exe from this folder so the .txt data files are stored here.

IMPORTANT: This is a classroom demonstration only, not real blood-bank
software. Clinical eligibility, collection, compatibility and transfusion
decisions require qualified medical professionals. Test all forms before
your project demonstration.
