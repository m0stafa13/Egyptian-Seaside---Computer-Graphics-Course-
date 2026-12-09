# 🌅 Seaside Scene – OpenGL (C++)

A 2D interactive scene built with **C++**, **OpenGL** and **GLUT**.
The scene includes a sea, beach, road, houses, a tree, a pyramid, an obelisk,
an animated sun, and a ship with a flag.

## ✨ Features
- Animated sun moving up and down
- Ship that you can move left and right
- Houses that change color on click
- Full-screen toggle and scene reset

## 🎮 Controls
| Input | Action |
|-------|--------|
| `Space` | Start / stop the sun movement |
| `← / →` | Move the ship |
| `Left Mouse Click` | Change the houses' colors |
| `F` | Toggle full screen |
| `R` | Reset the scene |

## 🛠️ Requirements
- C++ compiler (MinGW / Visual Studio)
- OpenGL, GLU, and FreeGLUT / GLUT
- Windows (uses `windows.h`)

## ▶️ Build & Run
```bash
g++ main.cpp -o scene -lfreeglut -lopengl32 -lglu32
./scene
```

## 📚 Notes
Made as a computer graphics course project to practice basic OpenGL primitives
(polygons, triangles, lines), transformations (`glTranslatef`), animation with timers,
and keyboard/mouse interaction.