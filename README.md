![alt text](Documentation/Screen_shot01.png)

## Virtual Worlds

This is the final revised and redesigned version of the Virtual Worlds prototype into a working model.

It may not be considered as a final finished version of code in which it only needs maintenance and upgrading to the latest versions of its dependacies. Additional code can and will most likely be added to expand this application, but the underlying design and implementation of that design is final.

Note : This is still a work in progress as supplimentary addons like compute generation and display shader code, as well as cellular automata rules are developed. Additional code to expand the application may also be developed, but the overal design and structure of the application will remain.

## Introduction

Procedural hexagonal close packing (HCP) point cloud data and voxel generation

This is a working project to demonstrate the concept of a different form of procedural point cloud and voxel geometry to use in 3D space. Voxels are conventionally defined as a cube in 3D space, but for the purposes of simulation and cellular automata, cubic voxels would not be a particularly good choice as the distaces between each cubic voxel are not all equal. An arrangement of hexagonal close packing (HCP) spheres of equal radius can produce such a geometry that every data point in space is surrounded by neighbours all of equal distance from it. Where as a cube is the space filling geometric shape that defines a cubic voxel space, the geometric shape of a Trapezo-rhombic dodecahedron is what can be used to fill a HCP matrix of points in 3D space, and can be used as a space filling voxel.

Documentation not yet provided.

This project is not a fully functioning application, but is a working prototype and model of an application with the aim to be a basis of evolution to test ideas and concepts so as to create an application that utilises a HCP geometry for simulation, celluar automata, pocedural graphical generation, and any other ideas that may come to being.

As there was nothing that could be found that resembles this concept and idea, it is presented here to bring to attention, an alternative geometric system to use with a solution of example code on how this can be done. The intention here is to give an idea to those that have better skills, knowledge and understanding than this author to use and take this further and develop quicker or in other areas.

The intent is also to have this concept and idea completely open source and any derivation free of copywrite or any other retriction that could be imposed.

## Update 21 December 2026 :

Decision was made to drop a Node based GUI system and revert to a more traditional tree node outliner GUI to create, select inspect and modify objects that make up and are displayed in a 3D scene.

The animation functionality has been redesigned and totaly replaced with a new implementation that utilises a modified and debugged version of an existing ImGui animation timeline widget called ImTimeline by Nick Vanheer.

The ability to create, edit and save text glsl shader files from within the application rather than using an external text editor is available. This ability is made available by using the ImGui expansion library called ImGui-IDE.

ImGui is such a usefull tool.

See the documentations for more detail.

## Installation:

Windows::
This project is a Visual Studio 2022 ISO C++ 20 Standard project set up for windows.

1 : Download the files within this repository to a desired directory location.
    
2 : Start visual studio, and open the project Virtual_Worlds.sln file that is within the directory location of step 1.

3 : Compile the application and run.

4 : In the Documentation directory are a series of pdf files that give information on this application. Open and read the pdf file with the words User Guide to get started on using the application. Other documentation will give information on the design, coding and operation and other aspects needed to understand, code and use this application.

Linux ::
This project has been tested on Linux Mint and it has been compiled without issues using the latest version of the Eclipse C++ IDE.
One needs to have set up their Linux environment correctly before this can be compiled on Linux by following any reputable instructions on doing so. ie installing GCC, glfw, glew and the C++ IDE

1 :  Download all of the source code of this project into a directory one wishes the files within this repository to a desired directory location that will be used to set up 

2 : Open this directory as a C++ project and Set up the C++ IDE application parameters to include the directory structure of this project and glfw, glew pathnames for this project.
    Make sure that the IDE is using the C++20 as its compilor version. Beyond this, what other setings need to be made depend upon the IDE being used, but Eclipse has project settings and structure that resemble Visual Studio quite well. By referencing the Visual Studio project settings, one should be able to set up an Eclipse project with not too much difficulty.

3 : Compile the application and run.

## Dependencies
    These are a list of the current third party dependacies for this project

    glfw
    glew
    ImGui
    imgui-docking
    ImGui-IDE
	ImTimeline (incuded as a framework item as it had to be modified to remove some bugs and to integrate into the application)
    glm
    stb_image
	tinyFileDialog
    assimp
    
Dependency source header files to be defined where $(ProjectDir) is the project directory where the header files are located

    $(ProjectDir)thirdparty\assimp
    $(ProjectDir)thirdparty\glew\include
    $(ProjectDir)thirdparty\glfw\include
    $(ProjectDir)thirdparty\glm-1.0.1
    $(ProjectDir)thirdparty\ImGUI\imgui_docking
    $(ProjectDir)thirdparty\ImGUI\imgui_docking\backends
    $(ProjectDir)thirdparty\ImGUI\ImGui-IDE
    $(ProjectDir)thirdparty\ImGUI\ImGuizmo_quat
    $(ProjectDir)thirdparty\stb_image\include


Dependency libs to be defined where $(ProjectDir) is the project directory where the lib files are located

    $(ProjectDir)libs\Release\assimp-vc142-mtd.lib
    opengl32.lib

Note : The existing lib files have been compiled for visual studio SDK 10.0 version using  ISO C++20 language standard. Thus may not work for other versions of visual  studio and C++ language standard and need to be recompiled.

## Source Code

Because this is a working project, within the source code is a lot of debugging code that has largely been commented out or of redundant nature from migration from a previous Qt implementation ready to be reused or modifed.

Much of the code has been written for as easy reading as possible to understand what the code does. However some of the code that has been adopted or copied from 3rd parties may follow a different naming convention.
