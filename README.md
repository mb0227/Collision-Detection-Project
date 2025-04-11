## Introduction
This is an interactive 2D physics simulation using OpenGL and GLUT that demonstrates
collision detection and response among multiple moving spheres and a stationary triangu
lar obstacle. The simulation manages elastic collisions so that balls bounce off against the
screen boundaries and themselves and also physically bounce off the triangular obstacle.
The main goal of this simulation is to show collision physics principles, such as the
conservation of momentum and vector reflection. The spheres move in a bounded environ
ment under simple Newtonian mechanics. Whenever two spheres collide, their velocities
are adjusted according to realistic elastic collisions. In addition, the triangular obstacle
creates an extra level of complexity due to the accurate detection of collisions against its
edges and proper calculations of reflections of spheres that touch it.
The project is object-oriented in structure. There is a Shape base class from which
both Sphere and Triangle inherit. Each shape has its own rendering (draw) and motion
update (update). Spheres simulate collision detection by distance calculations, while
triangles interact based on segment distance checks. The simulation updates dynamically
for smooth interaction.
This project is an implementation of the fundamental physics concepts in a practical
way while utilizing OpenGL for real-time rendering, making it an educational tool for
understanding both graphical programming and physics-based simulations.

## Implementation Details

### Application Framework
The project is built on an object-oriented approach using C++. The main simulation
logic is encapsulated in the ‘Shape‘ class, which inherits from the ‘Application‘ class.
This ensures modularity and reusability of code components.

### Rendering and Graphics
The simulation uses OpenGL for rendering 3D objects, including spheres and a stationary
triangle. GLUT functions handle window creation, event management, and real-time
updates.

## Requirements
1. Visual Studio 2022 along with C++ Desktop Environment installled.

Note: Project Completed on 11-Feb-2025