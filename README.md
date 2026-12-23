# Graphics Projects

Graphics work from two DigiPen classes, written in C++, OpenGL and GLSL. Both classes gave us a framework to build on. That framework belongs to DigiPen, so this repo only has the code I wrote.

## Real-time rendering (CSD2151, 2026)

<!-- Screenshot of the 9-window demo goes here -->
![The 9-window demo](docs/rendering-demo.png)

My final project put all nine assignments from the class into one app with 9 live demo windows in a grid. Click a window to select it and the console prints what it shows and its controls. Double-click to open a full-size copy.

| Demo | What it shows |
|---|---|
| Tabs | A tabbed interface drawn entirely in a shader |
| Ray casting | A first-person maze in the style of old FPS games, with wall distances worked out on the GPU in a compute shader |
| Ray tracing | An earth, sun and moon with orbits and lighting from the sun |
| Blinn-Phong | Flat, Gouraud and per-pixel Phong and Blinn-Phong shading |
| Environment mapping | A skybox with reflection and refraction |
| Night sky | A night skybox over a scene with fog, a spotlight and physically based rendering |
| Cartoon | Toon shading with edge detection, blur and other post-processing filters over several render passes |
| Portal | Click anywhere to open a portal into another scene, drawn with projected textures |
| Ogres | Deferred shading with a geometry pass and a lighting pass, plus normal mapping |

What's here:

- [`real-time-rendering/shaders/`](real-time-rendering/shaders) has the GLSL shaders for all the demos. A few started from course examples and say so in their headers
- [`real-time-rendering/main.cpp`](real-time-rendering/main.cpp) sets up the 9 demos, their scenes, render passes and controls. It's built on the course's `main.cpp`, so the header lists the instructor too

## Bounding volumes (CS350, 2026)

<!-- Screenshot of the debug view goes here -->
![Debug view with bounding volumes](docs/bounding-volumes.png)

From CS350 (Advanced Computer Graphics II), which I took overseas at DigiPen in the US. The project loads a scene of up to 2 million triangles and builds bounding volumes around everything in it.

- An axis-aligned bounding box for every triangle and for each object
- Two bounding sphere methods to compare: Ritter's (grows a starting guess from the 3 axes) and Larsson's (tries 13 directions first, so it usually fits tighter)
- A debug view that draws triangles, boxes, both kinds of sphere and triangle normals, with each toggled from an ImGui panel
- Collision for the camera, which blocks any step that would pass through a triangle

It ran at about 162 FPS with 100,000 triangles and 41 FPS with 1 million.

Code: [`bounding-volumes/`](bounding-volumes)

## Built with

C++, OpenGL, GLSL (vertex, fragment and compute shaders), GLFW, ImGui, Visual Studio
