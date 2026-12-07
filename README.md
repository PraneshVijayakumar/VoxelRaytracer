![Screenshot](Screenshot.png)

# Description:

This is a realtime voxel raytracer written in C++23. Using OpenCL, it uses the GPU to accelerate the raytracing. SDL3 is used to access platform functionality. Other than OpenCL and SDL3, there are no third party libraries used in this project, and usage of the C++ standard library is kept to a minimum.

This project uses sparse voxel octree raytracing. The octree data is stored as a linear octree, so the morton codes of the nodes are used as indices into an array of octree nodes.
The size of the voxel grid is 512x512x512, and it is randomly generated using 3D value noise.
Both the voxel grid and octree generation can be highly parallelized, so they are done on the GPU through OpenCL. This makes the generation very fast.
The entire voxel grid and the octree acceleration structure are fully rebuilt every frame, and the noise is animated over time.

The sparse voxel octree raytracing algorithm can be found in the file Assets\OpenCLCSource\include\IntersectionTests.cl.
The voxel and octree generation are in Assets\OpenCLCSource\Kernels\GenerateVoxel.cl and Assets\OpenCLCSource\Kernels\GenerateNode.cl.

This has been tested on an Nvidia RTX 3070 laptop GPU, and it ran at a resolution of 1920x1080 at a framerate of around 70 FPS, when the generation was turned on.
When the generation was turned off, and only the raytracing was happening, and the framerate stayed over 160 FPS most of the time.

This project will only work on the Windows operating system, although porting to some other platforms should be relatively easy as it uses SDL3.
It has only been tested on Windows 11, but should work on some older versions of Windows as well.
This has also only been tested on an Nvidia RTX 3070 laptop GPU. But it should work on many other GPUs.
It does not require hardware raytracing support. The raytracing is done manually using OpenCL kernels.

# Notes on AI usage:

I coded this project by myself, completely by hand. No AI was used to generate any of this code. I regularly consult LLMs like ChatGPT and Gemini to look up information such as how to use third party APIs correctly, how to fix certain errors and ask about common, known solutions to certain problems. But the project itself was coded by hand. This is a hobby project made for learning purposes, so I thought it might be better to do everything myself.

# Build notes:

This project uses CMake. A compiler that supports C++23 is needed. OpenCL 3.1 must be supported. The OpenCL library file for x64 Windows is included, so it should work out of the box on Windows. The build has been tested on Visual Studio Code and Visual Studio 2026 on Windows 11.

# Controls:
## Common controls:

**E key** - Switch to edit mode

**R key** - Switch to simulation mode

**V key** - Toggle octree visualization

**WASD keys** - Move camera

**Hold right click and move mouse** - Rotate camera

**Hold left shift key** - Increase camera speed

## Edit mode controls:

Please note that all edits will be wiped out once you switch to simulation mode.

**1 key** - Toggle face edit tool.
		When then tool is active, click on any voxel face, drag and then release to create new voxels.
		
**2 key** - Toggle block edit tool.
		When then tool is active, the corner selector will be drawn as a red box.
		To move the corner selector, move the mouse and use the scroll wheel.
		Move the corner selector and click two times to select the corners of a block and fill in that block with voxels.

**Left Ctrl + Z** - Undo

**Left Ctrl + Left Shift + Z** - Redo

# Copyright:

Copyright © 2026 Pranesh Vijayakumar. All rights reserved.

This repository is publicly available for portfolio evaluation purposes only. No permission is granted to copy, modify, distribute or commercially use this source code without prior written permission from the copyright owner.