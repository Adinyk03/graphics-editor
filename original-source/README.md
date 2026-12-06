# Graphics Editor (Turbo C++ / BGI) - transcribed from the project book

Files in `src/`:
- `define.h`   - includes, key codes, menu arrays (book p.10-11)
- `editor.cpp` - main program: menus, draw/edit/file functions (book p.12-72)
- `vram.cpp`   - save/restore video RAM to `.dra` files (book p.73-74)

## Notes
- Transcribed from photos; banner comments shortened. The "[" in the book's
  erase loops is a block character (ASCII 219), written as `"\xDB"`.
- Book typos fixed: `item—` -> `item--`, curly quotes -> straight quotes.
- Oddities kept as printed: `st_angle=a*sin(b/radius)` in `drawarc` (probably
  meant `asin`); in `text()` the `if(tchoice==ENTER)` has no braces.
- `movecursor()` and `testkeys()` have no return type (valid in old Turbo C++).

## How to run (needs DOS-era tools)
Original target: Turbo C++ 3.0 with BGI at `c:\cpp\bgi`, EGA mode. It will NOT
compile with modern GCC/Visual Studio. On a modern laptop:
1. Install DOSBox (free) and a copy of Turbo C++ 3.0.
2. Mount a folder, put `src/` in it, open `editor.cpp`, add `vram.cpp` to the project.
3. Make sure `C:\cpp\bgi` holds EGAVGA.BGI, and create an empty `file.gra`, plus `proj1.dra`, `proj2.dra` (splash screens; dummies are fine).
4. Run. Arrow keys move the cursor, Enter confirms, Esc cancels.
