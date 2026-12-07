_This project has been created as part of the 42 curriculum by dlanehar, ejones_

# miniRT
## Description
<p style="font-size: 18px;">
This a ray tracer  written in C, developed as a group project.
<p style="font-size: 18px;">
Built using the MacroLibX, this project explores the fundamentals of 3D rendering, ray-object intersetions, lighting and rendering optimization.
</p>

## Instructions


To compile:
```cd minishell && make```

To run the program:
```./minishell```

A prompt will appear. You may enter your commands to be executed.
```minishell>[here]```

## Resources

- https://stackoverflow.com/questions/7753361/construct-an-orthonormal-base-given-only-one-vector-in-3d

- https://raytracing.github.io/books/RayTracingInOneWeekend.html

- https://hugi.scene.org/online/hugi24/coding%20graphics%20chris%20dragan%20raytracing%20shapes.htm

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
| Left Click | Move mouse to change direction |
| Arrow keys| Move camera left, right, up and down|
| F | Move forwards |
| B | Move Backwards |
| - | Zoom out |
| = | Zoom in |
<p align="center">
<img src="gif/forward_backwards.gif" width="250" alt="Camera mode">
<img src="gif/camera_rotation.gif" width="250" alt="Camera rotations">
<img src="gif/arrow_keys.gif" width="250" alt="Arrow Keys">
</p>

## Features

- Sphere, plane, cylinder intersections
- Camera movement and rotation
- Object selection and manipulation
- Lighting and shadows
- Scene parsing
- Supersampling Anti-Aliasing (SSAA)
- Bounding Volume Hierarchy (BVH)

