_This project has been created as part of the 42 curriculum by dlanehar, ejones_

# miniRT
## Description
This a ray tracer  written in C, developed as a group project.
Built using the MacroLibX, this project explores the fundamentals of 3D rendering, ray-object intersetions, lighting and rendering optimization.

## Instructions


### <u>Compilation</u>

Download the MacroLibX:
- https://github.com/seekrs/MacroLibX \
- ```make git_clone_mlx``` to git clone MacroLibX \

Compile Makefile commands:
- ```make``` for optimized version
- ```make debug``` for debugging
- ```make clean``` for removing obj
- ```make fclean``` for removing obj & executable
- ```make cleanlibX``` for cleaning MacroLibX
- ```make re``` to recompile project excluding MacroLibX

To run the program: ```./miniRT *.rt```

## Features

- Sphere, plane, cylinder intersections
- Camera movement and rotation
- Object selection and manipulation
- Lighting and shadows
- Scene parsing
- Supersampling Anti-Aliasing (SSAA)
- Bounding Volume Hierarchy (BVH)

## Modes & Control

| Key | Mode | Description |
|:---:|:---|:---|
| M | Move | Move selected objects |
| S | Scale | Scale selected objects |
| R | Rotate | Rotate selected objects |
| C | Camera | Control the camera |

<p align="center">
<img src="gif/move_objects.gif" width="250"  alt="Move mode">
<img src="gif/scale.gif" width="250" alt="Scale Mode">
<img src="gif/rotate_object.gif" width="250" alt="Rotate mode">
</p>

## Camera controls

| Keys | Actions|
|---|---|
| C | Enter Camera mode|
| Left Click | Move mouse to rotate/change direction |
| Arrow keys| Move camera left, right, up and down|
| F | Move forwards |
| B | Move Backwards |
| - | Zoom out |
| = | Zoom in |
<p align="center">
<img src="gif/camera_rotation.gif" width="250" alt="Camera rotations">
<img src="gif/arrow_keys.gif" width="250" alt="Arrow Keys">
<img src="gif/forward_backwards.gif" width="250" alt="Camera mode">
</p>

### <u>Scene Description (.rt)</u>

The program takes a scene description file with the `.rt` extension as its first argument.

#### **General Rules**

- Each type of element can be separated by one or more line breaks.
- Each piece of information within an element can be separated by one or more spaces.
- Elements can be declared in any order.
- Elements identified by a capital letter can only be declared once per scene.
- Each element starts with a type identifier (one or two characters), followed by its parameters in a strict order.
- If any misconfiguration is encountered, the program must exit properly and display `Error\n`, followed by an explicit error message.

#### **Supported Elements**

#### _Ambient Lighting_

```text
A 0.2 255,255,255
```

| Parameter | Description | Range |
|---|---|---|
| `A` | Element identifier | — |
| `0.2` | Ambient lighting ratio | [0.0, 1.0] |
| `255,255,255` | RGB color | [0-255] |

#### _Camera_

```text
C -50.0,0,20 0,0,1 70
```

| Parameter | Description | Range |
|---|---|---|
| `C` | Element identifier | — |
| `-50.0,0,20` | Viewpoint coordinates (X, Y, Z) | — |
| `0,0,1` | Normalized 3D orientation vector | [-1, 1] per axis |
| `70` | Horizontal field of view (FOV) | [0, 180] degrees |

#### _Light_

```text
L -40.0,50.0,0.0 0.6 10,0,255
```

| Parameter | Description | Range |
|---|---|---|
| `L` | Element identifier | — |
| `-40.0,50.0,0.0` | Light position (X, Y, Z) | — |
| `0.6` | Light brightness ratio | [0.0, 1.0] |
| `10,0,255` | RGB color (unused in mandatory part) | [0-255] |

#### _Sphere_

```text
sp 0.0,0.0,20.6 12.6 10,0,255
```

| Parameter | Description | Range |
|---|---|---|
| `sp` | Element identifier | — |
| `0.0,0.0,20.6` | Sphere center (X, Y, Z) | — |
| `12.6` | Sphere diameter | — |
| `10,0,255` | RGB color | [0-255] |

#### _Plane_

```text
pl 0.0,0.0,-10.0 0.0,1.0,0.0 0,0,225
```

| Parameter | Description | Range |
|---|---|---|
| `pl` | Element identifier | — |
| `0.0,0.0,-10.0` | Point on the plane (X, Y, Z) | — |
| `0.0,1.0,0.0` | Normalized 3D normal vector | [-1, 1] per axis |
| `0,0,225` | RGB color | [0-255] |

#### _Cylinder_

```text
cy 50.0,0.0,20.6 0.0,0.0,1.0 14.2 21.42 10,0,255
```

| Parameter | Description | Range |
|---|---|---|
| `cy` | Element identifier | — |
| `50.0,0.0,20.6` | Cylinder center (X, Y, Z) | — |
| `0.0,0.0,1.0` | Normalized 3D axis vector | [-1, 1] per axis |
| `14.2` | Cylinder diameter | — |
| `21.42` | Cylinder height | — |
| `10,0,255` | RGB color | [0-255] |

### Example Scene

A minimal `.rt` scene containing all mandatory elements:

```text
A 0.2 255,255,255
C -50,0,20 0,0,1 70
L -40,0,30 0.7 255,255,255
pl 0,0,0 0,1.0,0 255,0,225
sp 0,0,20 20 255,0,0
cy 50.0,0.0,20.6 0,0,1.0 14.2 21.42 10,0,255
```

### Scene Collection

For the project defense, it is recommended to prepare a collection of scenes showcasing the different supported elements and features. This makes it easier to demonstrate the functionality of the program and experiment with different scene configurations.

## Resources

AI was used to understand the maths used in the some intersection, shadow maths, reorganise the .h and .c files \
As well as how a BVH works.
- https://stackoverflow.com/questions/7753361/construct-an-orthonormal-base-given-only-one-vector-in-3d

- https://raytracing.github.io/books/RayTracingInOneWeekend.html

- https://hugi.scene.org/online/hugi24/coding%20graphics%20chris%20dragan%20raytracing%20shapes.htm

