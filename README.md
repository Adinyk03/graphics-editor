# Graphics Editor

A browser port of a classic **Turbo C++ / BGI graphics editor**. Draw lines, boxes, circles, ellipses, arcs, freehand and text, then erase, move, copy and flood-fill with patterns, all driven by the keyboard like the DOS original.

**Live demo:** `https://YOUR-USERNAME.github.io/graphics-editor/` *(replace after enabling GitHub Pages)*

No build step, no dependencies: the whole app is one `index.html` file.

## Features

- **File:** Save, Load and New. Saved drawings are stored in your browser; Print uses the browser print dialog.
- **Edit:** Wipe, Erase, Move, Copy and Paint (12 BGI fill patterns).
- **Draw:** Line, Box, Circle, Ellipse, Arc, Freehand and Text. Text supports 5 fonts, 10 sizes and horizontal or vertical direction.
- **Line style:** solid, dotted, center and dashed (applies to lines and boxes, as in BGI).
- 640×350 EGA-style screen shown at 4:3, with the same frames, menus, prompts and X/Y readout as the original.

## Controls

| Key | Action |
| --- | --- |
| `←` `→` | Move through menu items |
| `Enter` | Select an item or confirm a point |
| `Esc` | Go back or cancel |
| Arrow keys | Move the cursor 1 px |
| `Tab` | Move the cursor 10 px right |
| `Home` / `End` | Jump to the left / right edge |
| `Ctrl+Home` / `Ctrl+End` | Jump to the top-left / bottom-right corner |
| `Y` / `N` | Answer questions |

The mouse also works: click menu items, click to place points, drag for freehand. On-screen buttons are provided for touch devices. Typing text and file names needs a keyboard.

## Run locally

Open `index.html` in any modern browser. Nothing to install.

## Deploy with GitHub Pages

1. Push this repo to GitHub.
2. Go to **Settings → Pages**.
3. Set **Source** to *Deploy from a branch*, branch `main`, folder `/ (root)`, and save.
4. After a minute or two your site is live at `https://YOUR-USERNAME.github.io/REPO-NAME/`.

## Project structure

```
index.html          the complete web app (HTML + CSS + JavaScript)
original-source/    the original Turbo C++ program, transcribed from the project book
  define.h
  editor.cpp
  vram.cpp
  README.md         notes on the original code
```

## Differences from the original

- **Text:** the BGI 8×8 bitmap and stroke fonts aren't available in browsers, so text is drawn with browser fonts converted to hard-edged pixels. It looks close but not identical.
- **Saving:** drawings are saved in the browser's local storage instead of `.dra` files, so they are private to each visitor and device.
- **Arc:** the angle calculation is kept exactly as printed in the book (`a*sin(b/radius)`), so arcs can look unusual. Set `FAITHFUL_ARC=false` at the top of the script in `index.html` for geometrically correct arcs.
- **Splash screens:** the original loads `proj1.dra` and `proj2.dra`; the web version shows a simple title screen.
- **Move is forward-only:** once the area is selected, Move can only push it to the right (`→` or `Tab`), as in the original project. Set `FORWARD_ONLY_MOVE=false` in `index.html` to allow all directions.
- **Extras:** mouse and touch support were added so the page is usable on the web.

## Credits

Original program: a Turbo C++ 3.0 / BGI graphics editor, transcribed from a project book (see `original-source/`). Web port built with plain HTML, CSS and JavaScript using a canvas.

## License

MIT, see [LICENSE](LICENSE).
