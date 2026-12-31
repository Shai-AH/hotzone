# Hotzone 🎮

A 4-player local multiplayer arcade game built in C++ with Raylib. All players share one keyboard.

**[Watch the demo video](https://drive.google.com/file/d/1aRSfg8zZqfsen5_qAWgKHctn5cxZ8d5u/view?usp=sharing)**

## How to play
Each player uses one key. Hold it to move forward. Release it to spin, in the opposite direction from before.

| Player | Color  | Key |
|--------|--------|-----|
| 1      | Red    | Q   |
| 2      | Blue   | Z   |
| 3      | Yellow | P   |
| 4      | Green  | M   |

Stand alone in the center hotzone to fill the capture bar. The first to fill it wins. Hit enemies with your lance to clear the zone; they respawn after 3 seconds. Press Enter to restart after a win.

## Build and run (Windows)
You need Code::Blocks with GNU GCC, and Raylib 4.0+ installed in `C:\raylib`.

1. Open `raylibtest.cbp` in Code::Blocks.
2. Select the **Debug** build target.
3. Click **Build and run**.

A `CMakeLists.txt` is also included.

Background music is not included. To add your own, save it as `Music/background.mp3` in the folder you run the game from.

## OOP concepts used
- Abstract `Player` base class with inheritance and polymorphism
- Encapsulation
- A custom `Stack<T>` template with dynamic resizing
- Dynamic memory with `new` and `delete`

## Authors
Shahid Nazir and Muhammad Asim. CSE142 Object Oriented Programming semester project, IBA Karachi, Spring 2026.
