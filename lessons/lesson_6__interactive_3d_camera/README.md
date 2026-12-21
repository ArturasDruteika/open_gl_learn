# Lesson 6 - Interactive 3D camera

In the previous lesson, we went from a flat 2D world to a 3D one by constructing and displaying a pyramid. That is really great, because we learned the core concepts of what is needed to "survive" in a world of 3D rendering.

But in this lesson, we will learn how to navigate this 3D world. By navigating, I mean we have to understand how to interact with by changing the camera viewing angles and positions. So the goal of this lesson is simple: learn the concepts needed to controll the camera in order to truly feel the 3D world.

In this lesson we will learn:

- reading mouse button, mouse movement, and keyboard modifier input using GLFW
- tracking mouse movement using the change in X and Y coordinates
- controlling camera yaw and pitch using mouse movement
- rotating the camera around its local up and right axes
- rolling the camera around its local forward axis
- changing the camera's distance from the object using mouse scroll input
- representing and combining camera rotations using quaternions
- using the camera orientation to orbit around our 3D object
- constructing the view matrix from the camera's position and orientation

At the end of this lesson we will be able to control our camera and view our pyramid from all angles like this:

![Pyramid rotation](assets/camera_control.gif)

# Contents

0. [Project Structure](#0-project-structure)
    - 0.1. [File Tree](#01-file-tree)
1. [Input Handling](#1-input-handling)
    - 1.1. [Input Reading](#11-input-reading)
        - 1.1.1. [Which Window Events Do We Need?](#111-which-window-events-do-we-need)
        - 1.1.2. [Input Reading Using GLFW](#112-input-reading-using-glfw)
    - 1.2. [Callback Functions](#12-callback-functions)
        - 1.2.1. [Definitions](#121-definitions)
        - 1.2.2. [Declaration](#122-declaration)
        - 1.2.3. [Callback on Callback](#123-callback-on-callback)
2. [Yaw, Pitch, Roll](#2-yaw-pitch-roll)
    - 2.1. [World Space Axes](#21-world-space-axes)
    - 2.2. [Positive Rotations](#22-positive-rotations)
3. [Mouse Movement Tracking](#3-mouse-movement-tracking)
    - 3.1. [Input Reading](#31-input-reading)
    - 3.2. [Input Processing](#32-input-processing)
        - 3.2.1. [Mouse Input to Camera Rotation](#321-mouse-input-to-camera-rotation)
        - 3.2.2. [Scroll to Camera Zoom](#322-scroll-to-camera-zoom)
4. [Quaternion Fundamentals](#4-quaternion-fundamentals)
    - 4.0. [Different Vector Notation](#40-different-vector-notation)
    - 4.1. [Euler Angles](#41-euler-angles)
    - 4.2. [Gimbal Lock](#42-gimbal-lock)
        - [Step 1: Multiplying the Y-axis and X-axis rotation matrices](#step-1-multiplying-the-y-axis-and-x-axis-rotation-matrices)
        - [Step 2: Multiplying the result by the Z-axis rotation matrix](#step-2-multiplying-the-result-by-the-z-axis-rotation-matrix)
        - [Step 3: Simplifying the rotation matrix](#step-3-simplifying-the-rotation-matrix)
        - [Step 4: Constructing the simplified rotation matrix](#step-4-constructing-the-simplified-rotation-matrix)
    - 4.3. [Introducing Quaternions](#43-introducing-quaternions)
        - 4.3.1. [Quaternion Multiplication](#431-quaternion-multiplication)
        - 4.3.2. [Why does $ij = k$?](#432-why-does-ij--k)
        - 4.3.3. [Proving that $ji = -k$](#433-proving-that-ji---k)
        - 4.3.4. [Why does reversing the order change the sign?](#434-why-does-reversing-the-order-change-the-sign)
        - 4.3.5. [Why $i \neq j \neq k$?](#435-why-i-neq-j-neq-k)
        - 4.3.6. [Summary](#436-summary)
    - 4.4. [Quaternion Magnitude](#44-quaternion-magnitude)
    - 4.5. [Unit Quaternions](#45-unit-quaternions)
    - 4.6. [Quaternion Normalization](#46-quaternion-normalization)
    - 4.7. [Quaternion Conjugate](#47-quaternion-conjugate)
        - 4.7.1. [Example](#471-example)
        - 4.7.2. [Properties of Quaternion Conjugates](#472-properties-of-quaternion-conjugates)
            - [Conjugation Preserves Magnitude](#1-conjugation-preserves-magnitude)
            - [Conjugating Twice Returns the Original Quaternion](#2-conjugating-twice-returns-the-original-quaternion)
            - [Multiplying a Quaternion by Its Conjugate](#3-multiplying-a-quaternion-by-its-conjugate)
        - 4.7.3. [Quaternion Conjugates in Camera Rotations](#473-quaternion-conjugates-in-camera-rotations)
    - 4.8. [Quaternion Inverse](#48-quaternion-inverse)
        - 4.8.1. [Definition of a Quaternion Inverse](#481-definition-of-a-quaternion-inverse)
        - 4.8.2. [Deriving the Quaternion Inverse Formula](#482-deriving-the-quaternion-inverse-formula)
        - 4.8.3. [Example](#483-example)
        - 4.8.4. [Inverse of a Unit Quaternion](#484-inverse-of-a-unit-quaternion)
        - 4.8.5. [Why Do We Need Quaternion Inverses for Camera Rotations?](#485-why-do-we-need-quaternion-inverses-for-camera-rotations)
5. [Quaternion Rotations](#5-quaternion-rotations)
    - 5.1. [Axis-Angle Representation](#51-axis-angle-representation)
        - 5.1.1. [Normalizing the Rotation Axis](#511-normalizing-the-rotation-axis)
        - 5.1.2. [Direction of Rotation](#512-direction-of-rotation)
    - 5.2. [Rodrigues' Rotation Formula](#52-rodrigues-rotation-formula)
        - 5.2.1. [Decomposing a Vector](#521-decomposing-a-vector)
        - 5.2.2. [Rotating the Perpendicular Component](#522-rotating-the-perpendicular-component)
        - 5.2.3. [Reconstructing the Rotated Vector](#523-reconstructing-the-rotated-vector)
        - 5.2.4. [Deriving Rodrigues' Rotation Formula](#524-deriving-rodrigues-rotation-formula)
        - 5.2.5. [Numerical Example](#525-numerical-example)
    - 5.3. [Representing a 3D Vector as a Quaternion](#53-representing-a-3d-vector-as-a-quaternion)
    - 5.4. [Constructing a Rotation Quaternion](#54-constructing-a-rotation-quaternion)
        - 5.4.1. [Geometric Interpretation of a Rotation Quaternion](#541-geometric-interpretation-of-a-rotation-quaternion)
    - 5.5. [Rotating a Vector Using a Quaternion](#55-rotating-a-vector-using-a-quaternion)
        - 5.5.1. [Deriving the Quaternion Rotation Formula](#551-deriving-the-quaternion-rotation-formula)
        - 5.5.2. [Equivalence to Rodrigues' Rotation Formula](#552-equivalence-to-rodrigues-rotation-formula)
        - 5.5.3. [Why Do We Use Half-Angles?](#553-why-do-we-use-half-angles)
        - 5.5.4. [Numerical Example](#554-numerical-example)
    - 5.6. [Equivalent Rotation Quaternions](#56-equivalent-rotation-quaternions)
    - 5.7. [Combining Quaternion Rotations](#57-combining-quaternion-rotations)
        - 5.7.1. [Order of Quaternion Multiplication](#571-order-of-quaternion-multiplication)
    - 5.8. [World Space vs. Local Space Rotations](#58-world-space-vs-local-space-rotations)
6. [Quaternions in Our Camera](#6-quaternions-in-our-camera)
    - 6.1. [Representing Camera Orientation](#61-representing-camera-orientation)
    - 6.2. [Initial Camera Orientation](#62-initial-camera-orientation)
    - 6.3. [Constructing Camera Rotation Quaternions](#63-constructing-camera-rotation-quaternions)
    - 6.4. [Updating Camera Orientation](#64-updating-camera-orientation)
    - 6.5. [Calculating Camera Direction Vectors](#65-calculating-camera-direction-vectors)
    - 6.6. [Calculating Camera Position](#66-calculating-camera-position)
    - 6.7. [Constructing the View Matrix](#67-constructing-the-view-matrix)
7. [Framebuffer and Viewport](#7-framebuffer-and-viewport)


# 0. Project Structure

Before moving any forward I want to say that starting from this lesson, we will not contain all of our code in a single `main.cpp` file. From now on, everything we write, we try to separate into files. I wanted to do the same for lesson 5 already, but at the same time that lesson already had a lot of new and often complex topics to learn, so introducing file tree was not an option (though, to be honest, I feel like if I separated that lesson into different files, maybe t would have been easier to understand).

From now on, we have this structure:

    lesson_name/
    |
    |
    --- include/    (contains all .hpp (header) files)
    |
    |
    --- src/        (contains all .cpp (source) files)

This way, we keep separate application (the whole lesson code) parts in different files which will make the project (lesson code) easier to read and understand.

Another thing to mention, that starting from this lesson, I am not going to talk about every single piece of code section. If I did that, every single leesson's readme would take thousands of lines of explanations. The goal for each lesson moving forward is just to cover main ideas that lesson is about.


## 0.1. File Tree

I am excluding all the non `.hpp` and `.cpp` files.


    lesson_6_interactive_3d_camera/
    ├── include/
    │   ├── application.hpp
    │   ├── camera_orbit_controller.hpp
    │   ├── camera_orbit.hpp
    │   ├── mesh_open_gl.hpp
    │   ├── mesh.hpp
    │   ├── pyramid.hpp
    │   ├── renderer.hpp
    │   ├── shader_program.hpp
    │   ├── shape.hpp
    │   ├── vertex.hpp
    │   └── window.hpp
    ├── src/
    │   ├── application.cpp
    │   ├── camera_orbit_controller.cpp
    │   ├── camera_orbit.cpp
    │   ├── main.cpp
    │   ├── mesh_open_gl.cpp
    │   ├── mesh.cpp
    │   ├── pyramid.cpp
    │   ├── renderer.cpp
    │   ├── shader_program.cpp
    │   ├── shape.cpp
    │   └── window.cpp

I have been taught a rule that every file should contain only single class, or classes that are in the same family, so let's analize what each of the files pairs (`.hpp` and `.cpp` counterparts) are responsible for. I will list files by how easy it is to understand them.

- `vertex`: contains all the basic and necessary information that describes a single vertex, i.e. it's position and it's color. Do not forget that there could be way more attributes that a vertex could like normals, tangents, texture coordinates and etc, but for this lesson, we are only going to use position and color.
- `mesh`: this is one of those fundamental concepts that needs to be understood. Mesh represents object's geometry using vertices and indices which define how an object's surface is constructed from triangles.
- `shape`: contains basic properties that all possible shapes must contain in order to exist. It also contains a mesh member (this is one of those design things you have to think about before moving forward, because mesh does not necesseraly need to be a part of a `Shape` class). In this lesson those features are:
    
    - position
    - rotation
    - scale

- `pyramid`: contains a mathematical definition that defines a geometric pyramid.
- `mesh_open_gl`: contains OpenGL specific attrbutes used to render a mesh.
- `camera_orbit`: contains a mathematical definition and rotation rules of a camera object. The idea is that this class expects rotation degrees input and it ouputs a view matrix.
- `camera_orbit_controller`: the entire goal of this class is to convert user input (according to rules) into camera rotation degrees on all 3 axes.
- `shader_program`: contains a class that loads shaders source code and compiles it into a usable shader program.
- `application`: contains a top level class that initializes and manages the lifetime of the application with all of the necessary resources like pyramid, renderer, window. It also sets up all the callbacks that are needed for camera control.
- `window`: this class contains the functionality needed to initialize and manage GLFW window. Entire lifetime of GLFW window happens in this class. This class also processes wondow events, such as:

    - window size change
    - mouse button press
    - cursor position on GLFW window change
    - mouse scroll change

- `renderer`: manages OpenGL rendering process.

As you can see, compared to lesson 5, it seems that this lesson is way more organized, and that should be the rule we all follow when creating applications. I always say that if possible, separation of concern should be followed (but trust me when I say this that I often stumble on forgetting this rule myself).

A great way to manage you project is to follow [SOLID](https://en.wikipedia.org/wiki/SOLID) principles, especially the "separation of concern" part.

But, even though lesson 6 code looks organized, there are still a lot of classes that do many things instead of a single one (which already breaks the SOLID principles). This is due to the fact, that the goal of this lesson is not to teach you how to write a good code, rather lessons goal is to lay a strong knowledge groundwork so that we could understand how rendering works. Because of it, I cannot spend 10x time writing a perfect code that would do exactly the same as the current one does.


# 1. Input Handling

Before controlling camera we first have to learn how to read input from keyboard and mouse. Do not think about keyboard and mouse for controlling camera only, because with these input devices we can actually control a lot more than you think, for example:

- text input
- tracking which buttons are being pressed
- mouse movement
- scrolling

Great for us that GLFW provides us with the ability to read and enter this vital part that is crucial for an interactive graphical or game engine.

## 1.1. Input Reading 

Notice, that in the previous sentence, I said that "GLFW provides" and not "OpenGL" provides. Do not stumble on this misinterpretation as I once was doing. Input reading has nothing to do with OpenGL. To repeat myself from the first lesson, OpenGL is a graphics library or graphics API, designed to render pixel colors according to set rules, while GLFW is a graphics library framework, designed for handling the window itself. You can think that OpenGL does not understand what a window is, or in, in other way, you can think that it is "blind" towards the window concept.

Since GLFW is the one responsble for the window, it is also responsible for catching the keyboard and mouse events that happen while the window is in active state.


### 1.1.1. Which Window Events Do We Need?

Before moving forward, let's first understand which window events will be needed. I mean if you look at your keyboard, there are many buttons, your mouse also has different buttons, it also has a scroll. Each of these is a separate GLFW window. Also, in order to control the camera, we will need to track the mouse position on the GLFW window. Each (even a tiny) mouse position change is a GLFW window event. Another also, the GLFW window, when we start the application, has a predefined height and width. Most of the applications nowadays provide the ability to change the window size. Guess what, every (even a tiny) window size change is a GLFW event.

So to repeat, for this lesson we will need these events:

- window resize events (framebuffer events)
- cursor position events 
- mouse button press events
- mouse scroll events


### 1.1.2. Input Reading Using GLFW

```C++
// window.hpp
static void framebuffer_size_callback(GLFWwindow* window,
                                      int width,
                                      int height);

static void mouse_button_callback(GLFWwindow* window,
                                  int button,
                                  int action,
                                  int mods);

static void cursor_position_callback(GLFWwindow* window,
                                     double x,
                                     double y);

static void scroll_callback(GLFWwindow* window,
                            double x_offset,
                            double y_offset);

...

// Pointer to the GLFW window object
GLFWwindow* m_window;

// -----------------------------------------------------------------

// window.cpp

// Register GLFW window callables
glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);
glfwSetMouseButtonCallback(m_window, mouse_button_callback);
glfwSetCursorPosCallback(m_window, cursor_position_callback);
glfwSetScrollCallback(m_window, scroll_callback);

```

This is how we register window events callbacks using GLFW API. Let's analyze block by block to understand the full picture here.

In the purest form, GLFW constantly tracks events that happen on it's window. Whether it is a mouse position change, window size change or any other event. Even if we did not attach any callbacks, GLFW system still keeps tracking all events. With this functions `glfwSetFramebufferSizeCallback(m_window, framebuffer_size_callback);` and others, we just tell GLFW system that "hey, any event that is a window size change, please call back the the `framebuffer_size_callback`". Analogous is the other callback registering function calls.

               OPERATING SYSTEM
                      |
                      | Event occurs
                      v
               +-------------+
               | GLFW SYSTEM |
               |             |
               | Processes   |
               | the event   |
               +-------------+
                      |
                      v
             Framebuffer resized
                      |
                      v
            Is callback registered?
                      |
                +-----+-----+
                |           |
               YES          NO
                |           |
                v           v
         Invoke callback   No callback
                |          invoked
                v
    framebuffer_size_callback()
                |
                v
        Your code executes

In general, this is how a callback system works. If you attach one, on the next instance of that event your own function will be invoked.


## 1.2. Callback Functions

As you saw earlier, to each of the window event callback set, we had to tell GLFW which specific our function should be called on which GLFW event, so now we have:

```C++
                             Calls
window size change      -------------->     framebuffer_size_callback()
mouse button press      -------------->     mouse_button_callback()
cursor position change  -------------->     cursor_position_callback()
mouse scroll            -------------->     scroll_callback()
```

### 1.2.1. Definitions

First, lets understand each callback function definition and it's signature.

Let's take this example:

```C++
static void framebuffer_size_callback(GLFWwindow* window,
                                      int width,
                                      int height);
```

Why does it have to have these parameters? For me, the thing that I first did not understand was the reason of why was the `GLFWwindow* window` parameter needed.

GLFW `window` is needed, because you have to tell GLFW onto which GLFW window will the callback be registered. Know that a single GLFW application can have multiple GLFW windows.

![2 GLFW windows](assets/glfw_2_windows.png)

You can setup callbacks so that different window would have different callbacks.

WHy is `int width` and `int height` needed? The reason is because GLFW system callbacks our function it receives width and height values, so our function also has to have at least these 2 parameters. 

It does not mean that `framebuffer_size_callback` has to have only width and height parameters, it can have as many as you want, but window, width and height (in that specific order) must be included.

Analogous to `framebuffer_size_callback` parameters, our other callback functions have also parameters, that glfw callbacks those functions with.


### 1.2.2. Declaration

Now that we have a callbacks attached to GLFW system, we need to understand what our function definitions of those callbacks look like and why they ar ethe way they are.

Let's analyze them 1 by 1:

```C++
// window.hpp declarations
using FramebufferSizeCallback = std::function<void(int, int)>;

...

static void framebuffer_size_callback(GLFWwindow* window,
                                      int width,
                                      int height);

...

void on_framebuffer_size(int width, int height);

...

int m_framebuffer_width;
int m_framebuffer_height;

FramebufferSizeCallback m_framebuffer_size_callback;

...

GLFWwindow* m_window;


// window.cpp definitions

void Window::on_framebuffer_size(int width,
                                 int height)
{
    m_framebuffer_width = width;
    m_framebuffer_height = height;

    if (m_framebuffer_size_callback)
        m_framebuffer_size_callback(width, height);
}

void Window::framebuffer_size_callback(GLFWwindow* window,
                                       int width,
                                       int height)
{
    Window* self_instance = get_window(window);

    if (self_instance)
        self_instance->on_framebuffer_size(width, height);
}

```

This is what happens when GLFW calbacks our function. I don't know if there is a best approach to explaining this, but I try doing it from the bottom up.

At first we have a definition of `framebuffer_size_callback()` function. As said before, this is the the exact start of how we start processing frambuffer callback. 

What you need to notice is that this function (in the declaration part (`window.hpp`)) is a [static](https://www.geeksforgeeks.org/cpp/static-member-function-in-cpp/). It needs to be `static` because GLFW accepts only static function declarations when registering callbacks.

In the body of `framebuffer_size_callback()`, first, we get a pointer to the window that we registered in the callback, because we want to use the actual window object that we created earlier (do not forget that this function, even though is in `Window` class, but since it is static, it cannot contain any that object specific logic).

```C++
Window* self_instance = get_window(window);
```

After it, an object specific function `on_framebuffer_size()` is called. Notice, that because this is a static function, we have to first get the window object and call this function from the object.

```C++
void Window::on_framebuffer_size(int width,
                                 int height)
{
    m_framebuffer_width = width;
    m_framebuffer_height = height;

    if (m_framebuffer_size_callback)
        m_framebuffer_size_callback(width, height);
}
```

Finally, we reached an object specific member function. This is window specific code that is executed for each window instance created if the framebuffer callback was registered for that instance. 

As you can see, this is also, a very simple function. What we do, we just store the new width and height parameters. There can be many reasons why we want to store window dimensions, one of them being a getter functions for dimensions. For a more complex systems, width and height members can be used for some conditions such as "do this, if window height is this" and etc.

Also, `on_framebuffer_size()` function has a callback in itself.

```C++
if (m_framebuffer_size_callback)
    m_framebuffer_size_callback(width, height);
```

Before answering "why is this callback needed?" question, first, let's understand what `m_framebuffer_size_callback` is.

If you look at the `window.hpp` file and look for `m_framebuffer_size_callback` you can notice that is of type `FramebufferSizeCallback` which in itself is a:

```C++
using FramebufferSizeCallback = std::function<void(int, int)>;
```

[`std::function<...>(...)`](https://www.geeksforgeeks.org/cpp/std-function-in-cpp/) makes function a callable. This allows us to do 1 importatnt thing: it allows us to register another callback to this specific function callable (`m_framebuffer_size_callback`). 

As promised, now we need to understand why we there is a callback attached to `m_framebuffer_size_callback`? Why isn't another callback registered directly to `glfwSetFramebufferSizeCallback(...)`?


### 1.2.3. Callback on Callback

In the `Window` class you can notice that there is 1 additional function:

```C++
// window.hpp
void set_framebuffer_size_callback(FramebufferSizeCallback callback);

// window.cpp
void Window::set_framebuffer_size_callback(FramebufferSizeCallback callback)
{
    m_framebuffer_size_callback = std::move(callback);
}

// renderer.hpp
void set_viewport(int width, int height);

// renderer.cpp
void Renderer::set_viewport(int width, int height)
{
    glViewport(0, 0, width, height);
}

// application.cpp
m_window.set_framebuffer_size_callback(
    [this](int width, int height)
    {
        m_renderer.set_viewport(width, height);
    }
);
```

These 2 functions and an additional statement in the application file are what allow us to control the OpenGL's viewport size according to GLFW window size. In lesson 2 I have said that GLFW window size and OpenGL viewport size are related concepts, but 2 different things. 

![](assets/glfw_opengl_size_diagram.png)

Just to remind ourselves, there are 3 varying dimensions that come into play when rendering a scene:

- **GLFW** window defines the size of the application window on your screen.
- **OpenGL viewport** defines the rectangular area of the framebuffer where rendered geometry is mapped on the framebuffer.
- **OpenGL framebuffer** is a rendering target that stores pixels colors data. You can think of framebuffer's size as the resolution of your rendered geometry.

Usually, OpenGL renderes geometry into a framebuffer using a viewport that matches (you can also make it so that it would not match, but that's for another lesson) the framebuffer's dimensions. The resulting image in the default framebuffer is then displayed in the GLFW window.

Read more about OpenGL framebuffers and viewports in the [this section](#framebuffer-and-viewport).

Similar to how we registered a callback for framebuffer resize on GLFW window (here framebuffer is a different buffer than the one in OpenGL), here we are setting a callback to resize a OpenGL viewport when resizing GLFW window.

Why can't we register another callback using `glfwSetFramebufferSizeCallback(...)` function? Well, there are 2 reaons why:

1. `glfwSetFramebufferSizeCallback(...)` requires a window argument and OpenGL, actually a renderer class, has no knowledge about window.
2. Usually, GLFW functionality should be separated from OpenGL functionality, because these 2 things are 2 different concepts and we do not want to couple them tightly together due to project scaling issues. Remember SOLID principles!!!

Because we have a callback inside another callback, our function call scheme looks smth like this:

             GLFW WINDOW RESIZED
                     │
                     ▼
      ┌────────────────────────────────┐
      │ GLFW framebuffer callback      │
      │ glfwSetFramebufferSizeCallback │
      └──────────────┬─────────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Window class                 │
      │                              │
      │ m_framebuffer_size_callback  │
      │         (width, height)      │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Application callback         │
      │                              │
      │ [this](int width, int height)│
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Renderer class               │
      │                              │
      │ set_viewport(width, height)  │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌─────────────────────────────────┐
      │ OpenGL                          │
      │                                 │
      │ glViewport(0, 0, width, height) │
      └─────────────────────────────────┘

To sum it up why we need to resize a viewport when resizing a GLFW window is because if we could change the size of GLFW window without altering the dimensions of OpenGL viewport accordi gly, you would see a weird rendered view on your GLFW window.

I mean just look at what happens when I comment these lines:

```C++
// // Framebuffer
// m_window.set_framebuffer_size_callback(
//     [this](int width, int height)
//     {
//         m_renderer.set_viewport(width, height);
//     }
// );
```

This is how resizing window should properly work:

![](assets/proper_resize.png)

And this is what happens when viewport transform is not connected to window resize:

![](assets/broken_resize.png)

Do you see the difference?


# 2. Yaw, Pitch, Roll

Before understanding how we can rotate camera around an object and how to do it by tracking mouse movements, we first need to understand 3 important concepts in rendering (and actually overall in math and physics). 

These 3 concepts are:

- Yaw
- Pitch
- Roll

Remember how in lesson 5 I have spent entire sections talking about camera rotations? I specifically did not include this terminology, because I wanted you to focus specifically on mathematical part of rotations. Because we understood the mathematical part of rotations (at least I hope that we did), we can be fancy and use these 3 new words.

So what are they? I hope this image will be self explanatory.

![yaw, pitch, roll](assets/yaw_pitch_roll.png)

From this image, we can understand that:

- **Yaw** is a rotation around the Y axis
- **Pitch** is a rotation around X axis
- **Roll** is a rotation around Z axis

Great, we know their definitions, but we still do not know what is a positive and negative rotation around each axis.


## 2.1. World Space Axes

First of all, let's again understand the axes directions and positive rotations. We have to set the rules to tell what is positive and negative rotation and what is up - down, left - right, forward - backward.

What I like to do for these conventions is follow a pure math. In school we learned that a positive rotation is a counterclockwise if our +X is pointing right and +Y is pointing up. Following this example let's build our axes.

Because the camera is orbiting an object (and not being rotated itself), we have to draw axes from that object's perspective, or rather from a perspective of the origin.

Where is the forward and backward for that object? This is the key rule, according to which we will build all the remaining axes. In lesson 5 we learned that -Z axis is pointing towards the screen when the camera is put at the initial position. Since the camera is looking at the object at the object at the origin it must mean that for that object the +Z forward for it.

So now we can say that for the object at the origin (0, 0, 0), the forward direction would be like looking directly forward.

Ok, now in the world coordinates, what is right and up (+X and +Y axes)? For this configuration we can imagine primary math classes, where we always said that +X is right and +Y is up. So we can apply the same rules for the object at the origin also.

So now, from the point of view of the object at the origin we have these axes and it's configurations:

- +X ---> right
- +Y ---> up
- +Z ---> forward

Great, we have set the rules for the world space. Now how about a camera, how would these coordinates look like from the camera point of view?

When creating camera, a simple rule we can foloow is to put the camera at the model space coords: $(0, 0, +z)$ when we are creating a camera object. Ok, we have a camera position, now what about where the camera looks?

In this lesson, one of the goals is to allow the users to control the camera, Since the object is stationary, with control we are essentially just changing the orbital position of the camera. Since camera is orbiting, it will always look into the same point in space and the best place to at (at least for this lesson) is the origin (where we have our pyramid created).


## 2.2. Positive Rotations

We defind axes, we need to define what are positive rotations. Since the camera is the one that is being rotated around the origin, the positive rotation is defined relative to the origin. 

Now looking back at the original image at the start of this section, you can notice that all of the rotations are considered positive if it is counter clockwise.

You might ask me: "How did you come up with these graphs? Why some axes are positive when they point down?". The reason behind these is the just the way I decided to follow my own convention.

Each of the 3 graphs have 1 thing in commong. The main axis of rotation points towards the screen (forward) and because of it and the way we have set up our 3D world space coords, we have the rotation graphs.

I mean just think about it, if we have an initial position of (0, 0, 0) and look in the +Z direction, then +Y is up and +X is right. When we look directly to +Y, then the X axis is horizontal and Z axis is vertical, where +Z points down. The exact same rules were applied for the pitch and roll graphs.

When I had the 3 graphs set up, I decided that for each of the graph the positive rotation will be counter clockwise.

The main thing is that after we have set up these rules, no matter what happens next in the future, we always have to abide by these rules, otherwise, a weird behavior will happen if we apply rotations with different rules.

Also, you can create your own rules. Whatever makes you feel happy or makes it easier to apply rotations. Just make sure that after designing your rules, do not change them later in the future (I mean do not mix up your rules when developing you rotations calculations and logic).

We now have a basic knowledge about yaw, pitch and roll, now let's understand how to convert user input and window events into an actual camera rotations.


# 3. Mouse Movement Tracking

We have just learnt how GLFW events and callbacks on these events work. Now, we can understand how to track mouse movements. 

In this lesson, we need to track mouse movements in order to control the orbital camera. The goal is to press a mouse button (while the cursor is on the GLFW window) and then move the mouse and see how a camera view angle (actually there are angles (plural), because we are in 3D envitonment) changes. The end goal of a orbital camera rotations can be seen at the top of the lesson, in the first gif.

## 3.1. Input Reading

I will not repeat again how to set up callbacks, instead I will just output a necessary piece of code and draw a scheme showing where is called what and what is the flow from process from when GLFW detects mouse move to when the `CameraOrbitController` class receives the event.

```C++
// window.cpp
glfwSetCursorPosCallback(m_window, cursor_position_callback);

void Window::cursor_position_callback(GLFWwindow* window,
                                      double x,
                                      double y)
{
    Window* self_instance = get_window(window);

    if (self_instance)
        self_instance->on_cursor_position(x, y);
}

void Window::on_cursor_position(double x,
                                double y)
{
    if (m_cursor_position_callback)
        m_cursor_position_callback(x, y);
}

// application.cpp
m_window.set_cursor_position_callback(
    [this](double x, double y)
    {
        const bool is_ctrl_down =
            m_window.is_key_pressed(GLFW_KEY_LEFT_CONTROL) ||
            m_window.is_key_pressed(GLFW_KEY_RIGHT_CONTROL);

        m_camera_controller.on_cursor_position(x,
                                               y,
                                               is_ctrl_down);
    }
);

// camera_orbit_controller.hpp
void on_cursor_position(double x,
                        double y,
                        bool is_ctrl_down);
```

This scheme explains how this piece of code works:

                MOUSE MOVED
                     │
                     ▼
      ┌──────────────────────────────┐
      │ GLFW cursor position callback│
      │                              │
      │ glfwSetCursorPosCallback(...)│
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Window class                 │
      │                              │
      │ cursor_position_callback()   │
      │             │                │
      │             ▼                │
      │ on_cursor_position(x, y)     │
      │             │                │
      │             ▼                │
      │ m_cursor_position_callback   │
      │          (x, y)              │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Application callback         │
      │                              │
      │ [this](double x, double y)   │
      │                              │
      │ Check CTRL key state         │
      └──────────────┬───────────────┘
                     │
                     ▼
        ┌────────────────────────┐
        │ CameraOrbitController  │
        │                        │
        │ on_cursor_position     │
        │ (x, y, is_ctrl_down)   │
        └────────────────────────┘

This flow is essentially the same as for the framebuffer resize callbacks logic, but the output is a bit different. With these callbacks we want to pass 2 things to a camera orbit controller:

1. x and y coordinates of a cursor on the GLFW window
2. Whether or not the `ctrl` button is pressed

With the knowledge of these 2 things `CameraOrbitController` can transform changing cursor position to a camera rotation around the pyramid. Let's see how this magic happens inside.


## 3.2. Input Processing

### 3.2.1. Mouse Input to Camera Rotation

We need input processing for a simple reason: we want to tell the camera how to rotate around the pyramid given yaw, pitch and roll.

Below is a piece of code, that does this magic, i.e. that transforms x and y position to yaw and pitch:

```
          transformation to
(dx, dy) -----------------------> (yaw, pitch)


                      transformation to
(dx, is_ctrl_down) -----------------------> (roll)
```

```C++
namespace
{
    constexpr float MOUSE_ORBIT_X_SENSITIVITY = 0.005f;
    constexpr float MOUSE_ORBIT_Y_SENSITIVITY = 0.005f;
    constexpr float MOUSE_ROLL_SENSITIVITY = 0.005f;
    constexpr float MOUSE_ZOOM_SENSITIVITY = 0.2f;
}

...

void CameraOrbitController::on_mouse_button(int button, int action)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT)
        return;

    if (action == GLFW_PRESS)
    {
        m_is_left_mouse_down = true;
        m_has_last_mouse_position = false;
    }
    else if (action == GLFW_RELEASE)
    {
        m_is_left_mouse_down = false;
    }
}

void CameraOrbitController::on_cursor_position(double x,
                                               double y,
                                               bool is_ctrl_down)
{
    if (!m_is_left_mouse_down)
        return;

    if (!m_has_last_mouse_position)
    {
        m_last_mouse_x = x;
        m_last_mouse_y = y;
        m_has_last_mouse_position = true;
        return;
    }

    const float dx = static_cast<float>(x - m_last_mouse_x);
    const float dy = static_cast<float>(y - m_last_mouse_y);

    m_last_mouse_x = x;
    m_last_mouse_y = y;

    if (is_ctrl_down)
    {
        m_camera.roll(dx * MOUSE_ROLL_SENSITIVITY);
        return;
    }

    m_camera.orbit(-dx * MOUSE_ORBIT_X_SENSITIVITY,
                   dy * MOUSE_ORBIT_Y_SENSITIVITY);
}
```

Before we start, here you can see another callback function that we have set up exactly the as window size change and mouse movement change. It is `on_mouse_button(...)` function. It is yet another callback that's only goal is to track if the mouse button has been pressed.

We need this functionality, because we only want to rotate the camera when moving mouse if the left button of the mouse is pressed. Of course we can remove this callback, but then it would look weird if the camera would be rotated only with mouse movements itself, thus making the user experience awkward.

The goal of this callback is to tell whether or not the left mouse button is pressed or not. Now let's understand what these 2 functions do combined.

What `on_mouse_button(...)` and `on_cursor_position(...)` and is doing can be summarized by this scheme:

         ┌────────────────────────┐
         │ CameraOrbitController  │
         │                        │
         │ on_cursor_position     │
         │ (x, y, is_ctrl_down)   │
         └────────────────────────┘
                     │
                     ▼
              Left mouse down?
                 /        \
               NO          YES
               │            │
               ▼            ▼
             Return     Last position
                        initialized?
                         /       \
                       NO         YES
                       │           │
                       ▼           ▼
                 Save cursor   Calculate dx, dy
                 position      and update position
                       │           │
                       ▼           ▼
                 Set initialized  CTRL down?
                 to true          /       \
                       │        YES        NO
                       ▼         │          │
                     Return      ▼          ▼
                            ┌──────────┐ ┌──────────┐
                            │ Camera   │ │ Camera   │
                            │ roll()   │ │ orbit()  │
                            └──────────┘ └──────────┘

For now, let's ignore the roll, we will understand it immediately after realizing how yaw and pitch calculation happens.

First of all, as mentioned earlier, we need to only track the mouse movements if the left mouse button is pressed. If it is not pressed - perform no calculations. This is exactly what this does:

```C++
if (button != GLFW_MOUSE_BUTTON_LEFT)
    return;
```

What happens if we press the left mouse button?

```C++
if (action == GLFW_PRESS)
{
    m_is_left_mouse_down = true;
    m_has_last_mouse_position = false;
}
```

Immediately, 2 flags come are set:

- `m_is_left_mouse_down` flag tells our class (`CameraOrbitController`) that GLFW detected a left mouse click. We need it, because we have to have some way of telling our program "Hey, left mouse click was detected. From now process any incoming cursor position change.".
- `m_has_last_mouse_position` flag tells if we have a valid previous cursor position to calculate the movement from. We cannot calculate change in x and y if we did not store the previous mose position. with this flag we indicate that we can start saving mouse position coordinates moving forward.

We pressed a button, and these 2 flags got set, what happens next? If we do not move our mouse accross GLFW window, nothing really happens, because `on_cursor_position(...)` only gets called if GLFW detects mouse movement. What happens if we move mouse?

```C++
if (!m_is_left_mouse_down)
    return;

if (!m_has_last_mouse_position)
{
    m_last_mouse_x = x;
    m_last_mouse_y = y;
    m_has_last_mouse_position = true;
    return;
}
```

We immediately hit a 2 `if` statements. What do both of them do?

The first if: `if (!m_is_left_mouse_down)` checks if the mouse button is pressed. If not, no need to perform any operations, immediately return. We do not need to calculate and waste our performance for events that will not trigger camera rotation.

The second if: `if (!m_has_last_mouse_position)` is what stores the mouse position and, sort of, is the entry point from which we can start to calculate the rotation based on mouse movement. We store mouse `x` and `y` coords and also change the state `m_has_last_mouse_position` to `true` so that for later mouse movement events, we immediately skip this `if` statement and proceed directly to calculation.

```C++
const float dx = static_cast<float>(x - m_last_mouse_x);
const float dy = static_cast<float>(y - m_last_mouse_y);
```

Simple math, store the change in cursor (mouse) position. We know the currecnt `x` and `y`, and we know the previouse values `m_last_mouse_x` and `m_last_mouse_y`.

```C++
m_last_mouse_x = x;
m_last_mouse_y = y;
```

For the aforementioned reasons, we need to store the current coordinates, which are the previous coordinates in the next time, this callback is called.

```C++
if (is_ctrl_down)
{
    m_camera.roll(dx * MOUSE_ROLL_SENSITIVITY);
    return;
}

m_camera.orbit(-dx * MOUSE_ORBIT_X_SENSITIVITY,
                dy * MOUSE_ORBIT_Y_SENSITIVITY);
```

Once we know the change for both coordinates, we can call a camera objct so that internally it could rotate the camera. 

If we look again at the `orbit(float yaw_delta, float pitch_delta)` function, it expects yaw and pitch values. The question is "how do we transform a simple change in `dx`, `dy` and ctrl + `dx` to yaw, pitch, roll?".

The idea is simple. Remember, how the very early webpages had the drag for scrolling? Probobly not, because that happened in the 80s. Imagine, that instead of a mouse scroll, you had to press a mouse button and then drag it either up or down, in order to to see what is up or downin the webpage. Here, we are actually doing the same thing. By dragging our mouse (once the left mouse button is pressed) we are changing the corresponding camera rotation.

The defined rules are as follows:

```
       dx -----> yaw
       dy -----> pitch
ctrl + dx -----> yaw
```

`MOUSE_ORBIT_X_SENSITIVITY`, `MOUSE_ORBIT_Y_SENSITIVITY`, `MOUSE_ROLL_SENSITIVITY` are just 3 constants that let's us control how fast does the change in x or y coordinate affect the rotation value. Later, it is preffered to make these constants controllable by the user.

So that is, essentially, it. We learned to transform the mouse input to an actual camera rotation around the pyramid.


### 3.2.2. Scroll to Camera Zoom

The same exact analogy and processes apply to camera zoom. To sum it up, this graph explicitly tells how we are processing mouse from when the mouse wheel is scrolled, to when the camera zoom activates:

            MOUSE SCROLL WHEEL
                     │
                     ▼
      ┌──────────────────────────────┐
      │ GLFW scroll callback         │
      │                              │
      │ glfwSetScrollCallback(...)   │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Window class                 │
      │                              │
      │ scroll_callback()            │
      │              │               │
      │              ▼               │
      │ on_scroll(y_offset)          │
      │              │               │
      │              ▼               │
      │ m_scroll_callback            │
      │       (y_offset)             │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ Application callback         │
      │                              │
      │ [this](double y_offset)      │
      │              │               │
      │              ▼               │
      │ m_camera_controller          │
      │   .on_mouse_scroll(y_offset) │
      └──────────────┬───────────────┘
                     │
                     ▼
      ┌──────────────────────────────┐
      │ CameraOrbitController        │
      │                              │
      │ on_mouse_scroll(y_offset)    │
      └──────────────┬───────────────┘
                     │
                     ▼
           Calculate zoom amount
                     │
                     ▼
             -y_offset * 0.2f
                     │
                     ▼
             ┌──────────────┐
             │    Camera    │
             │    zoom()    │
             └──────────────┘


# 4. Quaternion Fundamentals

## 4.0. Different Vector Notation

One last thing before learning about quaternions is the different vector notation we are going to use. I want to clarify that this notation is not specific to quaternions. We can rewrite any 4D vector using this notation

$$
\vec{v}=(w,x,y,z)
$$

$$
\boxed{\vec{v}=(w,\vec{u}),\qquad \vec{u}=(x,y,z)}
$$

And the mathematics remains exactly the same.

For example, let's take two 4D vectors:

$$
\vec{a} = (1,2,3,4)
$$

$$
\vec{b} = (5,6,7,8)
$$

We can rewrite them by separating the first component (scalar) from the remaining three components (3D vector):

$$
\vec{a} = (1,\vec{u}), \qquad \vec{u} = (2,3,4)
$$

$$
\vec{b} = (5,\vec{v}), \qquad \vec{v} = (6,7,8)
$$

Nothing has changed. Both vectors still contain exactly four numerical components. We have simply grouped the last three components into a 3D vector.

But does this change how mathematical operations work? Let's find out by calculating the dot product using both notations.

**First, using the standard 4D vector notation:**

$$
\vec{a}\cdot\vec{b}
=
1\cdot5+2\cdot6+3\cdot7+4\cdot8
$$

$$
=5+12+21+32
$$

$$
\boxed{\vec{a}\cdot\vec{b}=70}
$$

**Now, using our scalar-vector notation:**

Remember that:

$$
\vec{a}=(1,\vec{u})
$$

$$
\vec{b}=(5,\vec{v})
$$

Since we separated the first component from the remaining three, we can calculate the dot product as:

$$
\vec{a}\cdot\vec{b}
=
1\cdot5+\vec{u}\cdot\vec{v}
$$

First, calculate the dot product of our two 3D vectors:

$$
\vec{u}\cdot\vec{v}
=
2\cdot6+3\cdot7+4\cdot8
$$

$$
=12+21+32=65
$$

Now substitute this result:

$$
\vec{a}\cdot\vec{b}=5+65
$$

$$
\boxed{\vec{a}\cdot\vec{b}=70}
$$

**Notice that both notations produce exactly the same result!**

This demonstrates that writing a 4D vector as a combination of a scalar and a 3D vector does not change its mathematical meaning.

In general:

$$
\boxed{
(w,x,y,z)\longleftrightarrow(w,\vec{v}),
\qquad \vec{v}=(x,y,z)
}
$$

We are simply choosing a different way to represent the same four components.

This notation will become particularly useful when working with quaternions, because quaternion multiplication can be expressed using the familiar dot product and cross product operations.

In order to understand what quaternions are, first, I suggest to make a little side step, by learning what Euler angles are, because understanding them will allow us unlock the real power of quaternions when dealing with 3D rotations.

## 4.1. Euler Angles

Euler angles - is just a fancy name for usual angles that we use everyday. For example: "roatate 90&deg; to the left", or "raise your head 45&deg; to see what is above" and etc.. 

To be more precise, **euler angles** are a set of 3 numerical values that describe a 3D orientation. Those 3 values are:

- Yaw
- Pitch
- Roll

There is no difference if we express those angles in degrees, or more mathematically natural way, in radians.

Here are a few examples of eurler angles:

$
    (45^\circ, 120^\circ, -90^\circ) - \text{degrees} \\
    (\pi / 4, 3\pi / 5, -\pi) - \text{radians}
$

Just remember that eurler angles describe rotations in **3D** environment, not 2D or 4D or any other dimension.


## 4.2. Gimbal Lock

Since Euler angles are so easy to understand, why is there a need to use anything other than them? Well, judging by the name of this section, I bet you can already guess that Euler angles have a major drawback when dealing with rotations in 3D space.

But how exactly does gimbal lock happen? Let's try to understand it mathematically.

Remember from our previous lesson that we can represent rotations using rotation matrices. Since we have three axes, we also have three corresponding rotation matrices.

**Rotation around the X-axis (Pitch):**

$$
R_x(\theta) =
\begin{bmatrix}
1 & 0 & 0 \\
0 & \cos\theta & -\sin\theta \\
0 & \sin\theta & \cos\theta
\end{bmatrix}
$$

**Rotation around the Y-axis (Yaw):**

$$
R_y(\psi) =
\begin{bmatrix}
\cos\psi & 0 & \sin\psi \\
0 & 1 & 0 \\
-\sin\psi & 0 & \cos\psi
\end{bmatrix}
$$

**Rotation around the Z-axis (Roll):**

$$
R_z(\phi) =
\begin{bmatrix}
\cos\phi & -\sin\phi & 0 \\
\sin\phi & \cos\phi & 0 \\
0 & 0 & 1
\end{bmatrix}
$$

Where:

- $\theta$ (theta) represents pitch (X-axis).
- $\psi$ (psi) represents yaw (Y-axis).
- $\phi$ (phi) represents roll (Z-axis).

To describe the final orientation of our camera, we can combine these three rotations.

Remember that in Lesson 5, we decided to use the following rotation order:

```cpp
rotate_z * rotate_y * rotate_x
```

Mathematically, we can represent this as:

$$
\boxed{R = R_z(\phi)R_y(\psi)R_x(\theta)}
$$

Remember that matrix multiplication is performed from right to left when transforming column vectors. Therefore, our rotations are applied in the following order:

1. **Pitch ($\theta$)** — rotation around the X-axis.
2. **Yaw ($\psi$)** — rotation around the Y-axis.
3. **Roll ($\phi$)** — rotation around the Z-axis.

This is exactly the same rotation order we used in Lesson 5.

Now, let's imagine that we rotate our camera by **90° around the Y-axis**, meaning:

$$
\psi = 90^\circ = \frac{\pi}{2}
$$

We know that:

$$
\cos(90^\circ) = 0
$$

$$
\sin(90^\circ) = 1
$$

Therefore, our yaw rotation matrix becomes:

$$
R_y(90^\circ) =
\begin{bmatrix}
0 & 0 & 1 \\
0 & 1 & 0 \\
-1 & 0 & 0
\end{bmatrix}
$$

Now let's substitute this matrix into our original rotation equation:

$$
R = R_z(\phi)R_y(90^\circ)R_x(\theta)
$$

Remember that our rotation order is X → Y → Z. Therefore, the X-axis rotation is applied first, followed by the Y-axis rotation, and finally the Z-axis rotation.

Since matrix multiplication is associative, we can first combine the X-axis and Y-axis rotations, and then multiply the result by the Z-axis rotation:

$$
R = R_z(\phi)\left[R_y(90^\circ)R_x(\theta)\right]
$$

### Step 1: Multiplying the Y-axis and X-axis rotation matrices

Let's start by multiplying the yaw and pitch matrices:

$$
R_y(90^\circ)R_x(\theta) =
\begin{bmatrix}
0 & 0 & 1 \\
0 & 1 & 0 \\
-1 & 0 & 0
\end{bmatrix}
\begin{bmatrix}
1 & 0 & 0 \\
0 & \cos\theta & -\sin\theta \\
0 & \sin\theta & \cos\theta
\end{bmatrix}
$$

Remember how matrix multiplication works. To calculate a single element of the resulting matrix, we multiply the corresponding row from the first matrix by the corresponding column from the second matrix and add the results together.

For example, to calculate the element in the first row and second column, we take:

- The first row of the Y-axis rotation matrix: $(0, 0, 1)$
- The second column of the X-axis rotation matrix: $(0, \cos\theta, \sin\theta)$

We multiply their corresponding components and add them:

$$
0 \cdot 0 + 0 \cdot \cos\theta + 1 \cdot \sin\theta
$$

Which simplifies to:

$$
\sin\theta
$$

Now let's apply the same process to every element of the resulting matrix.

**First row:**

$$
\begin{aligned}
r_{11} &= 0 \cdot 1 + 0 \cdot 0 + 1 \cdot 0 = 0 \\[6pt]
r_{12} &= 0 \cdot 0 + 0 \cdot \cos\theta + 1 \cdot \sin\theta = \sin\theta \\[6pt]
r_{13} &= 0 \cdot 0 + 0 \cdot (-\sin\theta) + 1 \cdot \cos\theta = \cos\theta
\end{aligned}
$$

**Second row:**

$$
\begin{aligned}
r_{21} &= 0 \cdot 1 + 1 \cdot 0 + 0 \cdot 0 = 0 \\[6pt]
r_{22} &= 0 \cdot 0 + 1 \cdot \cos\theta + 0 \cdot \sin\theta = \cos\theta \\[6pt]
r_{23} &= 0 \cdot 0 + 1 \cdot (-\sin\theta) + 0 \cdot \cos\theta = -\sin\theta
\end{aligned}
$$

**Third row:**

$$
\begin{aligned}
r_{31} &= (-1) \cdot 1 + 0 \cdot 0 + 0 \cdot 0 = -1 \\[6pt]
r_{32} &= (-1) \cdot 0 + 0 \cdot \cos\theta + 0 \cdot \sin\theta = 0 \\[6pt]
r_{33} &= (-1) \cdot 0 + 0 \cdot (-\sin\theta) + 0 \cdot \cos\theta = 0
\end{aligned}
$$

Now we can put all nine calculated elements into a single matrix:

$$
R_y(90^\circ)R_x(\theta) =
\begin{bmatrix}
0 & \sin\theta & \cos\theta \\
0 & \cos\theta & -\sin\theta \\
-1 & 0 & 0
\end{bmatrix}
$$

Great! We have successfully combined our X-axis and Y-axis rotations into a single matrix.

But remember, our original rotation equation also contained the Z-axis rotation:

$$
R = R_z(\phi)R_y(90^\circ)R_x(\theta)
$$

We still need to include it.

### Step 2: Multiplying the result by the Z-axis rotation matrix

Now let's multiply our result by the roll rotation matrix:

$$
R =
\begin{bmatrix}
\cos\phi & -\sin\phi & 0 \\
\sin\phi & \cos\phi & 0 \\
0 & 0 & 1
\end{bmatrix}
\begin{bmatrix}
0 & \sin\theta & \cos\theta \\
0 & \cos\theta & -\sin\theta \\
-1 & 0 & 0
\end{bmatrix}
$$

We follow exactly the same matrix multiplication rules as before.

Let's calculate every element individually.

**First row:**

For the element in the first row and first column:

$$
r_{11} =
\cos\phi \cdot 0
+
(-\sin\phi) \cdot 0
+
0 \cdot (-1)
$$

Therefore:

$$
r_{11} = 0
$$

For the element in the first row and second column:

$$
r_{12} =
\cos\phi \cdot \sin\theta
+
(-\sin\phi) \cdot \cos\theta
+
0 \cdot 0
$$

Therefore:

$$
r_{12} =
\cos\phi\sin\theta
-
\sin\phi\cos\theta
$$

For the element in the first row and third column:

$$
r_{13} =
\cos\phi \cdot \cos\theta
+
(-\sin\phi) \cdot (-\sin\theta)
+
0 \cdot 0
$$

Notice that multiplying two negative values produces a positive value.

Therefore:

$$
r_{13} =
\cos\phi\cos\theta
+
\sin\phi\sin\theta
$$

Our first row is now:

$$
\begin{bmatrix}
0 &
\cos\phi\sin\theta - \sin\phi\cos\theta &
\cos\phi\cos\theta + \sin\phi\sin\theta
\end{bmatrix}
$$

**Second row:**

For the element in the second row and first column:

$$
r_{21} =
\sin\phi \cdot 0
+
\cos\phi \cdot 0
+
0 \cdot (-1)
$$

Therefore:

$$
r_{21} = 0
$$

For the element in the second row and second column:

$$
r_{22} =
\sin\phi \cdot \sin\theta
+
\cos\phi \cdot \cos\theta
+
0 \cdot 0
$$

Therefore:

$$
r_{22} =
\sin\phi\sin\theta
+
\cos\phi\cos\theta
$$

For the element in the second row and third column:

$$
r_{23} =
\sin\phi \cdot \cos\theta
+
\cos\phi \cdot (-\sin\theta)
+
0 \cdot 0
$$

Therefore:

$$
r_{23} =
\sin\phi\cos\theta
-
\cos\phi\sin\theta
$$

Our second row is now:

$$
\begin{bmatrix}
0 &
\sin\phi\sin\theta + \cos\phi\cos\theta &
\sin\phi\cos\theta - \cos\phi\sin\theta
\end{bmatrix}
$$

**Third row:**

For the element in the third row and first column:

$$
r_{31} =
0 \cdot 0
+
0 \cdot 0
+
1 \cdot (-1)
$$

Therefore:

$$
r_{31} = -1
$$

For the element in the third row and second column:

$$
r_{32} =
0 \cdot \sin\theta
+
0 \cdot \cos\theta
+
1 \cdot 0
$$

Therefore:

$$
r_{32} = 0
$$

For the element in the third row and third column:

$$
r_{33} =
0 \cdot \cos\theta
+
0 \cdot (-\sin\theta)
+
1 \cdot 0
$$

Therefore:

$$
r_{33} = 0
$$

Our third row is:

$$
\begin{bmatrix}
-1 & 0 & 0
\end{bmatrix}
$$

Now that we have calculated all nine elements, we can combine them into our final rotation matrix:

$$
R =
\begin{bmatrix}
0 &
\cos\phi\sin\theta - \sin\phi\cos\theta &
\cos\phi\cos\theta + \sin\phi\sin\theta \\

0 &
\sin\phi\sin\theta + \cos\phi\cos\theta &
\sin\phi\cos\theta - \cos\phi\sin\theta \\

-1 & 0 & 0
\end{bmatrix}
$$

At first glance, this matrix might look complicated. However, something interesting happens when we simplify its elements using trigonometric identities.

### Step 3: Simplifying the rotation matrix

Remember the following trigonometric identities:

**Cosine of the difference between two angles:**

$$
\cos(A-B) = \cos A\cos B + \sin A\sin B
$$

**Sine of the difference between two angles:**

$$
\sin(A-B) = \sin A\cos B - \cos A\sin B
$$

We can use these identities to simplify the four elements in our matrix that contain trigonometric expressions.

Let's examine them one by one.

**First row, second column:**

We currently have:

$$
r_{12} =
\cos\phi\sin\theta - \sin\phi\cos\theta
$$

Since multiplication is commutative for scalar values, we can rearrange the terms:

$$
r_{12} =
\sin\theta\cos\phi - \cos\theta\sin\phi
$$

Compare this with our sine identity:

$$
\sin(A-B) = \sin A\cos B - \cos A\sin B
$$

If we substitute:

$$
A = \theta
$$

$$
B = \phi
$$

We get:

$$
\sin(\theta-\phi) =
\sin\theta\cos\phi - \cos\theta\sin\phi
$$

Therefore:

$$
\boxed{r_{12} = \sin(\theta-\phi)}
$$

**First row, third column:**

We currently have:

$$
r_{13} =
\cos\phi\cos\theta + \sin\phi\sin\theta
$$

Rearranging the terms:

$$
r_{13} =
\cos\theta\cos\phi + \sin\theta\sin\phi
$$

Compare this with our cosine identity:

$$
\cos(A-B) = \cos A\cos B + \sin A\sin B
$$

Substituting:

$$
A = \theta
$$

$$
B = \phi
$$

We get:

$$
\cos(\theta-\phi) =
\cos\theta\cos\phi + \sin\theta\sin\phi
$$

Therefore:

$$
\boxed{r_{13} = \cos(\theta-\phi)}
$$

**Second row, second column:**

We currently have:

$$
r_{22} =
\sin\phi\sin\theta + \cos\phi\cos\theta
$$

Rearranging the terms:

$$
r_{22} =
\cos\theta\cos\phi + \sin\theta\sin\phi
$$

This is the same expression we just simplified for $r_{13}$.

Therefore:

$$
\boxed{r_{22} = \cos(\theta-\phi)}
$$

**Second row, third column:**

We currently have:

$$
r_{23} =
\sin\phi\cos\theta - \cos\phi\sin\theta
$$

Rearranging the terms:

$$
r_{23} =
\cos\theta\sin\phi - \sin\theta\cos\phi
$$

Now compare this with:

$$
\sin(\theta-\phi) =
\sin\theta\cos\phi - \cos\theta\sin\phi
$$

Notice that our expression has the opposite signs.

We can factor out a negative sign:

$$
r_{23} =
-\left(
\sin\theta\cos\phi - \cos\theta\sin\phi
\right)
$$

Using our sine identity:

$$
\boxed{r_{23} = -\sin(\theta-\phi)}
$$

### Step 4: Constructing the simplified rotation matrix

Now let's return to our original result:

$$
R =
\begin{bmatrix}
0 &
\cos\phi\sin\theta - \sin\phi\cos\theta &
\cos\phi\cos\theta + \sin\phi\sin\theta \\

0 &
\sin\phi\sin\theta + \cos\phi\cos\theta &
\sin\phi\cos\theta - \cos\phi\sin\theta \\

-1 & 0 & 0
\end{bmatrix}
$$

We have just demonstrated that:

$$
\begin{aligned}
r_{12} &= \sin(\theta-\phi) \\[6pt]
r_{13} &= \cos(\theta-\phi) \\[6pt]
r_{22} &= \cos(\theta-\phi) \\[6pt]
r_{23} &= -\sin(\theta-\phi)
\end{aligned}
$$

Let's substitute these expressions into our rotation matrix.

The result is:

$$
\boxed{
R =
\begin{bmatrix}
0 & \sin(\theta-\phi) & \cos(\theta-\phi) \\
0 & \cos(\theta-\phi) & -\sin(\theta-\phi) \\
-1 & 0 & 0
\end{bmatrix}
}
$$

**Notice something strange?**

Initially, our camera's orientation was represented using three Euler angles:

$$
R = R(\theta,\psi,\phi)
$$

But after setting yaw to 90°, our rotation matrix depends only on the difference between pitch and roll:

$$
\boxed{\theta-\phi}
$$

This means that pitch and roll no longer independently affect our camera's orientation.

For example, consider these two configurations:

**Configuration 1:**

- Pitch = 30°
- Yaw = 90°
- Roll = 10°

**Configuration 2:**

- Pitch = 60°
- Yaw = 90°
- Roll = 40°

For the first configuration:

$$
\theta-\phi = 30^\circ-10^\circ = 20^\circ
$$

For the second configuration:

$$
\theta-\phi = 60^\circ-40^\circ = 20^\circ
$$

Both configurations produce exactly the same rotation matrix!

$$
\boxed{
R(30^\circ,90^\circ,10^\circ)
=
R(60^\circ,90^\circ,40^\circ)
}
$$

Here, the arguments follow the order $(\theta,\psi,\phi)$, corresponding to pitch, yaw, and roll.

**This is gimbal lock!**

When yaw reaches 90°, the effective pitch and roll axes become aligned. Because of this, changing pitch and roll no longer produces two independent rotational effects.

Although we still have three rotation angles, our Euler-angle representation has lost one independent degree of freedom at this orientation.

It is important to understand that the camera itself has not physically lost the ability to rotate. Instead, the problem comes from how we represent its orientation using three sequential Euler rotations.

Also, gimbal lock is not limited to positive 90° rotations. With our chosen rotation order, the same problem occurs when yaw reaches -90°.

More generally, the angle at which gimbal lock occurs depends on the rotation order we choose. Since we are using:

$$
R = R_z(\phi)R_y(\psi)R_x(\theta)
$$

the middle rotation is yaw, which is why gimbal lock occurs when yaw reaches $\pm90^\circ$.

To understand the gmbal lock better, please watch [this video](https://www.youtube.com/watch?v=BczeMqU_u2Y).

This raises an interesting question:

**Can we represent rotations in 3D space without running into this problem?**

Yes! And this is exactly why we are going to introduce **quaternions**.


## 4.3. Introducing Quaternions

First of all, what is a quaternion?

**Quaternion** is a 4 dimensional number system that extends complex numbers by adding 3 imaginary units (**i**, **j**, **k**).

I hope that you do rememeber what a complex number is? It is a number $z$ that has a real part $a$ and an imaginary part $bi$ where $i$ is $\sqrt{-1}$:

$$
z = a + bi
$$

If you want to learn about complex numbers, I suggest watch [these videos](https://www.khanacademy.org/math/algebra2/x2ec2f6f830c9fb89:complex) by khan academy.

A quaternion is defines as this:

$$
q = a + bi + cj + dk 
$$

or using a more familiar notation:

$$
q = w + xi + yj + zk 
$$

A quaternion has 4 real components and 3 imaginary units:

$
a \text{ - real part} \\
b, c, d \text { or } x, y, z \text{ - components of the imaginary parts} \\
i, j, k \text{ - imaginery units} \\
$

A thing to remember is that a quaternion is not a complex number - it is a 4D version made of 1 real number and 3 imaginary units

Because quaternions are an extention of complex number, some of the math rules that work for complex numbers apply for quaternions also:

$$
i^2 = j^2 = k^2 = -1 \\
i^3 = -i \\
j^3 = -j \\
k^3 = -k \\
i^4  = j^4 = k^4 = 1
$$

But what is not true is this:

$$
i \neq j \neq k
$$

We will return to why these values are not equal to each other later.

Also, what is not true is that a quaternion is a vector. **Even though a quaternion has vector components, it is incorrect to think of it as a vector itself**. A quaternion does not have a direction.

In the [4.0. section](#40-different-vector-notation) we learned how to rewrite a vector using a different notation. This is exactly where it becomes very useful, because we can also write a quaternion as this:

$$
q = (w, \vec{v})
$$

where:

$$
\vec{v} = (x, y, z)
$$

This means that we can think of a quaternion as a combination of one scalar and one 3D vector.

### 4.3.1. Quaternion Multiplication

Just remember that **quaternion multiplication is a different operation from the ordinary dot product of two 4D vectors**.

Because of this, quaternions follow these special multiplication rules:

$$
ij = k,\qquad jk = i,\qquad ki = j
$$

But reversing their order changes the sign:

$$
ji = -k,\qquad kj = -i,\qquad ik = -j
$$

This means quaternion multiplication is **not commutative in general**:

$$
\boxed{q_1q_2 \neq q_2q_1}
$$

### 4.3.1. Why does $ij = k$?

First, we need to understand that the three imaginary quaternion units represent three independent directions in 3D space:

$$
i = (1,0,0)
$$

$$
j = (0,1,0)
$$

$$
k = (0,0,1)
$$

These are the standard basis vectors of the imaginary part of quaternion space.

In 3D vector mathematics, we have an operation called the **cross product**.

For two vectors $\mathbf{a}$ and $\mathbf{b}$, their cross product produces a vector perpendicular to both.

For the standard basis vectors:

$$
\mathbf{e}_x \times \mathbf{e}_y = \mathbf{e}_z
$$

$$
\mathbf{e}_y \times \mathbf{e}_z = \mathbf{e}_x
$$

$$
\mathbf{e}_z \times \mathbf{e}_x = \mathbf{e}_y
$$

These relationships follow the **right-hand rule**.

Now, quaternion multiplication of two pure imaginary quaternions can be expressed using the dot product and cross product:

$$
\boxed{uv = -u\cdot v + u\times v}
$$

Here, $u$ and $v$ are interpreted as 3D vectors, the dot product produces the scalar part, and the cross product produces the imaginary part.

Let's calculate $ij$.

Since $i$ and $j$ represent perpendicular directions, their dot product is zero:

$$
i\cdot j = 0
$$

Their cross product is:

$$
i\times j = k
$$

Therefore:

$$
ij = -i\cdot j + i\times j
$$

Substituting:

$$
ij = -0 + k
$$

Which gives:

$$
\boxed{ij = k}
$$

The same reasoning applies to the other two products:

$$
jk = -j\cdot k + j\times k
$$

Since the dot product is zero and the cross product gives $i$:

$$
\boxed{jk = i}
$$

Similarly:

$$
ki = -k\cdot i + k\times i
$$

Therefore:

$$
\boxed{ki = j}
$$

**Important:** This is a geometric explanation of the quaternion multiplication rules, not an independent proof of why the rules must exist.

The identity

$$
uv = -u\cdot v + u\times v
$$

is itself a consequence of the standard definition of quaternion multiplication.

In other words, mathematicians define quaternion multiplication so that these relationships hold. The connection to the cross product helps us understand their geometric meaning.


### 4.3.2. Proving that $ji = -k$

We already know:

$$
ij = k
$$

Multiply both sides by $i$ on the left:

$$
i(ij) = ik
$$

Using associativity:

$$
(i^2)j = ik
$$

Since $i^2 = -1$:

$$
-j = ik
$$

Therefore:

$$
\boxed{ik = -j}
$$

Now multiply $ik = -j$ by $i$ on the right:

$$
(ik)i = -ji
$$

Using associativity:

$$
i(ki) = -ji
$$

Since $ki = j$:

$$
ij = -ji
$$

And because $ij = k$:

$$
\boxed{ji = -k}
$$

The exact same logic applies to the other two equations:

$$
kj = -i,\qquad ik = -j
$$

### 4.3.3 Why does reversing the order change the sign?

We can also understand this geometrically.

Remember that the cross product is **anticommutative**:

$$
\boxed{u\times v = -(v\times u)}
$$

For example:

$$
i\times j = k
$$

But:

$$
j\times i = -k
$$

Since the quaternion imaginary units are perpendicular, their dot products are zero.

Therefore:

$$
ij = -i\cdot j + i\times j = k
$$

While:

$$
ji = -j\cdot i + j\times i = -k
$$

This explains geometrically why reversing the multiplication order changes the sign.


### 4.3.4. Why $i \neq j \neq k$?

Even though this is true:

$$
i^2 = j^2 = k^2 = -1 \\
$$

we cannot say that each of them are equal in the same way that if:

$$
x^2 = 4 \\
y^2 = 4 \\
$$ 

then automatically:

$$
x \neq y
$$

because there can be more than a single path that leads to the same answer:

$$
\begin{aligned}
    &x = 2 \\
    &y = -2
\end{aligned}
$$

A kind of similar logic applies to the quaternions as well.

Each imaginary unit represents a different basis direction (vector) in the imaginary part of the quaternion space:

$$
\begin{aligned}
    i &= (0,1,0,0)\\
    j &= (0,0,1,0)\\
    k &= (0,0,0,1)
\end{aligned}
$$

If we only take the immaginary part, then these 3 axes look exactly the same as the basis vectors of our known 3D world:

$$
\begin{aligned}
    i &= (1,0,0) \qquad &\vec{x} &= (1,0,0)\\
    j &= (0,1,0) \qquad &\vec{y} &= (0,1,0)\\
    k &= (0,0,1) \qquad &\vec{z} &= (0,0,1)
\end{aligned}
$$

We can also prove that the imaginary units cannot be equal using the quaternion multiplication rules.

We already know that:

$$
ij = k
$$

and:

$$
ji = -k
$$

Now, let's assume that:

$$
i = j
$$

If this were true, then:

$$
ij = ii = i^2 = -1
$$

Similarly:

$$
ji = ii = i^2 = -1
$$

This would mean that:

$$
ij = ji
$$

However, according to the quaternion multiplication rules:

$$
ij = k,\qquad ji = -k
$$

Therefore:

$$
k = -k
$$

Adding $k$ to both sides:

$$
2k = 0
$$

Dividing both sides by $2$:

$$
k = 0
$$

But we already know that:

$$
k^2 = -1
$$

Substituting $k = 0$ would give us:

$$
0^2 = -1
$$

Which means:

$$
0 = -1
$$

This is a **contradiction**. Therefore, our original assumption that $i = j$ must be false:

$$
\boxed{i \neq j}
$$

The exact same reasoning can be applied to the other imaginary units, giving us:

$$
\boxed{i \neq j,\qquad j \neq k,\qquad k \neq i}
$$

Therefore, even though all three imaginary units satisfy:

$$
i^2 = j^2 = k^2 = -1
$$

They are three distinct imaginary units and cannot be equal to one another.


### 4.3.5. Summary

The fundamental quaternion multiplication identities are:

$$
\boxed{
\begin{aligned}
i^2 &= j^2 = k^2 = -1\\
ij &= k,\qquad ji = -k\\
jk &= i,\qquad kj = -i\\
ki &= j,\qquad ik = -j
\end{aligned}
}
$$

These rules define how the quaternion imaginary units interact.

In the following few sections, we will learn another basic quaternion math principles that we need to know in order to integrate them into our camera.


## 4.4. Quaternion Magnitude

Remember that when working with ordinary 3D vectors, we can calculate their magnitude (length) using the following formula:

$$
|\vec{v}|=\sqrt{x^2+y^2+z^2}
$$

Similarly, since a quaternion contains four numerical components, we can calculate its magnitude using the same principle.

Given a quaternion:

$$
q=w+xi+yj+zk
$$

Its magnitude is defined as:

$$
\boxed{|q|=\sqrt{w^2+x^2+y^2+z^2}}
$$

For example, let's take the following quaternion:

$$
q=(1,2,3,4)
$$

Its magnitude would be:

$$
|q|=\sqrt{1^2+2^2+3^2+4^2}
$$

$$
|q|=\sqrt{1+4+9+16}
$$

$$
\boxed{|q|=\sqrt{30}\approx5.477}
$$

Simple enough, but why do we need to know the magnitude of a quaternion when all we want to do is rotate our camera?

The reason is that when representing 3D rotations in our camera, we want to work with quaternions that have a magnitude equal to one:

$$
\boxed{|q|=1}
$$

Such quaternions are called unit quaternions.


## 4.5. Unit Quaternions

Remember that when working with ordinary vectors, we have a concept called a unit vector. A unit vector is simply a vector whose magnitude is equal to one.

The exact same concept applies to quaternions.

A unit quaternion is a quaternion whose magnitude is equal to one:

$$
\boxed{|q|=1}
$$

Since we already know how to calculate the magnitude of a quaternion:

$$
|q|=\sqrt{w^2+x^2+y^2+z^2}
$$

we can say that for every unit quaternion, the following condition must be satisfied:

$$
\boxed{w^2+x^2+y^2+z^2=1}
$$

When working with camera rotations, we always have to keep the magnitude of the rotation quaternion equal to 1. Why is it the case, will be covered later, just know that now.


## 4.6. Quaternion Normalization

Now that we know what a unit quaternion is, the next question is: how can we convert an ordinary quaternion into a unit quaternion? This process is called quaternion normalization.

Remember that when working with ordinary vectors, we can normalize a vector by dividing each of its components by its magnitude. The exact same concept applies to quaternions.

Normalization Formula

Given a quaternion:

$$
q=w+xi+yj+zk
$$

We can normalize it by dividing each of its components by its magnitude:

$$
\boxed{\hat{q}=\frac{q}{|q|}}
$$

Where $\hat{q}$ represents the normalized quaternion.

If we expand this formula, we get:

$$
\hat{q}=
\frac{w}{|q|}
+\frac{x}{|q|}i
+\frac{y}{|q|}j
+\frac{z}{|q|}k
$$

Since we already know how to calculate the magnitude of a quaternion, we can write the complete formula as:

$$
\boxed{
\hat{q}=
\frac{w+xi+yj+zk}
{\sqrt{w^2+x^2+y^2+z^2}}
}
$$

Example

Suppose we have the following quaternion:

$$
q=2+2i+2j+2k
$$

First, we calculate its magnitude:

$$
|q|=\sqrt{2^2+2^2+2^2+2^2}
$$

$$
|q|=\sqrt{16}=4
$$

Next, we divide each component by the calculated magnitude:

$$
\hat{q}=
\frac{2}{4}
+\frac{2}{4}i
+\frac{2}{4}j
+\frac{2}{4}k
$$

Therefore, our normalized quaternion is:

$$
\boxed{\hat{q}=0.5+0.5i+0.5j+0.5k}
$$

We can verify that the resulting quaternion is indeed a unit quaternion by calculating its magnitude:

$$
|\hat{q}|=\sqrt{0.5^2+0.5^2+0.5^2+0.5^2}
$$

$$
|\hat{q}|=\sqrt{1}=1
$$

As we can see, the magnitude of our quaternion is now equal to one.

Why Does Normalization Work?

When we divide a nonzero quaternion by its magnitude, the magnitude of the resulting quaternion becomes:

$$
|\hat{q}|=
\left|\frac{q}{|q|}\right|
=\frac{|q|}{|q|}
=1
$$

Therefore, regardless of the original magnitude, normalization always produces a unit quaternion, provided that the original quaternion is not a zero quaternion.

One thing to keep in mind is that a zero quaternion cannot be normalized because its magnitude is zero, and division by zero is undefined.


## 4.7. Quaternion Conjugate

Another important concept when working with quaternions is the **quaternion conjugate**.

The conjugate of a quaternion is obtained by keeping its real part unchanged and reversing the signs of its imaginary components.

Given a quaternion:

$$
q=w+xi+yj+zk
$$

Its conjugate is defined as:

$$
\boxed{q^*=w-xi-yj-zk}
$$

In component representation, we can write this as:

$$
q=(w,x,y,z)
$$

$$
q^*=(w,-x,-y,-z)
$$

As we can see, calculating the conjugate of a quaternion is a relatively simple operation. We simply negate the $x$, $y$, and $z$ components while leaving the $w$ component unchanged.

### 4.7.1. Example

Suppose we have the following quaternion:

$$
q=2+3i-4j+5k
$$

To calculate its conjugate, we reverse the signs of its imaginary components:

$$
\boxed{q^*=2-3i+4j-5k}
$$

### 4.7.2. Properties of Quaternion Conjugates

#### 1. Conjugation Preserves Magnitude

The magnitude of a quaternion and the magnitude of its conjugate are always equal:

$$
\boxed{|q|=|q^*|}
$$

To understand why, remember how we calculate the magnitude of a quaternion:

$$
|q|=\sqrt{w^2+x^2+y^2+z^2}
$$

If we calculate the magnitude of its conjugate, we get:

$$
|q^*|=\sqrt{w^2+(-x)^2+(-y)^2+(-z)^2}
$$

Since squaring a negative number produces the same result as squaring its positive counterpart:

$$
|q^*|=\sqrt{w^2+x^2+y^2+z^2}=|q|
$$

Therefore, calculating the conjugate of a quaternion does not change its magnitude. This also means that the conjugate of a unit quaternion is always another unit quaternion.

#### 2. Conjugating Twice Returns the Original Quaternion

If we calculate the conjugate of a quaternion's conjugate, we get the original quaternion back:

$$
\boxed{(q^*)^*=q}
$$

This makes sense because reversing the signs of the imaginary components twice restores their original signs.

#### 3. Multiplying a Quaternion by Its Conjugate

One of the most important properties of quaternion conjugates is that multiplying a quaternion by its conjugate produces a purely real quaternion whose real part is equal to the squared magnitude of the original quaternion:

$$
\boxed{qq^*=q^*q=|q|^2}
$$

In other words:

$$
qq^*=w^2+x^2+y^2+z^2
$$

All imaginary components cancel out during the multiplication.

Since we already know that the magnitude of a unit quaternion is equal to one, we can conclude that for every unit quaternion:

$$
\boxed{qq^*=q^*q=1}
$$

Remember that here, $1$ represents the real quaternion:

$$
1=1+0i+0j+0k
$$

This property will become particularly important when we introduce the quaternion inverse in the next section.


### 4.7.3. Quaternion Conjugates in Camera Rotations

When working with unit quaternions, the conjugate of a rotation quaternion represents the opposite rotation.

For example, if a unit quaternion represents a rotation of 45 degrees around a particular axis, its conjugate represents a rotation of -45 degrees around that same axis.

Quaternion conjugates are particularly useful when rotating vectors using quaternions and when calculating the inverse of a camera's orientation.

Why and how this works will be explained in later sections. For now, simply remember that the conjugate of a quaternion is obtained by reversing the signs of its imaginary components while keeping its real part unchanged.


## 4.8. Quaternion Inverse

Another important concept when working with quaternions is the **quaternion inverse**.

Before we introduce the quaternion inverse, remember that when working with ordinary real numbers, we have a concept called the multiplicative inverse.

The multiplicative inverse of a nonzero number is a number that, when multiplied by the original number, produces one.

For example, the multiplicative inverse of $5$ is $\frac{1}{5}$:

$$
5 \cdot \frac{1}{5}=1
$$

The exact same concept applies to quaternions.

### 4.8.1. Definition of a Quaternion Inverse

The inverse of a quaternion $q$ is denoted as $q^{-1}$.

When we multiply a nonzero quaternion by its inverse, the result must be equal to one:

$$
\boxed{qq^{-1}=q^{-1}q=1}
$$

Remember that in this context, $1$ represents the identity quaternion:

$$
1=1+0i+0j+0k
$$

The identity quaternion is called the identity because multiplying any quaternion by it leaves the original quaternion unchanged:

$$
q \cdot 1=1 \cdot q=q
$$

### 4.8.2. Deriving the Quaternion Inverse Formula

In the previous section, we learned that multiplying a quaternion by its conjugate produces a real number equal to the squared magnitude of the original quaternion:

$$
qq^*=|q|^2
$$

However, according to the definition of a multiplicative inverse, we want the result of our multiplication to be equal to one, not the squared magnitude.

To achieve this, we can divide both sides of the equation by the squared magnitude:

$$
\frac{qq^*}{|q|^2}=\frac{|q|^2}{|q|^2}
$$

Since the squared magnitude is a real number, we can rewrite this equation as:

$$
q\left(\frac{q^*}{|q|^2}\right)=1
$$

Notice that this satisfies the definition of a multiplicative inverse:

$$
qq^{-1}=1
$$

Therefore, we can conclude that the inverse of a quaternion is equal to its conjugate divided by its squared magnitude:

$$
\boxed{q^{-1}=\frac{q^*}{|q|^2}}
$$

Given a quaternion:

$$
q=w+xi+yj+zk
$$

Its conjugate is:

$$
q^*=w-xi-yj-zk
$$

And its squared magnitude is:

$$
|q|^2=w^2+x^2+y^2+z^2
$$

Therefore, we can write the complete quaternion inverse formula as:

$$
\boxed{
q^{-1}=
\frac{w-xi-yj-zk}{w^2+x^2+y^2+z^2}
}
$$

Keep in mind that a zero quaternion does not have an inverse because its magnitude is zero, and division by zero is undefined.

### 4.8.3. Example

Suppose we have the following quaternion:

$$
q=2+2i+2j+2k
$$

First, we calculate its conjugate:

$$
q^*=2-2i-2j-2k
$$

Next, we calculate its squared magnitude:

$$
|q|^2=2^2+2^2+2^2+2^2
$$

$$
|q|^2=4+4+4+4=16
$$

Now, we substitute these values into our quaternion inverse formula:

$$
q^{-1}=\frac{2-2i-2j-2k}{16}
$$

Dividing each component by the squared magnitude gives us:

$$
\boxed{
q^{-1}=0.125-0.125i-0.125j-0.125k
}
$$

We can verify that the calculated quaternion is indeed the inverse of our original quaternion by multiplying them together:

$$
qq^{-1}=\frac{qq^*}{16}
$$

Since $qq^*=|q|^2$:

$$
qq^{-1}=\frac{16}{16}=1
$$

As we can see, multiplying our original quaternion by its inverse produces the identity quaternion.

### 4.8.4. Inverse of a Unit Quaternion

Remember that a unit quaternion is a quaternion whose magnitude is equal to one:

$$
|q|=1
$$

If we substitute this into our quaternion inverse formula:

$$
q^{-1}=\frac{q^*}{|q|^2}
$$

We get:

$$
q^{-1}=\frac{q^*}{1^2}
$$

Which simplifies to:

$$
\boxed{q^{-1}=q^*}
$$

This reveals a very important property of unit quaternions:

**The inverse of a unit quaternion is equal to its conjugate.**

This means that when working with unit quaternions, we do not need to calculate their squared magnitude or perform any division to obtain their inverse.

Instead, we simply reverse the signs of their imaginary components:

$$
q=(w,x,y,z)
$$

$$
\boxed{q^{-1}=(w,-x,-y,-z)}
$$

This is one of the main advantages of using unit quaternions when working with rotations.


### 4.8.5. Why Do We Need Quaternion Inverses for Camera Rotations?

When a quaternion represents a rotation, its inverse represents the opposite rotation. For example, suppose we have a unit quaternion that represents a rotation of 45 degrees around a particular axis. Its inverse represents a rotation of -45 degrees around that same axis. If we apply the original rotation and then apply its inverse, we return to our original orientation.

Mathematically, this is expressed as:

$$
qq^{-1}=1
$$

Quaternion inverses are also an essential part of the mathematical operation that allows us to rotate ordinary 3D vectors using quaternions.

Since we use unit quaternions to represent camera rotations, calculating their inverses becomes a particularly simple operation:

$$
\boxed{q^{-1}=q^* \quad \text{when } |q|=1}
$$

How quaternion inverses are used to rotate vectors will be covered in later sections. For now, simply remember that the inverse allows us to reverse the rotation represented by a quaternion, and that the inverse of a unit quaternion is equal to its conjugate.


# 5. Quaternion Rotations

Perfect, now we have a basic understanding about quaternion fundamentals and their mathematical representations. We know what a quaternion is, how to multiply them together, what is a unit quaternion, conjugates, inverses and why are they needed.

Yet, we have still not answered a very important question: **How can we use quaternions to rotate something in 3D space?**

In previous lessons, we learned how to use matrices to rotate objects. In this lesson, we will learn how to use quaternions, instead of matrices to accomplish the same thing, but without the dangers of encountering Gimbal Lock.

Ok, before moving forward, we need to understand what information we have to have in order to describe a simple 3D rotation.


## 5.1. Axis-Angle Representation

Before learning how to use quaternions for rotations, we need to understand rotations from a purely geometrical perspective. 

Imagine that in 2D environment I ask you to rotate a vector by $90^\circ$. It is easy, we almost intuitively know that a vector will be rotated counterclockwise $90^\circ$. So if our initial vector position is:

$$
    \vec{v} = (1, 0)
$$

then after rotation it will point directly up:

$$
    \vec{v}' = (1, 0)
$$

But what if I asked you to rotate a vector in 3D environment? Immediately a question arises: 

**Around which axis should we rotate the vector?**

*Remember that in order to rate you have to have an independant rotation axis. To calculate how many independant rotation axes does a dimension has, follow this simple equation:*

$$
    \frac{n(n - 1)}{2} \\
    n = \text{number of dimensions}
$$

*So 2 dimensions has 1 independent rotation axis and 3 dimensions has 3 (4 would have 6).*

Since it is a 3D world, we can rotate that vector in 3 dimensions (X, Y, Z). So keep in mind that in more than 2 dimensions, we cannot specify only the rotation angle, we also need to specify the axis around which that vector will be rortated.

Remember how earlier we learned about what are yaw, pitch and roll? Well, what they have in common is that all of them specify the rotation angle and an axis of rotation. So when we say "apply $90^\circ$ yaw rotation to this vector", we immediately know around which axis the rotation will be.

When we want to mix those rotations, we have to follow the rule:

$$
R = R_z(\phi)R_y(90^\circ)R_x(\theta)
$$

But notice 1 thing. If we one to mix the rotations, we have to specify 3 angles. But here comes an interesting question: 

**Why should we limit ourselves to rotations around these 3 axes?**

There is nothing that prevents us from defining our own axis of rotation and then rotating the object around it. For example, we could say that an object will rotate around an axis that is in between X and Y axes. SO if:

$$
    \vec{x} = (1, 0, 0) \\
    \vec{y} = (0, 1, 0)
$$

then the axis between them would be:

$$
    \vec{a} = (1, 1, 0)
$$

Nothing prevents us from rotating our object around this axes as it is a perfectly valid rotation axis.

So notice one thing, we can specify the amount by which we want to rate an object and then specify a vector around which we are going to apply that rotation:

- An angle $\theta$ representing how much we want to rotate around that axis.
- A vector $\vec{n}$ representing the direction of the rotation axis.

This way of describing a rotation is called **axis-angle representation**.

Mathematically we can express it like:

$$
    \boxed{(\vec{n},\theta)}
$$


### 5.1.1. Normalizing the Rotation Axis

There is one important thing to understand about the vector representing the rotation axis.

Consider these 3 vectors:

$$
\vec{a}=(1,1,0) \\ 
\vec{b}=(2,2,0) \\
\vec{c}=(5,5,0)
$$

All these vectors point to the exact same direction, but their magnitudes are different. When we use vectors to represent the rotation, the only important thing about the vector is it's direction, we do not care how big the vector is.

Because of this rule, we must normalize any vector that is defining a rotation axis:

$$
    \boxed{\vec{n}=\frac{\vec{a}}{|\vec{a}|}}
$$

Just keep in mind, that a vector, that defines a rotation axis, it's magnitude cannot be equal to 0 (zero vector).

Let's normalize our previously defined axis:

$$
    \vec{a}=(1,1,0)
$$



First, calculate its magnitude:

$$
    |\vec{a}|=\sqrt{1^2+1^2+0^2}=\sqrt{2}
$$

Now divide each component by its magnitude:

$$
    \boxed
    {
        \vec{n}=
        \left(
        \frac{1}{\sqrt{2}},
        \frac{1}{\sqrt{2}},
        0
        \right)
    }
$$

Great, we have specified a vector that defines a rotation axis.


### 5.1.2. Direction of Rotation

Remember that earlier in this lesson we established conventions for positive and negative rotations. Since our rotation axis can now point in any direction in 3D space, we need a general rule for determining the positive direction of rotation.

For this, we can use the right-hand rule. If you point the thumb of your right hand in the direction of the rotation axis, the direction in which your remaining fingers curl represents a positive rotation around that axis.

A negative rotation happens in the opposite direction.


## 5.2. Rodrigues' Rotation Formula

In the previous section, we learned how to describe an arbitrary rotation in 3D space using axis-angle representation:

$$
\boxed{(\vec{n},\theta)}
$$

Where:

$\vec{n}$ is a normalized vector representing the rotation axis.

$\theta$ is the angle by which we want to rotate.

Great, we know how to describe a rotation, but we still do not know how to actually perform it.

Imagine that we have some arbitrary vector:

$$
\vec{v}=(v_x,v_y,v_z)
$$

And we want to rotate it around some arbitrary rotation axis:

$$
\vec{n}=(n_x,n_y,n_z)
$$

By an angle $\theta$.

How do we calculate the coordinates of the resulting vector $\vec{v}'$?

It turns out that there is a mathematical formula designed to solve exactly this problem. It is called **Rodrigues' rotation** formula. But instead of immediately looking at the formula itself, let's try to construct it ourselves using the mathematical knowledge that we have accumulated throughout these lessons.


### 5.2.1. Decomposing a Vector

Before performing any rotations, let's first understand the geometrical relationship between our vector $\vec{v}$ and our rotation axis $\vec{n}$.

Any vector $\vec{v}$ can be decomposed into 2 components relative to our rotation axis:

A component that is parallel to the rotation axis — $\vec{v}_{n\parallel}$.

A component that is perpendicular to the rotation axis — $\vec{v}_{n\perp}$.

Mathematically, we can express this relationship as:

$$
    \boxed{\vec{v}=\vec{v}_{n\parallel}+\vec{v}_{n\perp}}
$$

Why would we want to decompose our vector into these 2 components? Imagine that our rotation axis is simply the Y-axis:

$$
\vec{n}=(0,1,0)
$$

And we have a vector:

$$
\vec{v}=(3,2,4)
$$

If we rotate this vector around the Y-axis, what happens to each of its components?

Its X and Z coordinates will generally change, but its Y coordinate will always remain the same. This is because the rotation happens around the Y-axis, meaning that the component parallel to that axis is unaffected by the rotation.

In this particular example, we could decompose our vector into:

$$
\vec{v}_{n\parallel}=(0,2,0)
$$

$$
\vec{v}_{n\perp}=(3,0,4)
$$

If we add both vectors together, we get our original vector:

$$
\vec{v}=(0,2,0)+(3,0,4)
$$

$$
\vec{v}=(3,2,4)
$$

The exact same principle applies to any arbitrary rotation axis in 3D space.

**When rotating a vector around an axis, its parallel component remains unchanged, while its perpendicular component rotates around that axis. But how do we calculate these 2 components if our rotation axis is not simply the X, Y or Z axis?**

But how do we calculate these 2 components if our rotation axis is not simply the X, Y or Z axis?

#### 5.2.1.1. Calculating the Parallel Component

Before calculating the parallel component of our vector $\vec{v}$, let's first understand its geometrical relationship with our rotation axis $\vec{n}$.

Let's denote the angle between our original vector $\vec{v}$ and our rotation axis $\vec{n}$ as $\alpha$.

![Vector decomposition](assets/vector_projection.png)

Remember from basic trigonometry that the cosine of an angle in a right-angled triangle is defined as:

$$
    \cos\alpha=
    \frac{\text{adjacent}}{\text{hypotenuse}}
$$

If we look at the right-angled triangle formed by our original vector and its parallel and perpendicular components, assuming that $\alpha$ is an acute angle, we have:

- The hypotenuse — the magnitude of our original vector $|\vec{v}|$.
- The adjacent side — the magnitude of our parallel component $|\vec{v}_{n\parallel}|$.
- The opposite side — the magnitude of our perpendicular component $|\vec{v}_{n\perp}|$.

Therefore, we can express the cosine of our angle $\alpha$ as:

$$
    \cos\alpha=
    \frac{|\vec{v}_{n\parallel}|}{|\vec{v}|}
$$

Multiplying both sides of the equation by $|\vec{v}|$, we get:

$$
    |\vec{v}_{n\parallel}|=|\vec{v}|\cos\alpha
$$

Great, we now know how to calculate the magnitude of the parallel component when $\alpha$ is an acute angle.

More generally, the expression:

$$
    \boxed{|\vec{v}|\cos\alpha}
$$

Is called a **scalar projection** of our vector $\vec{v}$ onto our rotation axis $\vec{n}$.

Notice that I said scalar projection and not magnitude. This is because the scalar projection can also be negative:

- When $\alpha < 90^\circ$, the scalar projection is positive.
- When $\alpha = 90^\circ$, the scalar projection is equal to 0.
- When $\alpha > 90^\circ$, the scalar projection is negative.

A negative scalar projection simply means that our parallel component points in the opposite direction to our rotation axis.

But there is one small problem with our current formula. In order to calculate the scalar projection, we would first need to calculate the angle $\alpha$ between our 2 vectors.

Can we somehow calculate the scalar projection without explicitly calculating this angle?

Remember the geometrical definition of the dot product:

$$
    \vec{a}\cdot\vec{b}
    =
    |\vec{a}||\vec{b}|\cos\alpha
$$

Let's apply this formula to our original vector $\vec{v}$ and our normalized rotation axis $\vec{n}$:

$$
    \vec{n}\cdot\vec{v}
    =
    |\vec{n}||\vec{v}|\cos\alpha
$$

Because we normalized our rotation axis in the previous section, we know that:

$$
    |\vec{n}|=1
$$

Therefore:

$$
    \vec{n}\cdot\vec{v}
    =
    1\cdot|\vec{v}|\cos\alpha
$$

Which simplifies to:

$$
    \boxed{
        \vec{n}\cdot\vec{v}
        =
        |\vec{v}|\cos\alpha
    }
$$

Notice something interesting here. The expression on the right side of our equation is exactly the scalar projection formula that we derived earlier using basic trigonometry.

This means that by calculating the dot product between our original vector and our normalized rotation axis, we are directly calculating the scalar projection.

And we do not even need to know the angle $\alpha$!

But we still have one more problem. The scalar projection is just a numerical value, while what we actually want to calculate is a 3D vector representing the parallel component of our original vector.

Remember what happens when we multiply a normalized vector by a scalar.

For example, let's take the following normalized vector:

$$
    \vec{n}=(0,1,0)
$$

If we multiply this vector by a scalar value of 3:

$$
    3\vec{n}=3(0,1,0)
$$

We get:

$$
    3\vec{n}=(0,3,0)
$$

We have constructed a vector that points in exactly the same direction as our original normalized vector, but instead of having a magnitude of 1, it now has a magnitude of 3.

The exact same principle can be applied to our scalar projection.

We already know 2 things:

- The direction of our rotation axis — $\vec{n}$.
- How far along that direction our parallel component extends — $|\vec{v}|\cos\alpha$.

Since our rotation axis is normalized, we can simply multiply it by our calculated scalar projection:

$$
    \vec{v}_{n\parallel}
    =
    \vec{n}(|\vec{v}|\cos\alpha)
$$

But remember that we previously established that:

$$
    |\vec{v}|\cos\alpha
    =
    \vec{n}\cdot\vec{v}
$$

Since both expressions produce exactly the same scalar value, we can substitute the dot product into our parallel component formula:

$$
    \boxed{
        \vec{v}_{n\parallel}
        =
        \vec{n}(\vec{n}\cdot\vec{v})
    }
$$

This operation is called a **vector projection**.

Do not confuse scalar projection with vector projection:

- **Scalar projection** tells us how far along the direction of our rotation axis the parallel component extends.
- **Vector projection** gives us the actual vector representing that parallel component.

Mathematically, we can summarize both operations as:

$$
    \boxed{
        \begin{aligned}
            \text{Scalar projection}
            &=
            \vec{n}\cdot\vec{v}
            \\[8pt]
            \text{Vector projection}
            &=
            \vec{n}(\vec{n}\cdot\vec{v})
        \end{aligned}
    }
$$

Great, given any arbitrary 3D vector $\vec{v}$ and any normalized rotation axis $\vec{n}$, we can now calculate the component of our vector that is parallel to the rotation axis.

Keep in mind that this is the component that will remain unchanged when we perform our rotation.

#### 5.2.1.2. Calculating the Perpendicular Component

Now that we know the parallel component of our vector, calculating the perpendicular component becomes very simple.

Remember that:

$$
    \vec{v}=\vec{v}_{n\parallel}+\vec{v}_{n\perp}
$$

Moving the parallel component to the other side of the equation:

$$
    \vec{v}_{n\perp} = \vec{v}-\vec{v}_{n\parallel}
$$

Since we already know how to calculate $\vec{v}_{n\parallel}$, we can substitute its mathematical expression into our equation:

$$
    \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
$$

Great, given any arbitrary vector $\vec{v}$ and any normalized rotation axis $\vec{n}$, we can now decompose our vector into its parallel and perpendicular components.

To summarize:

$$
    \boxed{
        \begin{aligned}
            \vec{v}_{n\parallel}
            &=
            \vec{n}(\vec{n}\cdot\vec{v})
            \\[8pt]
            \vec{v}_{n\perp}
            &=
            \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
        \end{aligned}
    }
$$


### 5.2.2. Rotating the Perpendicular Component

Now comes, in my opinion, the most interesting part of this entire formula. Remember that our parallel component does not change when performing a rotation around our rotation axis.

This means that we only need to figure out how to rotate $\vec{v}_{n\perp}$.

But notice something interesting about $\vec{v}_{n\perp}$. Since it is perpendicular to our rotation axis, it lies in a plane perpendicular to that axis. No matter by how many degrees we rotate this vector around $\vec{n}$, the resulting vector will always remain in that same plane.

Do you see where this is going?

**We have essentially reduced our 3D rotation problem to a 2D rotation problem!**

Remember how at the beginning of Section 5.1 we discussed rotations in a 2D environment? For a positive counterclockwise rotation by an angle $\theta$, our 2D rotation matrix was:

$$
    R(\theta) = 
    \begin{bmatrix}
        \cos\theta & -\sin\theta \\
        \sin\theta & \cos\theta
    \end{bmatrix}
$$

If we take our original X basis vector:

$$
    \vec{e}_x=(1,0)
$$

And rotate it using our rotation matrix, we get:

$$
    \vec{e}_x'=
    \begin{bmatrix}
        \cos\theta & -\sin\theta \\
        \sin\theta & \cos\theta
    \end{bmatrix}
    \begin{bmatrix}
        1 \\
        0
    \end{bmatrix}
$$

Performing matrix-vector multiplication:

$$
    \vec{e}_x'=
    \begin{bmatrix}
        1\cdot\cos\theta-0\cdot\sin\theta \\
        1\cdot\sin\theta+0\cdot\cos\theta
    \end{bmatrix}
$$

Which simplifies to:

$$
    \vec{e}_x'=
    \begin{bmatrix}
        \cos\theta \\
        \sin\theta
    \end{bmatrix}
$$

Or, using our usual vector notation:

$$
    \vec{e}_x'=(\cos\theta,\sin\theta)
$$

So this $\vec{e}_x'$ is where the original x axis points to now after a rotation transformation.

Another way of expressing this resulting vector is as a linear combination of our original X and Y basis vectors.

Before doing so, let's remember what our original X and Y basis vectors look like:

$$
    \vec{e}_x=(1,0) \\
    \vec{e}_y=(0,1)
$$

Now let's take our resulting rotated vector:

$$
    \vec{e}_x'=(\cos\theta,\sin\theta)
$$

Since vector addition is performed component by component, we can decompose this vector into 2 separate vectors:

$$
    \vec{e}_x'=
    (\cos\theta,0)
    +
    (0,\sin\theta)
$$

Notice that the first vector contains only the X component, while the second vector contains only the Y component.

Using scalar multiplication, we can rewrite the first vector as:

$$
    (\cos\theta,0)=(1,0)\cos\theta
$$

And the second vector as:

$$
    (0,\sin\theta)=(0,1)\sin\theta
$$

Substituting both of these expressions into our rotated vector equation, we get:

$$
    \vec{e}_x'=
    (1,0)\cos\theta
    +
    (0,1)\sin\theta
$$

But remember that $(1,0)$ and $(0,1)$ are nothing other than our original X and Y basis vectors:

$$
    (1,0)=\vec{e}_x \\
    (0,1)=\vec{e}_y
$$

Therefore, we can substitute them into our equation:

$$
    \boxed{
        \vec{e}_x'=
        \vec{e}_x\cos\theta
        +
        \vec{e}_y\sin\theta
    }
$$

Notice that we have not changed anything about our resulting rotated vector. We have simply found another way of expressing the exact same vector:

$$
    \boxed{
        (\cos\theta,\sin\theta)
        =
        \vec{e}_x\cos\theta
        +
        \vec{e}_y\sin\theta
    }
$$

Instead of explicitly specifying the X and Y coordinates of our rotated vector, we are constructing it by scaling our original basis vectors and adding them together.

- $\cos\theta$ tells us by how much we need to scale our original X basis vector.
- $\sin\theta$ tells us by how much we need to scale our original Y basis vector.

But why did we spend time rewriting something that was already mathematically correct?

The advantage of this notation is that we can express our rotation using 2 perpendicular directions rather than explicitly relying on the X and Y coordinate axes.

If we can construct 2 appropriately oriented perpendicular vectors of equal magnitude within our arbitrary rotation plane in 3D space, we can apply the exact same mathematical principle to rotate a vector within that plane.

This is exactly the same mathematics that we are going to use to rotate our perpendicular vector.

There is just 1 small problem. Our plane is not necessarily the XY plane. Depending on the direction of our rotation axis $\vec{n}$, this plane can have any orientation in 3D space.

Because of this, we cannot simply use our standard X and Y basis vectors. We need to construct our own perpendicular directions within that plane.


#### 5.2.2.1. Constructing a Second Perpendicular Vector

We already have one vector that lies in our plane:

$$
    \vec{v}_{n\perp}
$$

Now we need another vector that satisfies these 3 conditions:

1. It must be perpendicular to $\vec{v}_{n\perp}$.
2. It must be perpendicular to our rotation axis $\vec{n}$, so that it lies in the same plane as $\vec{v}_{n\perp}$.
3. It must have the same magnitude as $\vec{v}_{n\perp}$.

![Perpendicular w](assets/perpendicular_w.png)

Do we know any mathematical operation that could help us construct such a vector? Yes, the cross product!

Let's construct a new vector $\vec{w}$ using the following operation:

$$
    \boxed{\vec{w}=\vec{n}\times\vec{v}_{n\perp}}
$$

Remember that the result of a cross product is perpendicular to both vectors used in the operation. Therefore, $\vec{w}$ is perpendicular to both $\vec{n}$ and $\vec{v}_{n\perp}$.

This satisfies our first 2 conditions. But what about the magnitude?

Remember the magnitude formula of a cross product:

$$
    |\vec{a}||\vec{b}|\sin\alpha
$$

Applying this formula to our vectors:

$$
    |\vec{n}||\vec{v}_{n\perp}|\sin\alpha
$$

We know that our rotation axis is normalized:

$$
    |\vec{n}|=1
$$

We also know that $\vec{v}_{n\perp}$ is perpendicular to $\vec{n}$, which means that the angle between these vectors is $90^\circ$.

Assuming $\vec{v}_{n\perp}$ is not a zero vector:

$$
    \alpha=90^\circ
$$

Therefore:

$$
    1\cdot|\vec{v}_{n\perp}|\cdot\sin90^\circ
$$

Since:

$$
    \sin90^\circ=1
$$

We get:

$$
    \boxed{|\vec{w}|=|\vec{v}_{n\perp}|}
$$

Great! Our newly constructed vector satisfies all 3 conditions.

We now have 2 perpendicular vectors of equal magnitude lying in a plane perpendicular to our rotation axis:

$$
    \vec{v}_{n\perp}
$$

$$
    \vec{w}=\vec{n}\times\vec{v}_{n\perp}
$$

Just keep in mind that the order of the cross product is important. We use $\vec{n}\times\vec{v}_{n\perp}$ and not $\vec{v}_{n\perp}\times\vec{n}$ because we want our positive rotation to follow the right-hand rule that we defined in the previous section.

#### 5.2.2.2. Performing the Rotation

Now we can apply the exact same idea that we used for our 2D rotation.

Previously, we had:

$$
    \vec{e}_x\cos\theta
    +
    \vec{e}_y\sin\theta
$$

Instead of using the standard X and Y basis vectors, we can use our newly constructed perpendicular vectors:

$$
    \vec{v}_{n\perp}\cos\theta
    +
    \vec{w}\sin\theta
$$

Since $\vec{w}$ is defined as:

$$
    \vec{w}=\vec{n}\times\vec{v}_{n\perp}
$$

We can substitute it into our equation:

$$
    \vec{v}_{n\perp}\cos\theta
    +
    (\vec{n}\times\vec{v}_{n\perp})\sin\theta
$$

And there we have it!

We have successfully rotated the perpendicular component of our original vector around an arbitrary axis in 3D space.

If $\vec{v}_{n\perp}$ happens to be a zero vector, our original vector lies entirely along the rotation axis. In that case, there is nothing to rotate, and the same formula correctly returns a zero perpendicular component.


### 5.2.3. Reconstructing the Rotated Vector

Now that we know how to rotate the perpendicular component of our original vector, there is only 1 thing left to do — reconstruct our complete rotated vector.

Remember that at the beginning of Section 5.2.1 we decomposed our original vector $\vec{v}$ into 2 separate components:

$$
    \vec{v}
    =
    \vec{v}_{n\parallel}
    +
    \vec{v}_{n\perp}
$$

We also established that when performing a rotation around our rotation axis $\vec{n}$:

- The parallel component $\vec{v}_{n\parallel}$ remains unchanged.
- The perpendicular component $\vec{v}_{n\perp}$ rotates by an angle $\theta$.

Let's denote our rotated perpendicular component as $\vec{v}_{n\perp}'$.

From our previous section, we already know how to calculate it:

$$
    \vec{v}_{n\perp}'
    =
    \vec{v}_{n\perp}\cos\theta
    +
    (\vec{n}\times\vec{v}_{n\perp})\sin\theta
$$

But keep in mind that this is not yet our complete rotated vector. So far, we have only rotated one of its 2 components.

What about our parallel component?

Since it lies along our rotation axis, its direction and magnitude remain unchanged regardless of the angle by which we perform our rotation.

Therefore:

$$
    \vec{v}_{n\parallel}'
    =
    \vec{v}_{n\parallel}
$$

Now, remember how we could construct our original vector by adding its parallel and perpendicular components together?

We can apply the exact same principle to construct our rotated vector. The only difference is that instead of using our original perpendicular component, we now use its rotated counterpart.

$$
    \vec{v}'
    =
    \vec{v}_{n\parallel}'
    +
    \vec{v}_{n\perp}'
$$

Since our parallel component remains unchanged:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}_{n\parallel}
        +
        \vec{v}_{n\perp}'
    }
$$

Since we already know the mathematical expression for our rotated perpendicular component, we can substitute it into our equation:

$$
    \vec{v}'
    =
    \vec{v}_{n\parallel}
    +
    \left(
        \vec{v}_{n\perp}\cos\theta
        +
        (\vec{n}\times\vec{v}_{n\perp})\sin\theta
    \right)
$$

Removing the unnecessary parentheses, we get:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}_{n\parallel}
        +
        \vec{v}_{n\perp}\cos\theta
        +
        (\vec{n}\times\vec{v}_{n\perp})\sin\theta
    }
$$

Let's take a moment to understand what each of these 3 terms is responsible for:

- $\vec{v}_{n\parallel}$ — preserves the component of our original vector that lies along the rotation axis.
- $\vec{v}_{n\perp}\cos\theta$ — represents the contribution along our original perpendicular direction.
- $(\vec{n}\times\vec{v}_{n\perp})\sin\theta$ — represents the contribution along our second perpendicular direction.

And there we have it!

We have successfully constructed a mathematical expression that allows us to rotate any arbitrary 3D vector around any normalized rotation axis by any angle $\theta$.

But there is still one thing that we can improve.

Notice that our current formula requires us to calculate the parallel and perpendicular components of our original vector first.

Wouldn't it be great if we could express our rotation formula using only the 3 pieces of information that we originally started with?

- Our original vector $\vec{v}$.
- Our normalized rotation axis $\vec{n}$.
- Our rotation angle $\theta$.

This is exactly what we are going to do in the next section, where we will derive the final form of Rodrigues' rotation formula.


### 5.2.4. Deriving Rodrigues' Rotation Formula

In our previous section, we successfully reconstructed our rotated vector using the following mathematical expression:

$$
    \vec{v}'
    =
    \vec{v}_{\parallel}
    +
    \vec{v}_{\perp}\cos\theta
    +
    (\vec{n}\times\vec{v}_{\perp})\sin\theta
$$

As mentioned before, there is nothing mathematically wrong with our current formula. We could already use it to rotate any arbitrary 3D vector around any normalized rotation axis.

But let's see if we can simplify it so that it would depend only on our original vector $\vec{v}$, our normalized rotation axis $\vec{n}$ and our rotation angle $\theta$.

#### 5.2.4.1. Substituting the Parallel and Perpendicular Components

Remember that in Section 5.2.1 we derived the following mathematical expressions for our parallel and perpendicular components:

$$
    \begin{aligned}
        \vec{v}_{\parallel}
        &=
        \vec{n}(\vec{n}\cdot\vec{v})
        \\[8pt]
        \vec{v}_{\perp}
        &=
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \end{aligned}
$$

Since we already know how to express both of these components using our original vector and our normalized rotation axis, we can substitute them directly into our rotation formula:

$$
    \vec{v}'
    =
    \vec{n}(\vec{n}\cdot\vec{v})
    +
    \left(
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \right)\cos\theta
    +
    \left(
        \vec{n}\times
        \left(
            \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
        \right)
    \right)\sin\theta
$$

I know that at first glance our formula looks more complicated than the one we started with, but trust me, there are a few interesting mathematical properties that will help us simplify it quite a bit.

Let's simplify our formula piece by piece.

#### 5.2.4.2. Simplifying the Cross Product

Let's first focus on the following part of our rotation formula:

$$
    \vec{n}\times
    \left(
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \right)
$$

Remember that the cross product is distributive over vector addition and subtraction.

Mathematically, this means that:

$$
    \vec{a}\times(\vec{b}-\vec{c})
    =
    \vec{a}\times\vec{b}
    -
    \vec{a}\times\vec{c}
$$

Applying this property to our expression:

$$
    \vec{n}\times
    \left(
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \right)
    =
    \vec{n}\times\vec{v}
    -
    \vec{n}\times
    \left(
        \vec{n}(\vec{n}\cdot\vec{v})
    \right)
$$

Now let's take a closer look at the second cross product:

$$
    \vec{n}\times
    \left(
        \vec{n}(\vec{n}\cdot\vec{v})
    \right)
$$

Remember that the result of a dot product is a scalar value.

This means that:

$$
    \vec{n}\cdot\vec{v}
$$

Is nothing other than a scalar by which we are multiplying our rotation axis $\vec{n}$.

Another useful property of the cross product is that scalar multiplication can be moved outside of the cross product:

$$
    \vec{a}\times(s\vec{b})
    =
    s(\vec{a}\times\vec{b})
$$

Where $s$ is some arbitrary scalar value.

Applying this property to our expression, we get:

$$
    \vec{n}\times
    \left(
        \vec{n}(\vec{n}\cdot\vec{v})
    \right)
    =
    (\vec{n}\cdot\vec{v})
    (\vec{n}\times\vec{n})
$$

Do you notice something interesting here?

We are calculating a cross product between our rotation axis and itself!

Remember the magnitude formula of a cross product:

$$
    |\vec{a}\times\vec{b}|
    =
    |\vec{a}||\vec{b}|\sin\alpha
$$

Where $\alpha$ is the angle between our 2 vectors.

Since we are calculating a cross product between 2 identical vectors, the angle between them is $0^\circ$.

Therefore:

$$
    |\vec{n}\times\vec{n}|
    =
    |\vec{n}||\vec{n}|\sin0^\circ
$$

Since:

$$
    \sin0^\circ=0
$$

We get:

$$
    |\vec{n}\times\vec{n}|=0
$$

And the only vector that has a magnitude of 0 is the zero vector:

$$
    \boxed{
        \vec{n}\times\vec{n}=\vec{0}
    }
$$

Going back to our expression:

$$
    (\vec{n}\cdot\vec{v})
    (\vec{n}\times\vec{n})
$$

We can now substitute the result of our cross product:

$$
    (\vec{n}\cdot\vec{v})\vec{0}
    =
    \vec{0}
$$

Since multiplying a zero vector by any scalar value always produces a zero vector.

Now let's go back to the expression that we were originally trying to simplify:

$$
    \vec{n}\times\vec{v}
    -
    (\vec{n}\cdot\vec{v})(\vec{n}\times\vec{n})
$$

Substituting our result:

$$
    \vec{n}\times\vec{v}-\vec{0}
$$

Which simplifies to:

$$
    \boxed{
        \vec{n}\times\vec{v}_{\perp}
        =
        \vec{n}\times\vec{v}
    }
$$

This is quite an interesting result.

It means that when calculating our second perpendicular direction, we do not actually need to calculate the perpendicular component of our original vector first.

Why does this make sense geometrically?

Remember that our original vector $\vec{v}$ consists of 2 components:

$$
    \vec{v}
    =
    \vec{v}_{\parallel}
    +
    \vec{v}_{\perp}
$$

When calculating a cross product between our rotation axis $\vec{n}$ and our original vector $\vec{v}$, the parallel component of our original vector contributes nothing to the result, because it lies along the same axis.

The cross product with the parallel component produces a zero vector, leaving only the contribution from our perpendicular component.

This is why both of these operations produce exactly the same vector:

$$
    \vec{n}\times\vec{v}_{\perp}
    =
    \vec{n}\times\vec{v}
$$

Great, we can now simplify the cross product part of our rotation formula.

#### 5.2.4.3. Simplifying the Rotation Formula

Let's take our rotation formula again:

$$
    \vec{v}'
    =
    \vec{n}(\vec{n}\cdot\vec{v})
    +
    \left(
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \right)\cos\theta
    +
    \left(
        \vec{n}\times
        \left(
            \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
        \right)
    \right)\sin\theta
$$

Since we just simplified our cross product, we can substitute our result into the rotation formula:

$$
    \vec{v}'
    =
    \vec{n}(\vec{n}\cdot\vec{v})
    +
    \left(
        \vec{v}-\vec{n}(\vec{n}\cdot\vec{v})
    \right)\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
$$

Now let's multiply both terms inside our parentheses by $\cos\theta$:

$$
    \vec{v}'
    =
    \vec{n}(\vec{n}\cdot\vec{v})
    +
    \vec{v}\cos\theta
    -
    \vec{n}(\vec{n}\cdot\vec{v})\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
$$

Notice that we now have 2 terms that contain the exact same vector projection:

$$
    \vec{n}(\vec{n}\cdot\vec{v})
$$

Let's rearrange our terms so that these 2 terms would be next to each other:

$$
    \vec{v}'
    =
    \vec{v}\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
    +
    \vec{n}(\vec{n}\cdot\vec{v})
    -
    \vec{n}(\vec{n}\cdot\vec{v})\cos\theta
$$

Let's focus on the last 2 terms:

$$
    \vec{n}(\vec{n}\cdot\vec{v})
    -
    \vec{n}(\vec{n}\cdot\vec{v})\cos\theta
$$

Since both terms contain the same vector expression, we can factor it out using the distributive property of scalar multiplication.

Remember that:

$$
    \vec{a}-\vec{a}s
    =
    \vec{a}(1-s)
$$

Applying the exact same principle to our expression:

$$
    \vec{n}(\vec{n}\cdot\vec{v})
    -
    \vec{n}(\vec{n}\cdot\vec{v})\cos\theta
    =
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Substituting this simplified expression back into our rotation formula, we finally get:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}\cos\theta
        +
        (\vec{n}\times\vec{v})\sin\theta
        +
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    }
$$

And there we have it!

This is the famous **Rodrigues' rotation formula**.

Given any arbitrary 3D vector $\vec{v}$, any normalized rotation axis $\vec{n}$ and any rotation angle $\theta$, we can now calculate our rotated vector without explicitly decomposing our original vector into its parallel and perpendicular components.

#### 5.2.4.4. Understanding Rodrigues' Rotation Formula

Now that we have derived Rodrigues' rotation formula, I want to spend a little bit of time understanding what each of its 3 terms is actually responsible for.

Remember that our original vector consists of both a parallel and a perpendicular component:

$$
    \vec{v}
    =
    \vec{v}_{\parallel}
    +
    \vec{v}_{\perp}
$$

Let's analyze each of the 3 terms of Rodrigues' rotation formula separately.

**First term:**

$$
    \vec{v}\cos\theta
$$

This term scales our entire original vector by $\cos\theta$.

Since our original vector contains both its parallel and perpendicular components, we can also express this term as:

$$
    \vec{v}\cos\theta
    =
    (\vec{v}_{\parallel}+\vec{v}_{\perp})\cos\theta
$$

Distributing $\cos\theta$:

$$
    \vec{v}_{\parallel}\cos\theta
    +
    \vec{v}_{\perp}\cos\theta
$$

The perpendicular part of this expression is exactly what we need for our rotation within the perpendicular plane.

But there is a small problem.

We have also scaled our parallel component by $\cos\theta$, even though we know that our parallel component should remain unchanged.

Keep this in mind, because we will solve this problem with our third term.

**Second term:**

$$
    (\vec{n}\times\vec{v})\sin\theta
$$

Remember that we previously established that:

$$
    \vec{n}\times\vec{v}
    =
    \vec{n}\times\vec{v}_{\perp}
$$

Therefore, our second term can also be expressed as:

$$
    (\vec{n}\times\vec{v}_{\perp})\sin\theta
$$

This is nothing other than our second perpendicular direction scaled by $\sin\theta$.

Combining the perpendicular contributions of our first and second terms gives us:

$$
    \vec{v}_{\perp}\cos\theta
    +
    (\vec{n}\times\vec{v}_{\perp})\sin\theta
$$

Which is exactly the formula that we derived in Section 5.2.2 for rotating our perpendicular component.

**Third term:**

$$
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Remember the mathematical expression for our parallel component:

$$
    \vec{v}_{\parallel}
    =
    \vec{n}(\vec{n}\cdot\vec{v})
$$

Therefore, we can rewrite our third term as:

$$
    \vec{v}_{\parallel}(1-\cos\theta)
$$

But why do we need to multiply our parallel component by $(1-\cos\theta)$?

Remember that in our first term we accidentally scaled our parallel component by $\cos\theta$.

Because of that, instead of having our original parallel component:

$$
    \vec{v}_{\parallel}
$$

We currently have:

$$
    \vec{v}_{\parallel}\cos\theta
$$

In order to restore our original parallel component, we need to add the difference between our original and scaled parallel components:

$$
    \vec{v}_{\parallel}
    -
    \vec{v}_{\parallel}\cos\theta
$$

Factoring out our parallel component:

$$
    \vec{v}_{\parallel}(1-\cos\theta)
$$

Which is exactly our third term!

Let's see what happens when we add this correction to the parallel contribution of our first term:

$$
    \vec{v}_{\parallel}\cos\theta
    +
    \vec{v}_{\parallel}(1-\cos\theta)
$$

Factoring out our parallel component:

$$
    \vec{v}_{\parallel}
    \left(
        \cos\theta+1-\cos\theta
    \right)
$$

Since the 2 cosine terms cancel each other out:

$$
    \vec{v}_{\parallel}(1)
    =
    \vec{v}_{\parallel}
$$

And just like that, our parallel component has been restored to its original value.

Do you see the full picture now?

Even though Rodrigues' rotation formula does not explicitly separate our original vector into its parallel and perpendicular components, it performs the exact same mathematical operations that we derived throughout this entire section.

To summarize:

- The first term provides contributions from both the parallel and perpendicular components scaled by $\cos\theta$.
- The second term provides the contribution along our second perpendicular direction, scaled by $\sin\theta$.
- The third term corrects the parallel component so that it remains unchanged.

All 3 terms combined produce our complete rotated vector:

$$
    \boxed{
        \vec{v}'
        =
        \underbrace{
            \vec{v}\cos\theta
        }_{\text{Scaled original vector}}
        +
        \underbrace{
            (\vec{n}\times\vec{v})\sin\theta
        }_{\text{Second perpendicular contribution}}
        +
        \underbrace{
            \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
        }_{\text{Parallel component correction}}
    }
$$

I also want you to notice that in order to derive this formula, we did not need to introduce any new mathematical operations.

All we used was:

- Basic trigonometry.
- Vector scalar multiplication.
- Vector addition and subtraction.
- Dot product.
- Cross product.

By combining these relatively simple mathematical operations, we managed to construct a formula capable of performing rotations around any arbitrary axis in 3D space.

Understanding this formula will also be really important when we start deriving quaternion rotations, because later on we will mathematically prove that rotating a vector using a quaternion produces exactly the same result as Rodrigues' rotation formula.

But before moving on to quaternion rotations, let's first go through a numerical example to see Rodrigues' rotation formula in action.


### 5.2.5. Numerical Example

Now that we have derived Rodrigues' rotation formula and understood what each of its 3 terms is responsible for, let's put our newly acquired knowledge into practice.

Remember that in order to perform a rotation using Rodrigues' rotation formula, we need 3 pieces of information:

- Our original vector $\vec{v}$.
- Our normalized rotation axis $\vec{n}$.
- Our rotation angle $\theta$.

Let's say that we want to rotate the following vector:

$$
    \vec{v}=(1,0,0)
$$

Around the following rotation axis:

$$
    \vec{a}=(1,1,1)
$$

By an angle of:

$$
    \theta=120^\circ
$$

I intentionally chose a rotation axis that does not align with any of our standard X, Y or Z axes. After all, one of the greatest advantages of Rodrigues' rotation formula is that it allows us to rotate a vector around any arbitrary axis in 3D space.

#### 5.2.5.1. Normalizing the Rotation Axis

Before applying Rodrigues' rotation formula, remember that our rotation axis must be normalized.

Let's first calculate the magnitude of our rotation axis:

$$
    |\vec{a}|
    =
    \sqrt{1^2+1^2+1^2}
$$

Which simplifies to:

$$
    |\vec{a}|=\sqrt{3}
$$

Now we can normalize our rotation axis by dividing each of its components by its magnitude:

$$
    \vec{n}
    =
    \frac{\vec{a}}{|\vec{a}|}
$$

Substituting our values:

$$
    \vec{n}
    =
    \frac{(1,1,1)}{\sqrt{3}}
$$

Therefore, our normalized rotation axis is:

$$
    \boxed{
        \vec{n}
        =
        \left(
            \frac{1}{\sqrt{3}},
            \frac{1}{\sqrt{3}},
            \frac{1}{\sqrt{3}}
        \right)
    }
$$

#### 5.2.5.2. Calculating the Trigonometric Values

Since our rotation angle is:

$$
    \theta=120^\circ
$$

We know that:

$$
    \cos120^\circ=-\frac{1}{2}
$$

And:

$$
    \sin120^\circ=\frac{\sqrt{3}}{2}
$$

Our third term of Rodrigues' rotation formula also contains the following expression:

$$
    1-\cos\theta
$$

Substituting our cosine value:

$$
    1-\left(-\frac{1}{2}\right)
    =
    1+\frac{1}{2}
    =
    \frac{3}{2}
$$

To summarize, we now have:

$$
    \boxed{
        \begin{aligned}
            \cos\theta
            &=
            -\frac{1}{2}
            \\[8pt]
            \sin\theta
            &=
            \frac{\sqrt{3}}{2}
            \\[8pt]
            1-\cos\theta
            &=
            \frac{3}{2}
        \end{aligned}
    }
$$

Great, we now have all of the information needed to calculate each of the 3 terms of Rodrigues' rotation formula.

Remember our formula:

$$
    \vec{v}'
    =
    \vec{v}\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
    +
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Instead of substituting all of our values into this formula at once, let's calculate each of its 3 terms separately.

#### 5.2.5.3. Calculating the First Term

Our first term is:

$$
    \vec{v}\cos\theta
$$

We already know that:

$$
    \vec{v}=(1,0,0)
$$

And:

$$
    \cos\theta=-\frac{1}{2}
$$

Substituting both values into our first term:

$$
    (1,0,0)\left(-\frac{1}{2}\right)
$$

Since scalar multiplication is performed component by component:

$$
    \left(
        1\cdot\left(-\frac{1}{2}\right),
        0\cdot\left(-\frac{1}{2}\right),
        0\cdot\left(-\frac{1}{2}\right)
    \right)
$$

Which simplifies to:

$$
    \boxed{
        \vec{v}\cos\theta
        =
        \left(-\frac{1}{2},0,0\right)
    }
$$

Great, we have successfully calculated our first term.

#### 5.2.5.4. Calculating the Second Term

Our second term is:

$$
    (\vec{n}\times\vec{v})\sin\theta
$$

Before multiplying anything by $\sin\theta$, we first need to calculate the cross product between our normalized rotation axis and our original vector.

Remember the mathematical definition of a cross product between 2 arbitrary 3D vectors:

$$
    \vec{a}\times\vec{b}
    =
    \begin{pmatrix}
        a_yb_z-a_zb_y \\
        a_zb_x-a_xb_z \\
        a_xb_y-a_yb_x
    \end{pmatrix}
$$

In our case, we have:

$$
    \vec{n}
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
$$

And:

$$
    \vec{v}=(1,0,0)
$$

Substituting our vector components into the cross product formula:

$$
    \vec{n}\times\vec{v}
    =
    \begin{pmatrix}
        \frac{1}{\sqrt{3}}\cdot0
        -
        \frac{1}{\sqrt{3}}\cdot0
        \\[8pt]
        \frac{1}{\sqrt{3}}\cdot1
        -
        \frac{1}{\sqrt{3}}\cdot0
        \\[8pt]
        \frac{1}{\sqrt{3}}\cdot0
        -
        \frac{1}{\sqrt{3}}\cdot1
    \end{pmatrix}
$$

Which simplifies to:

$$
    \vec{n}\times\vec{v}
    =
    \left(
        0,
        \frac{1}{\sqrt{3}},
        -\frac{1}{\sqrt{3}}
    \right)
$$

But keep in mind that we have only calculated the cross product part of our second term. We still need to multiply our resulting vector by $\sin\theta$.

Since:

$$
    \sin\theta=\frac{\sqrt{3}}{2}
$$

We get:

$$
    (\vec{n}\times\vec{v})\sin\theta
    =
    \left(
        0,
        \frac{1}{\sqrt{3}},
        -\frac{1}{\sqrt{3}}
    \right)
    \frac{\sqrt{3}}{2}
$$

Performing scalar multiplication:

$$
    \left(
        0\cdot\frac{\sqrt{3}}{2},
        \frac{1}{\sqrt{3}}\cdot\frac{\sqrt{3}}{2},
        -\frac{1}{\sqrt{3}}\cdot\frac{\sqrt{3}}{2}
    \right)
$$

Which simplifies to:

$$
    \boxed{
        (\vec{n}\times\vec{v})\sin\theta
        =
        \left(
            0,
            \frac{1}{2},
            -\frac{1}{2}
        \right)
    }
$$

Great, 2 terms calculated, only 1 left.

#### 5.2.5.5. Calculating the Third Term

Our third term is:

$$
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Let's first calculate the dot product between our normalized rotation axis and our original vector.

Remember the mathematical definition of a dot product:

$$
    \vec{a}\cdot\vec{b}
    =
    a_xb_x+a_yb_y+a_zb_z
$$

Applying this formula to our vectors:

$$
    \vec{n}\cdot\vec{v}
    =
    \frac{1}{\sqrt{3}}\cdot1
    +
    \frac{1}{\sqrt{3}}\cdot0
    +
    \frac{1}{\sqrt{3}}\cdot0
$$

Which simplifies to:

$$
    \vec{n}\cdot\vec{v}
    =
    \frac{1}{\sqrt{3}}
$$

Now that we have calculated our dot product, we can substitute it into our third term.

We also previously calculated that:

$$
    1-\cos\theta=\frac{3}{2}
$$

Therefore:

$$
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
    \frac{1}{\sqrt{3}}
    \frac{3}{2}
$$

Let's first multiply our normalized rotation axis by the result of our dot product:

$$
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
    \frac{1}{\sqrt{3}}
$$

Which gives us:

$$
    \left(
        \frac{1}{3},
        \frac{1}{3},
        \frac{1}{3}
    \right)
$$

By the way, notice that what we have just calculated is nothing other than the parallel component of our original vector that we discussed in Section 5.2.1.

Now let's multiply this vector by our remaining scalar value:

$$
    \left(
        \frac{1}{3},
        \frac{1}{3},
        \frac{1}{3}
    \right)
    \frac{3}{2}
$$

Performing scalar multiplication:

$$
    \left(
        \frac{1}{3}\cdot\frac{3}{2},
        \frac{1}{3}\cdot\frac{3}{2},
        \frac{1}{3}\cdot\frac{3}{2}
    \right)
$$

Which simplifies to:

$$
    \boxed{
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
        =
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$

Great! We have successfully calculated all 3 terms of Rodrigues' rotation formula.

#### 5.2.5.6. Calculating the Rotated Vector

Let's summarize the results of our calculations:

$$
    \begin{aligned}
        \vec{v}\cos\theta
        &=
        \left(
            -\frac{1}{2},0,0
        \right)
        \\[8pt]
        (\vec{n}\times\vec{v})\sin\theta
        &=
        \left(
            0,\frac{1}{2},-\frac{1}{2}
        \right)
        \\[8pt]
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
        &=
        \left(
            \frac{1}{2},\frac{1}{2},\frac{1}{2}
        \right)
    \end{aligned}
$$

Remember that Rodrigues' rotation formula tells us to simply add all 3 of these terms together:

$$
    \vec{v}'
    =
    \vec{v}\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
    +
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Substituting our calculated vectors:

$$
    \vec{v}'
    =
    \left(
        -\frac{1}{2},0,0
    \right)
    +
    \left(
        0,\frac{1}{2},-\frac{1}{2}
    \right)
    +
    \left(
        \frac{1}{2},\frac{1}{2},\frac{1}{2}
    \right)
$$

Since vector addition is performed component by component:

$$
    \vec{v}'
    =
    \left(
        -\frac{1}{2}+0+\frac{1}{2},
        0+\frac{1}{2}+\frac{1}{2},
        0-\frac{1}{2}+\frac{1}{2}
    \right)
$$

Which simplifies to:

$$
    \boxed{
        \vec{v}'=(0,1,0)
    }
$$

And there we have it!

We have successfully rotated our original vector:

$$
    \vec{v}=(1,0,0)
$$

Around the normalized rotation axis:

$$
    \vec{n}
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
$$

By an angle of $120^\circ$, producing the following rotated vector:

$$
    \vec{v}'=(0,1,0)
$$

What is interesting about this particular example is that we started with a vector pointing along our positive X axis and ended up with a vector pointing along our positive Y axis, even though we did not perform a rotation around our Z axis.

This demonstrates that there can be different rotation axes and rotation angles that transform a given vector into the exact same resulting vector.

Just keep in mind that producing the same resulting vector does not necessarily mean that those rotations themselves are equivalent. If we applied those rotations to another vector, we could get completely different results.

#### 5.2.5.7. Verifying Our Result

Before moving forward, let's verify a couple of geometrical properties of our rotated vector.

Remember that when performing a rotation around an axis:

- The magnitude of our original vector must remain unchanged.
- The parallel component of our original vector must remain unchanged.

Let's check both of these properties.

**1. Preservation of vector magnitude**

Our original vector was:

$$
    \vec{v}=(1,0,0)
$$

Calculating its magnitude:

$$
    |\vec{v}|
    =
    \sqrt{1^2+0^2+0^2}
    =
    1
$$

Our rotated vector is:

$$
    \vec{v}'=(0,1,0)
$$

Calculating its magnitude:

$$
    |\vec{v}'|
    =
    \sqrt{0^2+1^2+0^2}
    =
    1
$$

Therefore:

$$
    \boxed{
        |\vec{v}'|=|\vec{v}|
    }
$$

Great, the magnitude of our original vector has been preserved.

**2. Preservation of the Parallel Component**

Remember that we can calculate the parallel component of any vector using the following formula:

$$
    \vec{v}_{\parallel}
    =
    \vec{n}(\vec{n}\cdot\vec{v})
$$

Let's first calculate the scalar projection of our original vector onto our normalized rotation axis:

$$
    \vec{n}\cdot\vec{v}
    =
    \frac{1}{\sqrt{3}}\cdot1
    +
    \frac{1}{\sqrt{3}}\cdot0
    +
    \frac{1}{\sqrt{3}}\cdot0
$$

Which gives us:

$$
    \vec{n}\cdot\vec{v}
    =
    \frac{1}{\sqrt{3}}
$$

Now let's calculate the scalar projection of our rotated vector onto the exact same normalized rotation axis:

$$
    \vec{n}\cdot\vec{v}'
    =
    \frac{1}{\sqrt{3}}\cdot0
    +
    \frac{1}{\sqrt{3}}\cdot1
    +
    \frac{1}{\sqrt{3}}\cdot0
$$

Which also gives us:

$$
    \vec{n}\cdot\vec{v}'
    =
    \frac{1}{\sqrt{3}}
$$

Notice that both scalar projections are identical:

$$
    \vec{n}\cdot\vec{v}
    =
    \vec{n}\cdot\vec{v}'
$$

Since both parallel components are constructed by multiplying the exact same normalized rotation axis by their respective scalar projections, we can conclude that:

$$
    \vec{v}_{\parallel}
    =
    \vec{n}(\vec{n}\cdot\vec{v})
    =
    \left(
        \frac{1}{3},
        \frac{1}{3},
        \frac{1}{3}
    \right)
$$

And:

$$
    \vec{v}_{\parallel}'
    =
    \vec{n}(\vec{n}\cdot\vec{v}')
    =
    \left(
        \frac{1}{3},
        \frac{1}{3},
        \frac{1}{3}
    \right)
$$

Therefore:

$$
    \boxed{
        \vec{v}_{\parallel}'
        =
        \vec{v}_{\parallel}
    }
$$

Great, we have confirmed that both the magnitude and the parallel component of our original vector remained unchanged, just as we would expect when performing a rotation around an axis.

Keep in mind that these 2 properties alone do not prove that we rotated our vector by the correct angle or in the correct direction. They are simply useful geometrical properties that our resulting vector must satisfy.

#### 5.2.5.8. Summary

Throughout this entire section, we learned how to:

- Decompose a 3D vector into its parallel and perpendicular components relative to an arbitrary rotation axis.
- Reduce a 3D rotation problem to a 2D rotation problem.
- Construct a second perpendicular direction using the cross product.
- Rotate the perpendicular component of a vector.
- Reconstruct the complete rotated vector.
- Derive Rodrigues' rotation formula.
- Apply Rodrigues' rotation formula to an actual numerical example.

And all of this gave us the following mathematical tool:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}\cos\theta
        +
        (\vec{n}\times\vec{v})\sin\theta
        +
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    }
$$

But you might be asking yourself a question at this point.

If we already have a mathematical formula that allows us to rotate any arbitrary 3D vector around any arbitrary normalized rotation axis, why do we even need quaternions?

The thing is that Rodrigues' rotation formula gives us a way to rotate a vector around an axis by a given angle. But in our interactive camera, we will also need a convenient way to represent, store and continuously combine rotations as the user moves their mouse.

Unit quaternions provide us with exactly that.

What is even more interesting is that quaternion rotations are not based on some completely unrelated geometrical principle.

As we will see in the upcoming sections, rotating a vector using a unit quaternion is mathematically equivalent to rotating it using Rodrigues' rotation formula.

And this is the main reason why we spent so much time deriving and understanding Rodrigues' rotation formula before introducing quaternion rotations.

But before we can rotate a 3D vector using quaternions, we first need to understand how a regular 3D vector can be represented as a quaternion.


## 5.3. Representing a 3D Vector as a Quaternion

In the previous section, we learned how to rotate an arbitrary 3D vector around an arbitrary normalized rotation axis using Rodrigues' rotation formula. But since our goal is to perform rotations using quaternions, we first have to solve a small problem.

Remember that an ordinary 3D vector contains 3 numerical components, while a quaternion contains 4 numerical components. So how can we represent a 3D vector using a quaternion?

Remember from [Section 4.3.](#43-introducing-quaternions) that a quaternion can be represented as:

$$
    q=w+xi+yj+zk
$$

Or, using our scalar-vector notation:

$$
    q=(w,\vec{v})
$$

Where:

$$
    \vec{v}=(x,y,z)
$$

Notice something interesting about this representation.

A quaternion already contains all 3 numerical components that are needed to represent an ordinary 3D vector. The only additional component that a quaternion has is its scalar component $w$.

Let's say that we have an arbitrary 3D vector:

$$
    \vec{v}=(v_x,v_y,v_z)
$$

We can place each of its components into the corresponding imaginary component of a quaternion:

$$
    p=w+v_xi+v_yj+v_zk
$$

But what value should we assign to our scalar component $w$?

Since our original 3D vector does not contain a scalar component, we simply set it to zero:

$$
    w=0
$$

Therefore, our quaternion becomes:

$$
    \boxed{
        p=0+v_xi+v_yj+v_zk
    }
$$

Or, using our scalar-vector notation:

$$
    \boxed{
        p=(0,\vec{v})
    }
$$

If we write out all 4 of its numerical components, we get:

$$
    \boxed{
        p=(0,v_x,v_y,v_z)
    }
$$

A quaternion whose scalar component is equal to zero is called a **pure quaternion** (or a purely imaginary quaternion).

And this is how we are going to represent ordinary 3D vectors when performing quaternion rotations.


### 5.3.1. Numerical Example

Let's say that we have the following arbitrary 3D vector:

$$
    \vec{v}=(2,3,4)
$$

In order to represent this vector as a quaternion, we simply assign each of its 3 components to the corresponding imaginary component of our quaternion and set its scalar component to zero.

Therefore:

$$
    p=0+2i+3j+4k
$$

Which can also be written as:

$$
    \boxed{
        p=(0,2,3,4)
    }
$$

Simple enough, right?

Notice that we have not performed any mathematical transformation on the original vector's components. We have simply changed the way we represent our original vector.

Our conversion can be visualized like this:

        3D VECTOR                 PURE QUATERNION

                                   w   x   y   z
        (2, 3, 4)   ---------->   (0,  2,  3,  4)
                                   ^   ^   ^   ^
                                   |   |   |   |
                                   |   Original vector
                                   |
                                   Scalar component

Also, since we have not changed any of our original vector's components, we can easily perform the opposite conversion.

Given our pure quaternion:

$$
    p=(0,2,3,4)
$$

We simply extract its 3 imaginary components:

$$
    \boxed{
        \vec{v}=(2,3,4)
    }
$$

So converting between a regular 3D vector and its pure quaternion representation does not cause us to lose any information about our original vector.


### 5.3.2. Magnitude of a Pure Quaternion

Before moving forward, let's verify an important property of this representation.

Does representing a 3D vector as a pure quaternion change its magnitude?

Remember that we can calculate the magnitude of an arbitrary 3D vector using the following formula:

$$
    |\vec{v}|
    =
    \sqrt{v_x^2+v_y^2+v_z^2}
$$

And from [Section 4.4.](#44-quaternion-magnitude), we know that we can calculate the magnitude of a quaternion using the following formula:

$$
    |p|
    =
    \sqrt{w^2+x^2+y^2+z^2}
$$

But since our pure quaternion is constructed using the components of our original 3D vector:

$$
    p=(0,v_x,v_y,v_z)
$$

We can substitute its components into our quaternion magnitude formula:

$$
    |p|
    =
    \sqrt{0^2+v_x^2+v_y^2+v_z^2}
$$

Since:

$$
    0^2=0
$$

Our formula simplifies to:

$$
    |p|
    =
    \sqrt{v_x^2+v_y^2+v_z^2}
$$

But notice that this is exactly the same formula that we use to calculate the magnitude of our original 3D vector.

Therefore:

$$
    \boxed{
        |p|=|\vec{v}|
    }
$$

Great! We have just mathematically proven that representing a 3D vector as a pure quaternion does not change its magnitude.

Let's verify this using our previous numerical example.

Our original vector was:

$$
    \vec{v}=(2,3,4)
$$

Calculating its magnitude:

$$
    |\vec{v}|
    =
    \sqrt{2^2+3^2+4^2}
    =
    \sqrt{29}
$$

Our pure quaternion was:

$$
    p=(0,2,3,4)
$$

Calculating its magnitude:

$$
    |p|
    =
    \sqrt{0^2+2^2+3^2+4^2}
    =
    \sqrt{29}
$$

Therefore:

$$
    \boxed{
        |p|=|\vec{v}|=\sqrt{29}
    }
$$


### 5.3.3. Do We Need to Normalize a Pure Quaternion?

Remember how earlier I mentioned that when working with quaternion rotations, we want to work with unit quaternions? Looking at our previous example, you might be asking yourself a question:

**Should we normalize our pure quaternion before performing a rotation?** The answer is no.

This is where we need to understand the difference between 2 quaternions that we will be working with:

- A pure quaternion $p$, which represents the 3D vector that we want to rotate.
- A rotation quaternion $q$, which represents the rotation that we want to perform.

Even though both of them are quaternions, they serve completely different purposes.

Our rotation quaternion must satisfy the following condition:

$$
    |q|=1
$$

But our pure quaternion must preserve the magnitude of our original vector:

$$
    |p|=|\vec{v}|
$$

If we normalized our pure quaternion, we would essentially be normalizing our original 3D vector.

For example, our previous pure quaternion was:

$$
    p=(0,2,3,4)
$$

If we normalized it, we would get:

$$
    \hat{p}
    =
    \left(
        0,
        \frac{2}{\sqrt{29}},
        \frac{3}{\sqrt{29}},
        \frac{4}{\sqrt{29}}
    \right)
$$

And if we converted this normalized pure quaternion back into a 3D vector, we would get:

$$
    \hat{\vec{v}}
    =
    \left(
        \frac{2}{\sqrt{29}},
        \frac{3}{\sqrt{29}},
        \frac{4}{\sqrt{29}}
    \right)
$$

Notice that our resulting vector would still point in the same direction as our original vector, but its magnitude would now be equal to 1 instead of $\sqrt{29}$.

We would have changed the length of our original vector without even performing a rotation!

Remember what we learned in the previous section: performing a rotation must preserve the magnitude of the original vector.

So unless we intentionally want to normalize our original vector, we should not normalize its pure quaternion representation.


### 5.3.4. Summary

Throughout this section, we learned that an arbitrary 3D vector:

$$
    \vec{v}=(v_x,v_y,v_z)
$$

Can be represented as a pure quaternion:

$$
    \boxed{
        p=(0,\vec{v})=(0,v_x,v_y,v_z)
    }
$$

We also learned that:

- A pure quaternion has a scalar component equal to zero.
- Its 3 imaginary components represent the components of our original 3D vector.
- Converting a 3D vector into a pure quaternion does not change its magnitude.
- A pure quaternion does not necessarily have to be a unit quaternion.
- A pure quaternion representing a vector and a unit quaternion representing a rotation serve different purposes.

So far, we have solved only one part of our problem.

We now know how to represent the vector that we want to rotate using a quaternion:

$$
    p=(0,\vec{v})
$$

But remember from Section 5.1. that in order to describe a 3D rotation, we need 2 pieces of information:

- A normalized rotation axis $\vec{n}$.
- A rotation angle $\theta$.

So naturally, our next question is:

**How can we represent both a rotation axis and a rotation angle using a single quaternion?**

And this is exactly what we are going to learn in the next section.


## 5.4. Constructing a Rotation Quaternion

In the previous section, we learned how to represent an arbitrary 3D vector as a pure quaternion:

$$
    p=(0,\vec{v})
$$

So we now know how to represent the vector that we want to rotate using a quaternion.

But we still do not know how to represent the rotation itself using a quaternion.

Remember from [Section 5.1.](#51-axis-angle-representation) that in order to describe an arbitrary 3D rotation, we need 2 pieces of information:

- A normalized rotation axis $\vec{n}$.
- A rotation angle $\theta$.

Our normalized rotation axis contains 3 numerical components:

$$
    \vec{n}=(n_x,n_y,n_z)
$$

And our rotation angle is represented using a single scalar value:

$$
    \theta
$$

So, in total, we have 4 numerical values that describe our rotation.

Now remember that a quaternion also contains 4 numerical components:

$$
    q=w+xi+yj+zk
$$

You might be thinking that we could simply assign our rotation angle to the scalar component of our quaternion and the components of our normalized rotation axis to its imaginary components:

$$
    q=\theta+n_xi+n_yj+n_zk
$$

Although this would allow us to store all of the information about our rotation, it would not give us a quaternion that can directly be used to perform that rotation using quaternion multiplication.

Remember from [Section 4.5.](#45-unit-quaternions) that when representing rotations using quaternions, we want to work with unit quaternions.

Meaning that our rotation quaternion must satisfy the following condition:

$$
    |q|=1
$$

Or, if we expand this condition:

$$
    w^2+x^2+y^2+z^2=1
$$

But if we were to calculate the magnitude of our previously constructed quaternion:

$$
    q=\theta+n_xi+n_yj+n_zk
$$

We would get:

$$
    |q|
    =
    \sqrt{\theta^2+n_x^2+n_y^2+n_z^2}
$$

Since our rotation axis is normalized:

$$
    n_x^2+n_y^2+n_z^2=1
$$

Our quaternion magnitude simplifies to:

$$
    |q|=\sqrt{\theta^2+1}
$$

Notice that our quaternion would only have a magnitude equal to 1 when our rotation angle is equal to zero.

So simply placing our rotation angle and rotation axis into the components of a quaternion is not enough.

Instead, a rotation quaternion is constructed using the following formula:

$$
    \boxed{
        q=
        \cos\frac{\theta}{2}
        +
        n_x\sin\frac{\theta}{2}i
        +
        n_y\sin\frac{\theta}{2}j
        +
        n_z\sin\frac{\theta}{2}k
    }
$$

Or, using our scalar-vector notation:

$$
    \boxed{
        q=
        \left(
            \cos\frac{\theta}{2},
            \vec{n}\sin\frac{\theta}{2}
        \right)
    }
$$

Where:

- $\theta$ is our desired rotation angle.
- $\vec{n}$ is our normalized rotation axis.
- $\cos\frac{\theta}{2}$ is the scalar component of our rotation quaternion.
- $\vec{n}\sin\frac{\theta}{2}$ is the vector component of our rotation quaternion.

If we write out all 4 numerical components of our rotation quaternion, we get:

$$
    \boxed{
        q=
        \left(
            \cos\frac{\theta}{2},
            n_x\sin\frac{\theta}{2},
            n_y\sin\frac{\theta}{2},
            n_z\sin\frac{\theta}{2}
        \right)
    }
$$

Now, there are probably 2 questions that come to your mind:

- Why are we using sine and cosine functions to construct our rotation quaternion?
- Why are we dividing our rotation angle by 2?

We will answer both of these questions throughout the upcoming sections.

But for now, let's first understand the geometrical meaning behind this mathematical representation.


### 5.4.1. Geometric Interpretation of a Rotation Quaternion

Before trying to understand all 4 components of a rotation quaternion at once, let's simplify our problem by going back to something that we are already familiar with: a unit circle.

Remember that a unit circle is a circle whose radius is equal to 1.

Any point on a unit circle can be represented using the following 2 numerical components:

$$
    x=\cos\alpha
$$

And:

$$
    y=\sin\alpha
$$

Where $\alpha$ represents the angle measured counterclockwise from the positive X axis.

Therefore, the position of any point on our unit circle can be represented as:

$$
    (\cos\alpha,\sin\alpha)
$$

If we were to calculate the distance between that point and the origin of our coordinate system, we would get:

$$
    \sqrt{\cos^2\alpha+\sin^2\alpha}
$$

Remember one of the fundamental trigonometric identities:

$$
    \boxed{
        \cos^2\alpha+\sin^2\alpha=1
    }
$$

Therefore:

$$
    \sqrt{\cos^2\alpha+\sin^2\alpha}
    =
    \sqrt{1}
    =
    1
$$

Notice that no matter what angle $\alpha$ we choose, the distance between our point and the origin will always be equal to 1.

This is exactly the mathematical property that we want our rotation quaternion to have.


#### 5.4.1.1. From a Unit Circle to a Quaternion

Remember that we can represent an arbitrary quaternion using a scalar component and a vector component:

$$
    q=(w,\vec{u})
$$

Let's use $\vec{u}$ to represent the vector component of our quaternion so that we do not confuse it with our original 3D vector $\vec{v}$ that we want to rotate.

Our quaternion magnitude can be written as:

$$
    |q|
    =
    \sqrt{w^2+|\vec{u}|^2}
$$

But since we want our rotation quaternion to be a unit quaternion:

$$
    |q|=1
$$

We need to satisfy the following condition:

$$
    w^2+|\vec{u}|^2=1
$$

Notice how similar this equation is to our trigonometric identity:

$$
    \cos^2\alpha+\sin^2\alpha=1
$$

So what if we assigned the scalar component of our quaternion to be:

$$
    w=\cos\alpha
$$

And constructed our vector component using:

$$
    \vec{u}=\vec{n}\sin\alpha
$$

Where $\vec{n}$ is our normalized rotation axis.

Since our rotation axis is a unit vector:

$$
    |\vec{n}|=1
$$

Multiplying it by $\sin\alpha$ produces a vector whose magnitude is:

$$
    |\vec{u}|=|\sin\alpha|
$$

This gives us the following quaternion:

$$
    q=(\cos\alpha,\vec{n}\sin\alpha)
$$

We can also represent this quaternion using its imaginary units:

$$
    q=
    \cos\alpha
    +
    (n_xi+n_yj+n_zk)\sin\alpha
$$

Notice what we have just done.

Instead of having 2 ordinary coordinate axes like we had in our unit circle, we now have:

- A real axis represented by the real component of a quaternion.
- An imaginary direction represented by our normalized rotation axis.

For a fixed rotation axis $\vec{n}$, our quaternion moves along a unit circle inside a 2D plane of the 4D quaternion space as we change $\alpha$.

This can be visualized like this:

          Imaginary direction (n)
                    ^
                    |
                    |        * q
                    |      / |
                    |    /   |
          sin(alpha)|  /     |
                    |/ alpha |
    ----------------+--------+----------> Real axis
                    0    cos(alpha)

Keep in mind that this is not a circle in our ordinary physical 3D space. It is a circle in quaternion space.

The real component tells us how much of our quaternion lies along the real axis, while the imaginary component tells us how much lies along our chosen imaginary direction.

Together, these 2 components construct a quaternion whose magnitude remains equal to 1.

At this point, keep in mind that our angle $\alpha$ represents an angle in quaternion space, not necessarily the actual rotation angle in our physical 3D space.

So far, we have only established that a quaternion constructed using:

$$
    q=(\cos\alpha,\vec{n}\sin\alpha)
$$

Has a magnitude equal to 1 for any angle $\alpha$.

However, we have not yet established the mathematical relationship between our quaternion angle $\alpha$ and our desired 3D rotation angle $\theta$.

As we will mathematically prove in Section 5.5, the quaternion rotation operation produces a physical rotation angle that is twice our quaternion angle:

$$
    \theta=2\alpha
$$

Which is why we use:

$$
    \alpha=\frac{\theta}{2}
$$

For now, just keep this relationship in mind. We will derive it mathematically once we learn how to actually rotate a vector using a quaternion.


#### 5.4.1.2. Proving That a Rotation Quaternion Is a Unit Quaternion

Let's now mathematically prove that the rotation quaternion formula that we introduced earlier always produces a unit quaternion, regardless of our chosen rotation angle, as long as our rotation axis is normalized.

Remember our rotation quaternion:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        n_x\sin\frac{\theta}{2},
        n_y\sin\frac{\theta}{2},
        n_z\sin\frac{\theta}{2}
    \right)
$$

Remember the mathematical definition of a quaternion magnitude:

$$
    |q|=\sqrt{w^2+x^2+y^2+z^2}
$$

Substituting all 4 components of our rotation quaternion into this formula:

$$
    |q|
    =
    \sqrt{
        \cos^2\frac{\theta}{2}
        +
        n_x^2\sin^2\frac{\theta}{2}
        +
        n_y^2\sin^2\frac{\theta}{2}
        +
        n_z^2\sin^2\frac{\theta}{2}
    }
$$

Notice that all 3 imaginary components contain the exact same trigonometric term:

$$
    \sin^2\frac{\theta}{2}
$$

Therefore, we can factor it out:

$$
    |q|
    =
    \sqrt{
        \cos^2\frac{\theta}{2}
        +
        \sin^2\frac{\theta}{2}
        (n_x^2+n_y^2+n_z^2)
    }
$$

Remember that our rotation axis is normalized:

$$
    |\vec{n}|=1
$$

Which means that:

$$
    \sqrt{n_x^2+n_y^2+n_z^2}=1
$$

Squaring both sides of our equation:

$$
    n_x^2+n_y^2+n_z^2=1
$$

Substituting this value into our quaternion magnitude formula:

$$
    |q|
    =
    \sqrt{
        \cos^2\frac{\theta}{2}
        +
        \sin^2\frac{\theta}{2}\cdot1
    }
$$

Which simplifies to:

$$
    |q|
    =
    \sqrt{
        \cos^2\frac{\theta}{2}
        +
        \sin^2\frac{\theta}{2}
    }
$$

And using our fundamental trigonometric identity:

$$
    \cos^2\frac{\theta}{2}
    +
    \sin^2\frac{\theta}{2}
    =
    1
$$

We get:

$$
    |q|=\sqrt{1}
$$

Therefore:

$$
    \boxed{
        |q|=1
    }
$$

Great! We have just mathematically proven that our rotation quaternion construction formula produces a unit quaternion.

Now you should also understand why it was so important to normalize our rotation axis before constructing our rotation quaternion.

If our rotation axis was not normalized, we could not guarantee that:

$$
    n_x^2+n_y^2+n_z^2=1
$$

And consequently, we could not guarantee that our resulting quaternion would have a magnitude equal to 1.


#### 5.4.1.3. Understanding the Scalar and Vector Components

Let's spend a little more time understanding what each part of our rotation quaternion actually represents.

Remember our rotation quaternion:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Notice that the information about our rotation angle is present in both the scalar and vector components of our quaternion.

However, the information about our rotation axis is present only in its vector component.

Let's analyze a couple of rotation angles to understand how changing the rotation angle affects these 2 components.

For all of the following examples, let's use the positive Z axis as our normalized rotation axis:

$$
    \vec{n}=(0,0,1)
$$

**1. Rotation by 0 degrees**

Our rotation angle is:

$$
    \theta=0^\circ
$$

Therefore, our half-angle is:

$$
    \frac{\theta}{2}=0^\circ
$$

We know that:

$$
    \cos 0^\circ=1
$$

And:

$$
    \sin 0^\circ=0
$$

Substituting these values into our rotation quaternion formula:

$$
    q=(1,\vec{n}\cdot0)
$$

Which gives us:

$$
    \boxed{
        q=(1,0,0,0)
    }
$$

Notice that our quaternion contains only a real component.

This quaternion represents no rotation and is called the **identity quaternion**.

You can think about an identity quaternion similarly to how we think about an identity matrix.

Just like multiplying a matrix by an identity matrix does not change it, multiplying a quaternion by the identity quaternion does not change it.

Also, notice that when our rotation angle is equal to zero, it does not matter which rotation axis we specify.

After all, rotating something by $0^\circ$ around any axis will produce the exact same result.


**2. Rotation by 90 degrees**

Our rotation angle is:

$$
    \theta=90^\circ
$$

Therefore:

$$
    \frac{\theta}{2}=45^\circ
$$

We know that:

$$
    \cos45^\circ=\frac{\sqrt{2}}{2}
$$

And:

$$
    \sin45^\circ=\frac{\sqrt{2}}{2}
$$

Substituting these values into our rotation quaternion formula:

$$
    q=
    \left(
        \frac{\sqrt{2}}{2},
        (0,0,1)\frac{\sqrt{2}}{2}
    \right)
$$

Performing scalar multiplication:

$$
    \boxed{
        q=
        \left(
            \frac{\sqrt{2}}{2},
            0,
            0,
            \frac{\sqrt{2}}{2}
        \right)
    }
$$

Notice that our rotation quaternion now contains both a non-zero real component and a non-zero imaginary component.

Also, its real component and the magnitude of its vector component are equal.


**3. Rotation by 180 degrees**

Our rotation angle is:

$$
    \theta=180^\circ
$$

Therefore:

$$
    \frac{\theta}{2}=90^\circ
$$

We know that:

$$
    \cos90^\circ=0
$$

And:

$$
    \sin90^\circ=1
$$

Substituting these values into our rotation quaternion formula:

$$
    q=(0,(0,0,1)\cdot1)
$$

Which gives us:

$$
    \boxed{
        q=(0,0,0,1)
    }
$$

Notice something interesting.

Our rotation quaternion now has a scalar component equal to zero, meaning that it is also a pure quaternion.

But remember that this does not mean that it represents the 3D vector that we want to rotate.

In this particular situation, our pure unit quaternion represents a $180^\circ$ rotation around our positive Z axis.

This is why we have to understand the purpose of each quaternion that we are working with, rather than trying to determine its purpose solely by looking at its numerical components.

Let's summarize all 3 of our examples:

| Rotation angle | Scalar component | Vector component |
|---|---|---|
| $0^\circ$ | $1$ | $(0,0,0)$ |
| $90^\circ$ | $\frac{\sqrt{2}}{2}$ | $(0,0,\frac{\sqrt{2}}{2})$ |
| $180^\circ$ | $0$ | $(0,0,1)$ |

Notice how, as our rotation angle increases from $0^\circ$ to $180^\circ$, the scalar component decreases while the magnitude of the vector component increases.

Yet throughout this entire process, the magnitude of our rotation quaternion remains equal to 1.


#### 5.4.1.4. Numerical Example

Now that we understand how a rotation quaternion is constructed, let's construct one using an arbitrary rotation axis.

Remember our numerical example from [Section 5.2.5.](#525-numerical-example), where we rotated the following vector:

$$
    \vec{v}=(1,0,0)
$$

Around the following rotation axis:

$$
    \vec{a}=(1,1,1)
$$

By an angle of:

$$
    \theta=120^\circ
$$

Let's construct a quaternion that represents this exact same rotation.

First of all, we need to normalize our rotation axis.

We have already performed this calculation in our previous numerical example, so we know that:

$$
    \vec{n}
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
$$

Next, we need to calculate half of our desired rotation angle:

$$
    \frac{\theta}{2}
    =
    \frac{120^\circ}{2}
    =
    60^\circ
$$

Now we need to calculate our sine and cosine values.

We know that:

$$
    \cos60^\circ=\frac{1}{2}
$$

And:

$$
    \sin60^\circ=\frac{\sqrt{3}}{2}
$$

Remember our rotation quaternion construction formula:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Substituting all of our calculated values:

$$
    q=
    \left(
        \frac{1}{2},
        \left(
            \frac{1}{\sqrt{3}},
            \frac{1}{\sqrt{3}},
            \frac{1}{\sqrt{3}}
        \right)
        \frac{\sqrt{3}}{2}
    \right)
$$

Performing scalar multiplication on our normalized rotation axis:

$$
    q=
    \left(
        \frac{1}{2},
        \frac{1}{\sqrt{3}}\cdot\frac{\sqrt{3}}{2},
        \frac{1}{\sqrt{3}}\cdot\frac{\sqrt{3}}{2},
        \frac{1}{\sqrt{3}}\cdot\frac{\sqrt{3}}{2}
    \right)
$$

Which simplifies to:

$$
    \boxed{
        q=
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$

Or, using our imaginary unit notation:

$$
    \boxed{
        q=
        \frac{1}{2}
        +
        \frac{1}{2}i
        +
        \frac{1}{2}j
        +
        \frac{1}{2}k
    }
$$

And there we have it!

We have successfully constructed a quaternion that represents a rotation of $120^\circ$ around our normalized rotation axis:

$$
    \vec{n}
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
$$

Before moving forward, let's verify that our resulting quaternion is indeed a unit quaternion.

Calculating its magnitude:

$$
    |q|
    =
    \sqrt{
        \left(\frac{1}{2}\right)^2
        +
        \left(\frac{1}{2}\right)^2
        +
        \left(\frac{1}{2}\right)^2
        +
        \left(\frac{1}{2}\right)^2
    }
$$

Which simplifies to:

$$
    |q|
    =
    \sqrt{
        \frac{1}{4}
        +
        \frac{1}{4}
        +
        \frac{1}{4}
        +
        \frac{1}{4}
    }
$$

Therefore:

$$
    |q|=\sqrt{1}
$$

$$
    \boxed{|q|=1}
$$

Great! Our rotation quaternion satisfies the unit quaternion condition.


#### 5.4.1.5. Summary

Throughout this section, we learned how to construct a unit quaternion that represents a 3D rotation using:

- A normalized rotation axis $\vec{n}$.
- A rotation angle $\theta$.

Which gave us the following mathematical formula:

$$
    \boxed{
        q=
        \left(
            \cos\frac{\theta}{2},
            \vec{n}\sin\frac{\theta}{2}
        \right)
    }
$$

We also learned that:

- The scalar component is constructed using the cosine of half of our rotation angle.
- The vector component is constructed by multiplying our normalized rotation axis by the sine of half of our rotation angle.
- The fundamental trigonometric identity ensures that the resulting quaternion is a unit quaternion when the rotation axis is normalized.
- The identity quaternion $(1,0,0,0)$ represents no rotation.

But keep in mind that so far, we have only constructed a mathematical representation of our desired rotation.

We have not actually rotated anything yet.

At this point, we have 2 quaternions.

The pure quaternion representing our original 3D vector:

$$
    p=(0,\vec{v})
$$

And the unit quaternion representing our desired rotation:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

So now comes probably the most important question of this entire chapter:

**How do we use our rotation quaternion $q$ to actually rotate our original vector represented by quaternion $p$?**

And why did we have to divide our rotation angle by 2 when constructing our rotation quaternion?

To answer these questions, we will need to combine our knowledge of quaternion multiplication, quaternion inverses, and Rodrigues' rotation formula.

And this is exactly what we are going to do in the next section.


## 5.5. Rotating a Vector Using a Quaternion

In the previous 2 sections, we learned how to represent an ordinary 3D vector as a pure quaternion and how to construct a unit quaternion that represents our desired 3D rotation.

At this point, we have 2 quaternions.

Our pure quaternion representing the original 3D vector that we want to rotate:

$$
    p=(0,\vec{v})
$$

And our unit quaternion representing the desired rotation:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Where:

- $\vec{v}$ is our original 3D vector.
- $\vec{n}$ is our normalized rotation axis.
- $\theta$ is our desired rotation angle.

So how do we actually perform the rotation?

You might think that since we already have 2 quaternions, we could simply multiply them together:

$$
    p'=qp
$$

However, quaternion multiplication alone does not generally produce another pure quaternion. In other words, the resulting quaternion might contain a non-zero scalar component.

Let's represent our rotation quaternion using scalar and vector components:

$$
    q=(w,\vec{u})
$$

Multiplying our rotation quaternion by our pure quaternion:

$$
    qp=(w,\vec{u})(0,\vec{v})
$$

Using our quaternion multiplication formula, we get:

$$
    qp=
    \left(
        -\vec{u}\cdot\vec{v},
        w\vec{v}+\vec{u}\times\vec{v}
    \right)
$$

Notice that our resulting quaternion contains the following scalar component:

$$
    -\vec{u}\cdot\vec{v}
$$

Which is not necessarily equal to zero.

Remember that in order to represent an ordinary 3D vector as a quaternion, its scalar component must be equal to zero.

Instead, we perform the following mathematical operation:

$$
    \boxed{
        p'=qpq^{-1}
    }
$$

This operation is sometimes referred to as a **quaternion sandwich product**, because our pure quaternion $p$ is placed between our rotation quaternion $q$ and its inverse $q^{-1}$.

Remember from [Section 4.8.4.](#484-inverse-of-a-unit-quaternion) that the inverse of a unit quaternion is equal to its conjugate:

$$
    q^{-1}=q^*
$$

Since our rotation quaternion is a unit quaternion, we can simplify our rotation formula to:

$$
    \boxed{
        p'=qpq^*
    }
$$

But why does multiplying our intermediate quaternion by the conjugate of our rotation quaternion produce a pure quaternion?

Let's calculate the conjugate of our resulting quaternion:

$$
    (p')^*=(qpq^*)^*
$$

Using the mathematical property that the conjugate of a quaternion product reverses the order of its operands:

$$
    (p')^*=(q^*)^*p^*q^*
$$

Remember that conjugating a quaternion twice returns the original quaternion:

$$
    (q^*)^*=q
$$

Therefore:

$$
    (p')^*=qp^*q^*
$$

Since our original quaternion $p$ is a pure quaternion, its conjugate is equal to its negation:

$$
    p^*=-p
$$

Substituting this relationship:

$$
    (p')^*=q(-p)q^*
$$

Moving our negative sign outside of our quaternion multiplication:

$$
    (p')^*=-qpq^*
$$

But remember that:

$$
    p'=qpq^*
$$

Therefore:

$$
    \boxed{
        (p')^*=-p'
    }
$$

The conjugate of a quaternion is equal to its negation only when its scalar component is equal to zero.

This means that we have mathematically proven that our resulting quaternion will once again be a pure quaternion.

The resulting quaternion will have the following form:

$$
    p'=(0,\vec{v}')
$$

Where $\vec{v}'$ is our rotated 3D vector.

But simply memorizing this formula is not enough. Let's mathematically derive it and understand why this particular operation produces a 3D rotation.


### 5.5.1. Deriving the Quaternion Rotation Formula

Before performing any mathematical calculations, let's simplify our notation a little bit.

Instead of writing:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Throughout our entire derivation, let's introduce 2 temporary variables:

$$
    s=\cos\frac{\theta}{2}
$$

And:

$$
    \vec{u}=\vec{n}\sin\frac{\theta}{2}
$$

This allows us to represent our rotation quaternion as:

$$
    q=(s,\vec{u})
$$

Our pure quaternion remains:

$$
    p=(0,\vec{v})
$$

And the conjugate of our rotation quaternion is:

$$
    q^*=(s,-\vec{u})
$$

Therefore, our quaternion rotation operation becomes:

$$
    p'=(s,\vec{u})(0,\vec{v})(s,-\vec{u})
$$


#### 5.5.1.1. Quaternion Multiplication Using Scalar and Vector Components

Remember that a quaternion can be separated into its scalar component and its vector component.

Let's take 2 arbitrary quaternions:

$$
    q_1=(a,\vec{b})
$$

And:

$$
    q_2=(c,\vec{d})
$$

Their multiplication can be expressed using the following mathematical formula:

$$
    \boxed{
        q_1q_2=
        \left(
            ac-\vec{b}\cdot\vec{d},
            a\vec{d}+c\vec{b}+\vec{b}\times\vec{d}
        \right)
    }
$$

Notice that this formula consists of 2 separate parts.

The scalar component:

$$
    ac-\vec{b}\cdot\vec{d}
$$

And the vector component:

$$
    a\vec{d}+c\vec{b}+\vec{b}\times\vec{d}
$$

Where:

- $\vec{b}\cdot\vec{d}$ is the dot product between our 2 vector components.
- $\vec{b}\times\vec{d}$ is the cross product between our 2 vector components.
- $a\vec{d}$ and $c\vec{b}$ are ordinary scalar multiplications of 3D vectors.

Where does this formula come from?

Remember from [Section 4.3.](#43-introducing-quaternions) that multiplying 2 pure imaginary quaternions gives us a scalar component constructed using the negative dot product and a vector component constructed using the cross product:

$$
    (0,\vec{b})(0,\vec{d})
    =
    (-\vec{b}\cdot\vec{d},\vec{b}\times\vec{d})
$$

We can separate each of our original quaternions into its real and imaginary parts:

$$
    q_1q_2
    =
    ((a,\vec{0})+(0,\vec{b}))
    ((c,\vec{0})+(0,\vec{d}))
$$

Expanding this expression:

$$
    q_1q_2
    =
    (a,\vec{0})(c,\vec{0})
    +
    (a,\vec{0})(0,\vec{d})
    +
    (0,\vec{b})(c,\vec{0})
    +
    (0,\vec{b})(0,\vec{d})
$$

Performing each quaternion multiplication:

$$
    q_1q_2
    =
    (ac,\vec{0})
    +
    (0,a\vec{d})
    +
    (0,c\vec{b})
    +
    (-\vec{b}\cdot\vec{d},\vec{b}\times\vec{d})
$$

Adding all of our scalar components together and all of our vector components together, we get:

$$
    \boxed{
        q_1q_2=
        \left(
            ac-\vec{b}\cdot\vec{d},
            a\vec{d}+c\vec{b}+\vec{b}\times\vec{d}
        \right)
    }
$$

Great! Now we have a relatively convenient way of multiplying quaternions without having to manually multiply every individual imaginary component using our imaginary units $i$, $j$ and $k$.


#### 5.5.1.2. Multiplying the Rotation Quaternion by the Pure Quaternion

Let's return to our quaternion rotation operation:

$$
    p'=qpq^*
$$

First of all, let's perform the multiplication between our rotation quaternion $q$ and our pure quaternion $p$:

$$
    qp=(s,\vec{u})(0,\vec{v})
$$

Using our quaternion multiplication formula:

$$
    qp=
    \left(
        s\cdot0-\vec{u}\cdot\vec{v},
        s\vec{v}+0\vec{u}+\vec{u}\times\vec{v}
    \right)
$$

Simplifying our equation:

$$
    \boxed{
        qp=
        \left(
            -\vec{u}\cdot\vec{v},
            s\vec{v}+\vec{u}\times\vec{v}
        \right)
    }
$$

Notice something interesting.

Our resulting quaternion contains the following scalar component:

$$
    -\vec{u}\cdot\vec{v}
$$

Do we have any guarantee that this scalar component will be equal to zero?

No.

Remember that the dot product between 2 vectors is equal to zero when they are perpendicular to each other (assuming both vectors are non-zero).

However, our original vector does not necessarily have to be perpendicular to our rotation axis.

Therefore, the resulting quaternion is not necessarily a pure quaternion.

This is one of the reasons why simply multiplying our original vector by our rotation quaternion is not enough.

We still need to multiply our result by the conjugate of our rotation quaternion.


#### 5.5.1.3. Multiplying the Result by the Conjugate

From our previous calculations, we know that:

$$
    qp=
    \left(
        -\vec{u}\cdot\vec{v},
        s\vec{v}+\vec{u}\times\vec{v}
    \right)
$$

And:

$$
    q^*=(s,-\vec{u})
$$

Therefore:

$$
    p'=
    \left(
        -\vec{u}\cdot\vec{v},
        s\vec{v}+\vec{u}\times\vec{v}
    \right)
    (s,-\vec{u})
$$

At this point, our mathematical expression is starting to become a little bit complicated.

To make it easier to understand, let's calculate the scalar and vector components of our resulting quaternion separately.


**1. Calculating the scalar component**

Using our quaternion multiplication formula, we get the following scalar component:

$$
    p'_s
    =
    (-\vec{u}\cdot\vec{v})s
    -
    (s\vec{v}+\vec{u}\times\vec{v})
    \cdot(-\vec{u})
$$

Simplifying our negative signs:

$$
    p'_s
    =
    -s(\vec{u}\cdot\vec{v})
    +
    (s\vec{v}+\vec{u}\times\vec{v})
    \cdot\vec{u}
$$

Expanding our dot product:

$$
    p'_s
    =
    -s(\vec{u}\cdot\vec{v})
    +
    s(\vec{v}\cdot\vec{u})
    +
    (\vec{u}\times\vec{v})\cdot\vec{u}
$$

Remember that the dot product is commutative:

$$
    \vec{u}\cdot\vec{v}
    =
    \vec{v}\cdot\vec{u}
$$

Which means that our first 2 terms cancel each other out:

$$
    -s(\vec{u}\cdot\vec{v})
    +
    s(\vec{v}\cdot\vec{u})
    =
    0
$$

Therefore:

$$
    p'_s
    =
    (\vec{u}\times\vec{v})\cdot\vec{u}
$$

Let's take a closer look at this expression.

Remember that the result of a cross product is perpendicular to both vectors used in the cross product operation.

Therefore:

$$
    (\vec{u}\times\vec{v})\perp\vec{u}
$$

And since the dot product between perpendicular vectors is equal to zero (as is the dot product involving a zero vector):

$$
    (\vec{u}\times\vec{v})\cdot\vec{u}=0
$$

Which gives us:

$$
    \boxed{
        p'_s=0
    }
$$

Great!

We have just mathematically proven that our resulting quaternion will have a scalar component equal to zero.

This means that the resulting quaternion is once again a pure quaternion and can therefore represent an ordinary 3D vector.


**2. Calculating the vector component**

Now let's calculate the vector component of our resulting quaternion.

Using our quaternion multiplication formula:

$$
    \vec{v}'
    =
    (-\vec{u}\cdot\vec{v})(-\vec{u})
    +
    s(s\vec{v}+\vec{u}\times\vec{v})
    +
    (s\vec{v}+\vec{u}\times\vec{v})
    \times(-\vec{u})
$$

Let's simplify each of these 3 terms separately.

Our first term:

$$
    (-\vec{u}\cdot\vec{v})(-\vec{u})
    =
    \vec{u}(\vec{u}\cdot\vec{v})
$$

Our second term:

$$
    s(s\vec{v}+\vec{u}\times\vec{v})
    =
    s^2\vec{v}
    +
    s(\vec{u}\times\vec{v})
$$

Our third term:

$$
    (s\vec{v}+\vec{u}\times\vec{v})
    \times(-\vec{u})
$$

Remember that the cross product is distributive over vector addition.

Therefore:

$$
    (s\vec{v}+\vec{u}\times\vec{v})
    \times(-\vec{u})
    =
    -s(\vec{v}\times\vec{u})
    -
    ((\vec{u}\times\vec{v})\times\vec{u})
$$

Remember that the cross product is anticommutative:

$$
    \vec{v}\times\vec{u}
    =
    -(\vec{u}\times\vec{v})
$$

Therefore:

$$
    -s(\vec{v}\times\vec{u})
    =
    s(\vec{u}\times\vec{v})
$$

Using this same property on our remaining cross product:

$$
    -((\vec{u}\times\vec{v})\times\vec{u})
    =
    \vec{u}\times(\vec{u}\times\vec{v})
$$

Putting all of our simplified terms together:

$$
    \vec{v}'
    =
    \vec{u}(\vec{u}\cdot\vec{v})
    +
    s^2\vec{v}
    +
    s(\vec{u}\times\vec{v})
    +
    s(\vec{u}\times\vec{v})
    +
    \vec{u}\times(\vec{u}\times\vec{v})
$$

Combining our identical terms:

$$
    \vec{v}'
    =
    s^2\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    \vec{u}(\vec{u}\cdot\vec{v})
    +
    \vec{u}\times(\vec{u}\times\vec{v})
$$

At this point, there is one more mathematical operation that we need to simplify:

$$
    \vec{u}\times(\vec{u}\times\vec{v})
$$


#### 5.5.1.4. Simplifying the Vector Triple Product

In 3D vector mathematics, there is a useful identity called the **vector triple product identity**:

$$
    \boxed{
        \vec{a}\times(\vec{b}\times\vec{c})
        =
        \vec{b}(\vec{a}\cdot\vec{c})
        -
        \vec{c}(\vec{a}\cdot\vec{b})
    }
$$

Notice that this identity allows us to express 2 nested cross product operations using dot products and scalar multiplications instead.

In our particular situation:

$$
    \vec{a}=\vec{u}
$$

$$
    \vec{b}=\vec{u}
$$

$$
    \vec{c}=\vec{v}
$$

Substituting these vectors into our vector triple product identity:

$$
    \vec{u}\times(\vec{u}\times\vec{v})
    =
    \vec{u}(\vec{u}\cdot\vec{v})
    -
    \vec{v}(\vec{u}\cdot\vec{u})
$$

Remember that the dot product of a vector with itself is equal to its squared magnitude:

$$
    \vec{u}\cdot\vec{u}=|\vec{u}|^2
$$

Therefore:

$$
    \boxed{
        \vec{u}\times(\vec{u}\times\vec{v})
        =
        \vec{u}(\vec{u}\cdot\vec{v})
        -
        |\vec{u}|^2\vec{v}
    }
$$

Now let's return to our vector component formula:

$$
    \vec{v}'
    =
    s^2\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    \vec{u}(\vec{u}\cdot\vec{v})
    +
    \vec{u}\times(\vec{u}\times\vec{v})
$$

Substituting our simplified vector triple product:

$$
    \vec{v}'
    =
    s^2\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    \vec{u}(\vec{u}\cdot\vec{v})
    +
    \vec{u}(\vec{u}\cdot\vec{v})
    -
    |\vec{u}|^2\vec{v}
$$

Combining our identical terms:

$$
    \vec{v}'
    =
    s^2\vec{v}
    -
    |\vec{u}|^2\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    2\vec{u}(\vec{u}\cdot\vec{v})
$$

Factoring out our original vector from the first 2 terms:

$$
    \boxed{
        \vec{v}'
        =
        (s^2-|\vec{u}|^2)\vec{v}
        +
        2s(\vec{u}\times\vec{v})
        +
        2\vec{u}(\vec{u}\cdot\vec{v})
    }
$$

And there we have it!

We have successfully calculated the scalar and vector components of our quaternion sandwich product:

$$
    \boxed{
        p'
        =
        \left(
            0,
            (s^2-|\vec{u}|^2)\vec{v}
            +
            2s(\vec{u}\times\vec{v})
            +
            2\vec{u}(\vec{u}\cdot\vec{v})
        \right)
    }
$$

But we still have not mathematically proven that our resulting vector represents a rotation by our desired rotation angle.

To prove this, let's return to Rodrigues' rotation formula.


### 5.5.2. Equivalence to Rodrigues' Rotation Formula

Remember from [Section 5.2.](#52-rodrigues-rotation-formula) that Rodrigues' rotation formula allows us to rotate an arbitrary 3D vector around a normalized rotation axis by an arbitrary rotation angle:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}\cos\theta
        +
        (\vec{n}\times\vec{v})\sin\theta
        +
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    }
$$

And in our previous section, using quaternion multiplication, we derived the following expression:

$$
    \vec{v}'
    =
    (s^2-|\vec{u}|^2)\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    2\vec{u}(\vec{u}\cdot\vec{v})
$$

At first glance, these 2 mathematical formulas might look quite different.

However, remember that we introduced our temporary variables:

$$
    s=\cos\frac{\theta}{2}
$$

And:

$$
    \vec{u}=\vec{n}\sin\frac{\theta}{2}
$$

Let's substitute these values into our quaternion-derived formula and see what happens.


#### 5.5.2.1. Simplifying the First Term

Our first term is:

$$
    (s^2-|\vec{u}|^2)\vec{v}
$$

Substituting our temporary variables:

$$
    \left(
        \cos^2\frac{\theta}{2}
        -
        \left|
            \vec{n}\sin\frac{\theta}{2}
        \right|^2
    \right)\vec{v}
$$

Remember that our rotation axis is normalized:

$$
    |\vec{n}|=1
$$

Therefore:

$$
    \left|
        \vec{n}\sin\frac{\theta}{2}
    \right|^2
    =
    |\vec{n}|^2\sin^2\frac{\theta}{2}
$$

Which simplifies to:

$$
    \left|
        \vec{n}\sin\frac{\theta}{2}
    \right|^2
    =
    \sin^2\frac{\theta}{2}
$$

Substituting this value into our first term:

$$
    \left(
        \cos^2\frac{\theta}{2}
        -
        \sin^2\frac{\theta}{2}
    \right)\vec{v}
$$

Now remember the following double-angle trigonometric identity:

$$
    \cos(2\alpha)
    =
    \cos^2\alpha-\sin^2\alpha
$$

In our particular situation:

$$
    \alpha=\frac{\theta}{2}
$$

Therefore:

$$
    \cos^2\frac{\theta}{2}
    -
    \sin^2\frac{\theta}{2}
    =
    \cos\theta
$$

Which gives us:

$$
    \boxed{
        (s^2-|\vec{u}|^2)\vec{v}
        =
        \vec{v}\cos\theta
    }
$$

Notice that this is exactly the first term of Rodrigues' rotation formula.


#### 5.5.2.2. Simplifying the Second Term

Our second term is:

$$
    2s(\vec{u}\times\vec{v})
$$

Substituting our temporary variables:

$$
    2\cos\frac{\theta}{2}
    \left(
        \left(
            \vec{n}\sin\frac{\theta}{2}
        \right)
        \times\vec{v}
    \right)
$$

Remember that scalar multiplication can be moved outside of a cross product operation.

Therefore:

$$
    2\cos\frac{\theta}{2}
    \sin\frac{\theta}{2}
    (\vec{n}\times\vec{v})
$$

Now remember another double-angle trigonometric identity:

$$
    \sin(2\alpha)
    =
    2\sin\alpha\cos\alpha
$$

Once again:

$$
    \alpha=\frac{\theta}{2}
$$

Therefore:

$$
    2\cos\frac{\theta}{2}
    \sin\frac{\theta}{2}
    =
    \sin\theta
$$

Which gives us:

$$
    \boxed{
        2s(\vec{u}\times\vec{v})
        =
        (\vec{n}\times\vec{v})\sin\theta
    }
$$

And this is exactly the second term of Rodrigues' rotation formula.


#### 5.5.2.3. Simplifying the Third Term

Our third term is:

$$
    2\vec{u}(\vec{u}\cdot\vec{v})
$$

Substituting our temporary variables:

$$
    2
    \left(
        \vec{n}\sin\frac{\theta}{2}
    \right)
    \left(
        \left(
            \vec{n}\sin\frac{\theta}{2}
        \right)
        \cdot\vec{v}
    \right)
$$

Remember that scalar multiplication can also be moved outside of a dot product operation.

Therefore:

$$
    2
    \left(
        \vec{n}\sin\frac{\theta}{2}
    \right)
    \left(
        \sin\frac{\theta}{2}
        (\vec{n}\cdot\vec{v})
    \right)
$$

Combining our trigonometric terms:

$$
    2\sin^2\frac{\theta}{2}
    \vec{n}(\vec{n}\cdot\vec{v})
$$

Now remember that the cosine double-angle identity can also be expressed as:

$$
    \cos(2\alpha)=1-2\sin^2\alpha
$$

Rearranging this equation:

$$
    2\sin^2\alpha=1-\cos(2\alpha)
$$

Substituting our half-angle:

$$
    2\sin^2\frac{\theta}{2}
    =
    1-\cos\theta
$$

Which gives us:

$$
    \boxed{
        2\vec{u}(\vec{u}\cdot\vec{v})
        =
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    }
$$

And this is exactly the third term of Rodrigues' rotation formula.


#### 5.5.2.4. Constructing the Final Rotation Formula

Let's summarize all 3 of our simplified terms.

| Quaternion-derived term | Simplified term |
|---|---|
| $(s^2-|\vec{u}|^2)\vec{v}$ | $\vec{v}\cos\theta$ |
| $2s(\vec{u}\times\vec{v})$ | $(\vec{n}\times\vec{v})\sin\theta$ |
| $2\vec{u}(\vec{u}\cdot\vec{v})$ | $\vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)$ |

Putting all 3 of these terms together:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}\cos\theta
        +
        (\vec{n}\times\vec{v})\sin\theta
        +
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
    }
$$

Do you recognize this mathematical formula?

It is exactly Rodrigues' rotation formula that we derived in [Section 5.2.4.](#524-deriving-rodrigues-rotation-formula)!

This means that we have mathematically proven that the quaternion operation:

$$
    p'=qpq^*
$$

Where:

$$
    p=(0,\vec{v})
$$

And:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Produces exactly the same rotated 3D vector as Rodrigues' rotation formula.

In other words, we have proven that:

$$
    \boxed{
        p'=qpq^*=(0,\vec{v}')
    }
$$

Represents a rotation of our original vector $\vec{v}$ around our normalized rotation axis $\vec{n}$ by our desired rotation angle $\theta$, following the right-hand rule.

Great! Now we also have a mathematical foundation for understanding why quaternions can be used to represent and perform 3D rotations.


### 5.5.3. Why Do We Use Half-Angles?

Throughout the previous sections, I kept mentioning that in order to construct a rotation quaternion, we need to use half of our desired rotation angle.

But why exactly?

Let's now construct a rotation quaternion using an arbitrary angle $\alpha$:

$$
    q=(\cos\alpha,\vec{n}\sin\alpha)
$$

Notice that at this point, we are not saying that $\alpha$ is equal to half of anything.

It is simply our chosen angle in quaternion space.

Using our previously derived quaternion rotation formula:

$$
    \vec{v}'
    =
    (s^2-|\vec{u}|^2)\vec{v}
    +
    2s(\vec{u}\times\vec{v})
    +
    2\vec{u}(\vec{u}\cdot\vec{v})
$$

Where:

$$
    s=\cos\alpha
$$

And:

$$
    \vec{u}=\vec{n}\sin\alpha
$$

Substituting these values, we get:

$$
    \vec{v}'
    =
    \vec{v}(\cos^2\alpha-\sin^2\alpha)
    +
    (\vec{n}\times\vec{v})(2\sin\alpha\cos\alpha)
    +
    \vec{n}(\vec{n}\cdot\vec{v})(2\sin^2\alpha)
$$

Using our previously introduced double-angle trigonometric identities:

$$
    \cos^2\alpha-\sin^2\alpha
    =
    \cos(2\alpha)
$$

$$
    2\sin\alpha\cos\alpha
    =
    \sin(2\alpha)
$$

$$
    2\sin^2\alpha
    =
    1-\cos(2\alpha)
$$

Our quaternion rotation formula becomes:

$$
    \boxed{
        \vec{v}'
        =
        \vec{v}\cos(2\alpha)
        +
        (\vec{n}\times\vec{v})\sin(2\alpha)
        +
        \vec{n}(\vec{n}\cdot\vec{v})(1-\cos(2\alpha))
    }
$$

Let's compare this formula to Rodrigues' rotation formula:

$$
    \vec{v}'
    =
    \vec{v}\cos\theta
    +
    (\vec{n}\times\vec{v})\sin\theta
    +
    \vec{n}(\vec{n}\cdot\vec{v})(1-\cos\theta)
$$

Notice that the only difference between these 2 formulas is the rotation angle used in our trigonometric functions.

In Rodrigues' rotation formula, we have:

$$
    \theta
$$

While in our quaternion-derived rotation formula, we have:

$$
    2\alpha
$$

Which means that our quaternion sandwich product produces a physical 3D rotation angle of:

$$
    \boxed{
        \theta=2\alpha
    }
$$

Rearranging this equation:

$$
    \boxed{
        \alpha=\frac{\theta}{2}
    }
$$

And this is exactly why we need to divide our desired rotation angle by 2 when constructing a rotation quaternion.

For example, if we want to rotate a vector by $90^\circ$ in our physical 3D space, the angle used to construct our rotation quaternion must be:

$$
    \alpha=\frac{90^\circ}{2}=45^\circ
$$

If we used $90^\circ$ instead, our quaternion sandwich product would produce a physical rotation of:

$$
    \theta=2\cdot90^\circ=180^\circ
$$

Let's summarize a couple of possible rotation angles:

| Desired 3D rotation angle $\theta$ | Quaternion angle $\alpha$ |
|---|---|
| $0^\circ$ | $0^\circ$ |
| $45^\circ$ | $22.5^\circ$ |
| $90^\circ$ | $45^\circ$ |
| $120^\circ$ | $60^\circ$ |
| $180^\circ$ | $90^\circ$ |
| $360^\circ$ | $180^\circ$ |
| $720^\circ$ | $360^\circ$ |

Keep in mind that we are not rotating our original vector by half of our desired rotation angle.

We are just using half of our desired rotation angle to construct the mathematical representation of our rotation.

The quaternion sandwich product itself will produce the full desired rotation angle.

Also, do not think about $qpq^*$ as performing 2 separate ordinary 3D rotations of $\frac{\theta}{2}$.

As we have mathematically proven earlier, the intermediate quaternion $qp$ is not necessarily even a pure quaternion, meaning that it does not necessarily represent an ordinary 3D vector.

It is the complete mathematical operation $qpq^*$ that produces our desired 3D rotation.


### 5.5.4. Numerical Example

Now that we have mathematically derived our quaternion rotation formula, let's perform an actual rotation using quaternions.

Remember our numerical example from [Section 5.2.5.](#525-numerical-example), where we rotated the following vector:

$$
    \vec{v}=(1,0,0)
$$

Around the following rotation axis:

$$
    \vec{a}=(1,1,1)
$$

By an angle of:

$$
    \theta=120^\circ
$$

Using Rodrigues' rotation formula, we calculated that our resulting vector was:

$$
    \vec{v}'=(0,1,0)
$$

Let's perform the exact same rotation using quaternions and see whether we get the same result.


#### 5.5.4.1. Constructing the Pure Quaternion

First of all, we need to represent our original 3D vector as a pure quaternion.

Remember our original vector:

$$
    \vec{v}=(1,0,0)
$$

Using our pure quaternion construction formula:

$$
    p=(0,\vec{v})
$$

We get:

$$
    \boxed{
        p=(0,1,0,0)
    }
$$

Or, using our imaginary unit notation:

$$
    \boxed{
        p=i
    }
$$


#### 5.5.4.2. Constructing the Rotation Quaternion

We have already constructed this exact rotation quaternion in [Section 5.4.1.4.](#5414-numerical-example).

Remember that we first normalized our rotation axis:

$$
    \vec{n}
    =
    \left(
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}},
        \frac{1}{\sqrt{3}}
    \right)
$$

And calculated our half-angle:

$$
    \frac{\theta}{2}=60^\circ
$$

Using our rotation quaternion construction formula:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

We calculated:

$$
    \boxed{
        q=
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$

Or, using our imaginary unit notation:

$$
    q=
    \frac{1}{2}
    +
    \frac{1}{2}i
    +
    \frac{1}{2}j
    +
    \frac{1}{2}k
$$


#### 5.5.4.3. Calculating the Conjugate of Our Rotation Quaternion

Since our rotation quaternion is a unit quaternion, we know that:

$$
    q^{-1}=q^*
$$

Remember that in order to calculate the conjugate of a quaternion, we simply need to reverse the signs of its imaginary components.

Therefore:

$$
    \boxed{
        q^*=
        \left(
            \frac{1}{2},
            -\frac{1}{2},
            -\frac{1}{2},
            -\frac{1}{2}
        \right)
    }
$$

Or:

$$
    q^*=
    \frac{1}{2}
    -
    \frac{1}{2}i
    -
    \frac{1}{2}j
    -
    \frac{1}{2}k
$$

At this point, we have all 3 of the quaternions needed to perform our rotation.


#### 5.5.4.4. Performing the First Quaternion Multiplication

Remember our quaternion rotation formula:

$$
    p'=qpq^*
$$

First, let's calculate:

$$
    qp
$$

Substituting our quaternions:

$$
    qp=
    \left(
        \frac{1}{2}
        +
        \frac{1}{2}i
        +
        \frac{1}{2}j
        +
        \frac{1}{2}k
    \right)i
$$

Expanding our multiplication:

$$
    qp=
    \frac{1}{2}i
    +
    \frac{1}{2}i^2
    +
    \frac{1}{2}ji
    +
    \frac{1}{2}ki
$$

Remember our quaternion imaginary unit multiplication rules:

$$
    i^2=-1
$$

$$
    ji=-k
$$

$$
    ki=j
$$

Substituting these values:

$$
    qp=
    \frac{1}{2}i
    -
    \frac{1}{2}
    -
    \frac{1}{2}k
    +
    \frac{1}{2}j
$$

Rearranging our components:

$$
    \boxed{
        qp=
        -\frac{1}{2}
        +
        \frac{1}{2}i
        +
        \frac{1}{2}j
        -
        \frac{1}{2}k
    }
$$

Or, using our scalar and vector component notation:

$$
    qp=
    \left(
        -\frac{1}{2},
        \left(
            \frac{1}{2},
            \frac{1}{2},
            -\frac{1}{2}
        \right)
    \right)
$$

Once again, notice that our resulting quaternion contains a non-zero scalar component:

$$
    -\frac{1}{2}
$$

Which means that we cannot interpret this intermediate result as our rotated 3D vector.


#### 5.5.4.5. Performing the Second Quaternion Multiplication

Now we need to multiply our intermediate quaternion by the conjugate of our rotation quaternion:

$$
    p'=(qp)q^*
$$

Substituting our calculated quaternions:

$$
    p'
    =
    \left(
        -\frac{1}{2},
        \left(
            \frac{1}{2},
            \frac{1}{2},
            -\frac{1}{2}
        \right)
    \right)
    \left(
        \frac{1}{2},
        \left(
            -\frac{1}{2},
            -\frac{1}{2},
            -\frac{1}{2}
        \right)
    \right)
$$

Let's use our scalar and vector quaternion multiplication formula:

$$
    (a,\vec{b})(c,\vec{d})
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        a\vec{d}+c\vec{b}+\vec{b}\times\vec{d}
    \right)
$$

Where:

$$
    a=-\frac{1}{2}
$$

$$
    \vec{b}
    =
    \left(
        \frac{1}{2},
        \frac{1}{2},
        -\frac{1}{2}
    \right)
$$

$$
    c=\frac{1}{2}
$$

$$
    \vec{d}
    =
    \left(
        -\frac{1}{2},
        -\frac{1}{2},
        -\frac{1}{2}
    \right)
$$

Just like in our mathematical derivation, let's calculate the scalar and vector components separately.


**1. Calculating the scalar component**

$$
    p'_s=ac-\vec{b}\cdot\vec{d}
$$

First, let's calculate the multiplication between our scalar components:

$$
    ac=
    -\frac{1}{2}\cdot\frac{1}{2}
    =
    -\frac{1}{4}
$$

Now let's calculate the dot product between our vector components:

$$
    \vec{b}\cdot\vec{d}
    =
    \frac{1}{2}\left(-\frac{1}{2}\right)
    +
    \frac{1}{2}\left(-\frac{1}{2}\right)
    +
    \left(-\frac{1}{2}\right)
    \left(-\frac{1}{2}\right)
$$

Which gives us:

$$
    \vec{b}\cdot\vec{d}
    =
    -\frac{1}{4}
    -
    \frac{1}{4}
    +
    \frac{1}{4}
$$

Therefore:

$$
    \vec{b}\cdot\vec{d}
    =
    -\frac{1}{4}
$$

Substituting our calculated values:

$$
    p'_s
    =
    -\frac{1}{4}
    -
    \left(-\frac{1}{4}\right)
$$

Which gives us:

$$
    \boxed{
        p'_s=0
    }
$$

Great! Just as we expected, the scalar component of our resulting quaternion is equal to zero.


**2. Calculating the vector component**

Remember our vector component formula:

$$
    \vec{v}'
    =
    a\vec{d}
    +
    c\vec{b}
    +
    \vec{b}\times\vec{d}
$$

Let's calculate each term separately.

Our first term:

$$
    a\vec{d}
    =
    -\frac{1}{2}
    \left(
        -\frac{1}{2},
        -\frac{1}{2},
        -\frac{1}{2}
    \right)
$$

Which gives us:

$$
    a\vec{d}
    =
    \left(
        \frac{1}{4},
        \frac{1}{4},
        \frac{1}{4}
    \right)
$$

Our second term:

$$
    c\vec{b}
    =
    \frac{1}{2}
    \left(
        \frac{1}{2},
        \frac{1}{2},
        -\frac{1}{2}
    \right)
$$

Which gives us:

$$
    c\vec{b}
    =
    \left(
        \frac{1}{4},
        \frac{1}{4},
        -\frac{1}{4}
    \right)
$$

Our third term:

$$
    \vec{b}\times\vec{d}
    =
    \left(
        \frac{1}{2},
        \frac{1}{2},
        -\frac{1}{2}
    \right)
    \times
    \left(
        -\frac{1}{2},
        -\frac{1}{2},
        -\frac{1}{2}
    \right)
$$

Remember our cross product formula:

$$
    \vec{b}\times\vec{d}
    =
    \begin{pmatrix}
        b_y d_z-b_z d_y\\
        b_z d_x-b_x d_z\\
        b_x d_y-b_y d_x
    \end{pmatrix}
$$

Substituting our vector components:

$$
    \vec{b}\times\vec{d}
    =
    \begin{pmatrix}
        -\frac{1}{4}-\frac{1}{4}\\
        \frac{1}{4}+\frac{1}{4}\\
        -\frac{1}{4}+\frac{1}{4}
    \end{pmatrix}
$$

Which gives us:

$$
    \vec{b}\times\vec{d}
    =
    \left(
        -\frac{1}{2},
        \frac{1}{2},
        0
    \right)
$$

Now that we have calculated all 3 of our terms, let's add them together:

$$
    \vec{v}'
    =
    \left(
        \frac{1}{4},
        \frac{1}{4},
        \frac{1}{4}
    \right)
    +
    \left(
        \frac{1}{4},
        \frac{1}{4},
        -\frac{1}{4}
    \right)
    +
    \left(
        -\frac{1}{2},
        \frac{1}{2},
        0
    \right)
$$

Performing component-wise vector addition:

$$
    \vec{v}'
    =
    \left(
        \frac{1}{4}+\frac{1}{4}-\frac{1}{2},
        \frac{1}{4}+\frac{1}{4}+\frac{1}{2},
        \frac{1}{4}-\frac{1}{4}+0
    \right)
$$

Which finally gives us:

$$
    \boxed{
        \vec{v}'=(0,1,0)
    }
$$


#### 5.5.4.6. Constructing the Resulting Pure Quaternion

We have calculated that the scalar component of our quaternion is:

$$
    p'_s=0
$$

And its vector component is:

$$
    \vec{v}'=(0,1,0)
$$

Therefore, our resulting quaternion is:

$$
    \boxed{
        p'=(0,0,1,0)
    }
$$

Or, using our imaginary unit notation:

$$
    \boxed{
        p'=j
    }
$$

Extracting the imaginary components of our resulting quaternion, we get our rotated 3D vector:

$$
    \boxed{
        \vec{v}'=(0,1,0)
    }
$$

Exactly the same result that we calculated using Rodrigues' rotation formula!


#### 5.5.4.7. Verifying Our Result

Before moving forward, let's verify that our quaternion rotation has not changed the magnitude of our original vector.

Our original vector was:

$$
    \vec{v}=(1,0,0)
$$

Its magnitude:

$$
    |\vec{v}|
    =
    \sqrt{1^2+0^2+0^2}
    =
    1
$$

Our rotated vector is:

$$
    \vec{v}'=(0,1,0)
$$

Its magnitude:

$$
    |\vec{v}'|
    =
    \sqrt{0^2+1^2+0^2}
    =
    1
$$

Therefore:

$$
    \boxed{
        |\vec{v}'|=|\vec{v}|
    }
$$

But is this property true only for our particular numerical example?

No.

Remember that the magnitude of a quaternion product is equal to the product of the magnitudes of its individual quaternions:

$$
    |q_1q_2|=|q_1||q_2|
$$

Using this property on our quaternion rotation formula:

$$
    |p'|=|qpq^*|
$$

We get:

$$
    |p'|=|q||p||q^*|
$$

Since our rotation quaternion is a unit quaternion:

$$
    |q|=1
$$

And since quaternion conjugation preserves magnitude:

$$
    |q^*|=|q|=1
$$

Substituting these values:

$$
    |p'|=1\cdot|p|\cdot1
$$

Therefore:

$$
    \boxed{
        |p'|=|p|
    }
$$

Remember from [Section 5.3.2.](#532-magnitude-of-a-pure-quaternion) that the magnitude of a pure quaternion is equal to the magnitude of the 3D vector it represents.

Therefore:

$$
    \boxed{
        |\vec{v}'|=|\vec{v}|
    }
$$

We have just mathematically proven that rotating a 3D vector using a unit quaternion preserves the original vector's magnitude.

This is particularly important for our orbit camera, because rotating our camera's position relative to our target should not change the distance between our camera and that target.

That distance will be controlled separately using our mouse scroll input.


#### 5.5.4.8. Summary

Throughout this section, we learned how to rotate an arbitrary 3D vector using quaternions.

The entire process can be separated into the following steps:

1. Normalize the rotation axis:

$$
    \vec{n}
    =
    \frac{\vec{a}}{|\vec{a}|},
    \qquad
    |\vec{a}|\neq0
$$

2. Represent the original 3D vector as a pure quaternion:

$$
    p=(0,\vec{v})
$$

3. Construct a unit quaternion representing the desired rotation:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

4. Calculate the conjugate of the rotation quaternion:

$$
    q^*
    =
    \left(
        \cos\frac{\theta}{2},
        -\vec{n}\sin\frac{\theta}{2}
    \right)
$$

5. Perform the quaternion rotation operation:

$$
    \boxed{
        p'=qpq^*
    }
$$

6. Extract the vector component of the resulting pure quaternion:

$$
    p'=(0,\vec{v}')
$$

We have also mathematically proven that:

- The quaternion sandwich product produces a pure quaternion when rotating a pure quaternion using a unit quaternion.
- Quaternion rotation produces exactly the same result as Rodrigues' rotation formula.
- The physical 3D rotation angle is twice the angle used to construct the rotation quaternion.
- Quaternion rotations preserve the magnitude of the original 3D vector.
- The original vector does not need to be normalized in order to be rotated.

However, there is one more interesting property that I want you to understand before we start combining multiple quaternion rotations.

Let's imagine that instead of using our rotation quaternion $q$, we reverse the signs of all 4 of its components, giving us:

$$
    -q=(-w,-x,-y,-z)
$$

Would this quaternion represent a different 3D rotation?

Interestingly enough, the answer is no.

And this is exactly what we are going to mathematically prove in the next section.


## 5.6. Equivalent Rotation Quaternions

In the previous section, we mathematically proved that we can rotate an arbitrary 3D vector using the following quaternion rotation formula:

$$
    p'=qpq^*
$$

Where:

- $p=(0,\vec{v})$ is our pure quaternion representing the original 3D vector.
- $q$ is our unit quaternion representing the desired 3D rotation.
- $q^*$ is the conjugate of our rotation quaternion.
- $p'=(0,\vec{v}')$ is our resulting pure quaternion representing the rotated 3D vector.

But there is one interesting property of rotation quaternions that might not seem intuitive at first.

Let's take an arbitrary unit quaternion:

$$
    q=(w,x,y,z)
$$

And let's construct another quaternion by reversing the signs of all 4 of its components:

$$
    -q=(-w,-x,-y,-z)
$$

Clearly, these are 2 mathematically different quaternions:

$$
    q\neq-q
$$

However, when used to rotate a 3D vector, both of these quaternions produce exactly the same result.

In other words:

$$
    \boxed{
        q \text{ and } -q
        \text{ represent the same 3D rotation}
    }
$$

How is this possible?

Let's mathematically prove it first and then try to understand its geometrical meaning.


### 5.6.1. Proving That Opposite Quaternions Represent the Same Rotation

Let's take our original rotation quaternion:

$$
    q=(w,\vec{u})
$$

Its conjugate:

$$
    q^*=(w,-\vec{u})
$$

And our pure quaternion representing the original 3D vector:

$$
    p=(0,\vec{v})
$$

Using our original rotation quaternion, we would perform the following rotation operation:

$$
    p'_1=qpq^*
$$

Now let's construct another rotation quaternion by reversing the signs of all of the components of our original rotation quaternion:

$$
    -q=(-w,-\vec{u})
$$

Before using this quaternion to perform a rotation, let's verify that it is also a unit quaternion.

Remember our quaternion magnitude formula:

$$
    |q|=\sqrt{w^2+x^2+y^2+z^2}
$$

Calculating the magnitude of our negated quaternion:

$$
    |-q|
    =
    \sqrt{
        (-w)^2+
        (-x)^2+
        (-y)^2+
        (-z)^2
    }
$$

Remember that squaring a negative real number produces the same result as squaring its positive counterpart.

Therefore:

$$
    |-q|
    =
    \sqrt{
        w^2+x^2+y^2+z^2
    }
$$

Which gives us:

$$
    |-q|=|q|
$$

And since our original rotation quaternion is a unit quaternion:

$$
    \boxed{
        |-q|=1
    }
$$

Great! We have proven that reversing the signs of all 4 quaternion components does not change its magnitude.

Therefore, our negated quaternion is also a valid unit quaternion that can be used to represent a 3D rotation.


#### 5.6.1.1. Calculating the Conjugate of a Negated Quaternion

Remember that when calculating the conjugate of a quaternion, we preserve the sign of its scalar component and reverse the signs of its imaginary components.

Our negated quaternion is:

$$
    -q=(-w,-\vec{u})
$$

Calculating its conjugate:

$$
    (-q)^*
    =
    (-w,-(-\vec{u}))
$$

Simplifying our negative signs:

$$
    (-q)^*=(-w,\vec{u})
$$

Now let's return to the conjugate of our original quaternion:

$$
    q^*=(w,-\vec{u})
$$

What happens if we reverse the signs of all of its components?

$$
    -q^*=(-w,\vec{u})
$$

Notice that we have obtained exactly the same quaternion.

Therefore:

$$
    \boxed{
        (-q)^*=-q^*
    }
$$

In other words, it does not matter whether we first negate a quaternion and then calculate its conjugate, or first calculate its conjugate and then negate it.

Both operations produce exactly the same result.


#### 5.6.1.2. Performing the Quaternion Rotation

Using our negated rotation quaternion, let's perform the following quaternion rotation operation:

$$
    p'_2=(-q)p(-q)^*
$$

From our previous calculations, we know that:

$$
    (-q)^*=-q^*
$$

Substituting this value into our quaternion rotation formula:

$$
    p'_2=(-q)p(-q^*)
$$

Now remember that negating a quaternion is equivalent to multiplying all of its components by a real scalar value of $-1$.

Therefore:

$$
    -q=(-1)q
$$

And:

$$
    -q^*=(-1)q^*
$$

Substituting these expressions:

$$
    p'_2=
    ((-1)q)p((-1)q^*)
$$

Remember that real scalar values commute with quaternions.

This means that we can move both of our real scalar values outside of our quaternion multiplication without changing the order of the quaternion operands:

$$
    p'_2=
    (-1)(-1)qpq^*
$$

And we know that:

$$
    (-1)(-1)=1
$$

Therefore:

$$
    p'_2=1\cdot qpq^*
$$

Which simplifies to:

$$
    \boxed{
        p'_2=qpq^*
    }
$$

But remember that when using our original rotation quaternion, we had:

$$
    p'_1=qpq^*
$$

Comparing both of our resulting quaternions:

$$
    p'_1=qpq^*
$$

$$
    p'_2=qpq^*
$$

We can conclude that:

$$
    \boxed{
        p'_1=p'_2
    }
$$

Or, expressing this mathematical relationship directly:

$$
    \boxed{
        qpq^*=(-q)p(-q)^*
    }
$$

And there we have it!

We have just mathematically proven that our original rotation quaternion $q$ and its negated counterpart $-q$ produce exactly the same rotation for any original 3D vector.

Keep in mind that we have not proven that these 2 quaternions are mathematically equal.

They are still different quaternions:

$$
    q\neq-q
$$

What we have proven is that the 3D rotations represented by these 2 quaternions are equivalent.


### 5.6.2. Understanding Equivalent Rotation Quaternions Using Rotation Angles

Now that we have mathematically proven that $q$ and $-q$ represent the same 3D rotation, let's try to understand why this happens from the perspective of our rotation angles.

Remember our rotation quaternion construction formula:

$$
    q(\theta)
    =
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Where:

- $\vec{n}$ is our normalized rotation axis.
- $\theta$ is our desired physical 3D rotation angle.

Now imagine that instead of rotating our original vector by an angle of $\theta$, we rotate it by:

$$
    \theta+360^\circ
$$

Would our original vector end up in a different position?

No.

Rotating a vector by an additional $360^\circ$ around the same rotation axis means performing one additional full revolution.

After completing this revolution, our vector returns to exactly the same position.

For example, rotating a vector by $90^\circ$ produces the same final result as rotating it by:

$$
    90^\circ+360^\circ=450^\circ
$$

Even though these are 2 different rotation angles, their resulting 3D rotations are equivalent.

Let's see how this mathematical relationship is represented using quaternions.


#### 5.6.2.1. Constructing a Quaternion Using an Additional Full Rotation

Our original rotation quaternion is:

$$
    q(\theta)
    =
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Now let's construct another rotation quaternion using our modified rotation angle:

$$
    \theta'=\theta+360^\circ
$$

Using our quaternion construction formula:

$$
    q(\theta')
    =
    \left(
        \cos\frac{\theta'}{2},
        \vec{n}\sin\frac{\theta'}{2}
    \right)
$$

Substituting our modified rotation angle:

$$
    q(\theta+360^\circ)
    =
    \left(
        \cos\frac{\theta+360^\circ}{2},
        \vec{n}\sin\frac{\theta+360^\circ}{2}
    \right)
$$

Separating our half-angle terms:

$$
    q(\theta+360^\circ)
    =
    \left(
        \cos\left(\frac{\theta}{2}+180^\circ\right),
        \vec{n}
        \sin\left(\frac{\theta}{2}+180^\circ\right)
    \right)
$$

Notice something interesting.

Even though we added $360^\circ$ to our physical 3D rotation angle, we have only added $180^\circ$ to our angle in quaternion space.

Remember the following trigonometric identities:

$$
    \cos(\alpha+180^\circ)=-\cos\alpha
$$

And:

$$
    \sin(\alpha+180^\circ)=-\sin\alpha
$$

In our particular situation:

$$
    \alpha=\frac{\theta}{2}
$$

Therefore:

$$
    \cos\left(\frac{\theta}{2}+180^\circ\right)
    =
    -\cos\frac{\theta}{2}
$$

And:

$$
    \sin\left(\frac{\theta}{2}+180^\circ\right)
    =
    -\sin\frac{\theta}{2}
$$

Substituting these values into our rotation quaternion:

$$
    q(\theta+360^\circ)
    =
    \left(
        -\cos\frac{\theta}{2},
        -\vec{n}\sin\frac{\theta}{2}
    \right)
$$

Factoring out our negative sign:

$$
    q(\theta+360^\circ)
    =
    -
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

But the quaternion inside our parentheses is our original rotation quaternion $q(\theta)$.

Therefore:

$$
    \boxed{
        q(\theta+360^\circ)=-q(\theta)
    }
$$

Great!

Now we can understand the equivalence between $q$ and $-q$ from another perspective.

Adding one full revolution to our desired physical 3D rotation angle reverses the signs of all 4 components of our rotation quaternion.

However, performing one additional full revolution does not change the final orientation of our rotated vector.

This is why both $q$ and $-q$ represent the same physical 3D rotation.


#### 5.6.2.2. What Happens After a 720-Degree Rotation?

Now let's take this idea one step further.

What happens if instead of adding $360^\circ$ to our original rotation angle, we add $720^\circ$?

Our modified rotation angle becomes:

$$
    \theta'=\theta+720^\circ
$$

Using our quaternion construction formula:

$$
    q(\theta+720^\circ)
    =
    \left(
        \cos\frac{\theta+720^\circ}{2},
        \vec{n}\sin\frac{\theta+720^\circ}{2}
    \right)
$$

Separating our half-angle terms:

$$
    q(\theta+720^\circ)
    =
    \left(
        \cos\left(\frac{\theta}{2}+360^\circ\right),
        \vec{n}
        \sin\left(\frac{\theta}{2}+360^\circ\right)
    \right)
$$

Remember that both sine and cosine functions repeat their values every $360^\circ$:

$$
    \cos(\alpha+360^\circ)=\cos\alpha
$$

And:

$$
    \sin(\alpha+360^\circ)=\sin\alpha
$$

Therefore:

$$
    q(\theta+720^\circ)
    =
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Which gives us:

$$
    \boxed{
        q(\theta+720^\circ)=q(\theta)
    }
$$

Notice the difference between these 2 mathematical relationships:

$$
    q(\theta+360^\circ)=-q(\theta)
$$

And:

$$
    q(\theta+720^\circ)=q(\theta)
$$

After performing an additional $360^\circ$ rotation, our physical orientation returns to its original state, but our rotation quaternion becomes its negated counterpart.

After performing an additional $720^\circ$ rotation, both our physical orientation and our rotation quaternion return to their original states.

Let's summarize these relationships:

| Physical 3D rotation angle | Resulting rotation quaternion |
|---|---|
| $\theta$ | $q$ |
| $\theta+360^\circ$ | $-q$ |
| $\theta+720^\circ$ | $q$ |
| $\theta+1080^\circ$ | $-q$ |
| $\theta+1440^\circ$ | $q$ |

So we can say that:

- Physical 3D rotations repeat every $360^\circ$.
- Rotation quaternion components constructed around a fixed normalized axis repeat every $720^\circ$.

And once again, this difference exists because we use half of our desired physical 3D rotation angle when constructing a rotation quaternion.


### 5.6.3. Geometrical Interpretation

Remember from [Section 5.4.1.](#541-geometric-interpretation-of-a-rotation-quaternion) that for a fixed normalized rotation axis $\vec{n}$, we can geometrically interpret a rotation quaternion using a unit circle in quaternion space.

We constructed our quaternion using:

$$
    q=(\cos\alpha,\vec{n}\sin\alpha)
$$

Where:

$$
    \alpha=\frac{\theta}{2}
$$

Let's imagine this unit circle once again:

                         Imaginary direction (n)
                                  ^
                                  |
                                  |         q
                                  |        *
                                  |       /
                                  |      /
                                  |     /
                                  |    / α
    ------------------------------O----------------------> Real axis
                                 /|
                                / |
                               /  |
                              /   |
                             *    |
                            -q    |
                                  |

Our quaternion $q$ has the following coordinates on this circle:

$$
    q=(\cos\alpha,\vec{n}\sin\alpha)
$$

While our negated quaternion has the following coordinates:

$$
    -q=(-\cos\alpha,-\vec{n}\sin\alpha)
$$

Notice that these 2 quaternions are located on exactly opposite sides of our unit circle.

The difference between their angles in quaternion space is:

$$
    180^\circ
$$

However, remember that the physical 3D rotation angle is twice the quaternion angle:

$$
    \theta=2\alpha
$$

Therefore, the difference between their represented physical rotation angles is:

$$
    2\cdot180^\circ=360^\circ
$$

And since a physical rotation of an additional $360^\circ$ does not change the final orientation of an object, both quaternions represent exactly the same 3D rotation.

Keep in mind that this unit circle is only a 2D cross-section of our entire unit quaternion space.

In reality, a quaternion consists of 4 components:

$$
    q=(w,x,y,z)
$$

And all unit quaternions satisfy the following mathematical condition:

$$
    w^2+x^2+y^2+z^2=1
$$

Similarly to how the equation:

$$
    x^2+y^2=1
$$

Describes a unit circle in 2D space, and:

$$
    x^2+y^2+z^2=1
$$

Describes the surface of a unit sphere in 3D space, the equation:

$$
    w^2+x^2+y^2+z^2=1
$$

Describes a **3-sphere** in 4-dimensional space.

Mathematically, this is commonly denoted as:

$$
    S^3
$$

Do not confuse the name 3-sphere with an ordinary sphere in our physical 3D space.

An ordinary sphere's surface is a 2-sphere, denoted as $S^2$, because its surface is 2-dimensional even though it exists in 3-dimensional space.

Similarly, the surface described by our unit quaternion equation is 3-dimensional, even though it exists in 4-dimensional space.

Every unit quaternion corresponds to a point on this 3-sphere.

For every point representing a particular 3D rotation:

$$
    q=(w,x,y,z)
$$

There is another point located on exactly the opposite side of the 3-sphere:

$$
    -q=(-w,-x,-y,-z)
$$

These opposite points are called **antipodal points**.

Because each pair of antipodal unit quaternions represents the same physical 3D rotation, mathematicians say that unit quaternions form a **double cover** of the space of 3D rotations.

In other words, every possible 3D rotation can be represented by exactly 2 unit quaternions:

$$
    \boxed{
        q
        \qquad\text{and}\qquad
        -q
    }
$$

You do not need to understand the more advanced mathematics behind the 3-sphere or the double cover in order to implement our camera.

For now, the important thing to understand is that 2 different points in unit quaternion space can represent exactly the same physical 3D orientation.


### 5.6.4. Numerical Example

Let's take a relatively simple numerical example to verify everything that we have learned throughout this section.

Let's rotate the following vector:

$$
    \vec{v}=(1,0,0)
$$

Around our positive Z axis:

$$
    \vec{n}=(0,0,1)
$$

By the following 2 rotation angles:

$$
    \theta_1=90^\circ
$$

And:

$$
    \theta_2=450^\circ
$$

Notice that:

$$
    \theta_2=\theta_1+360^\circ
$$

Based on our previous mathematical derivations, we expect both rotation quaternions to produce exactly the same rotated 3D vector.


#### 5.6.4.1. Constructing Our First Rotation Quaternion

Our first rotation angle is:

$$
    \theta_1=90^\circ
$$

Calculating its half-angle:

$$
    \frac{\theta_1}{2}=45^\circ
$$

We know that:

$$
    \cos45^\circ=\frac{\sqrt{2}}{2}
$$

And:

$$
    \sin45^\circ=\frac{\sqrt{2}}{2}
$$

Substituting our values into our rotation quaternion construction formula:

$$
    q_1
    =
    \left(
        \frac{\sqrt{2}}{2},
        (0,0,1)\frac{\sqrt{2}}{2}
    \right)
$$

Performing scalar multiplication:

$$
    \boxed{
        q_1
        =
        \left(
            \frac{\sqrt{2}}{2},
            0,
            0,
            \frac{\sqrt{2}}{2}
        \right)
    }
$$

Or, using our imaginary unit notation:

$$
    q_1
    =
    \frac{\sqrt{2}}{2}
    +
    \frac{\sqrt{2}}{2}k
$$


#### 5.6.4.2. Constructing Our Second Rotation Quaternion

Our second rotation angle is:

$$
    \theta_2=450^\circ
$$

Calculating its half-angle:

$$
    \frac{\theta_2}{2}=225^\circ
$$

We know that:

$$
    \cos225^\circ=-\frac{\sqrt{2}}{2}
$$

And:

$$
    \sin225^\circ=-\frac{\sqrt{2}}{2}
$$

Substituting our values into our rotation quaternion construction formula:

$$
    q_2
    =
    \left(
        -\frac{\sqrt{2}}{2},
        (0,0,1)\left(-\frac{\sqrt{2}}{2}\right)
    \right)
$$

Performing scalar multiplication:

$$
    \boxed{
        q_2
        =
        \left(
            -\frac{\sqrt{2}}{2},
            0,
            0,
            -\frac{\sqrt{2}}{2}
        \right)
    }
$$

Or, using our imaginary unit notation:

$$
    q_2
    =
    -\frac{\sqrt{2}}{2}
    -
    \frac{\sqrt{2}}{2}k
$$

Comparing both of our rotation quaternions:

$$
    q_1
    =
    \left(
        \frac{\sqrt{2}}{2},
        0,
        0,
        \frac{\sqrt{2}}{2}
    \right)
$$

$$
    q_2
    =
    \left(
        -\frac{\sqrt{2}}{2},
        0,
        0,
        -\frac{\sqrt{2}}{2}
    \right)
$$

We can clearly see that:

$$
    \boxed{
        q_2=-q_1
    }
$$

Which is exactly what we expected.


#### 5.6.4.3. Rotating Our Vector Using the First Quaternion

First of all, let's represent our original 3D vector as a pure quaternion:

$$
    p=(0,1,0,0)
$$

Or:

$$
    p=i
$$

Let's also calculate the conjugate of our first rotation quaternion:

$$
    q_1^*
    =
    \frac{\sqrt{2}}{2}
    -
    \frac{\sqrt{2}}{2}k
$$

Using our quaternion rotation formula:

$$
    p'_1=q_1pq_1^*
$$

Substituting our quaternions:

$$
    p'_1
    =
    \left(
        \frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}k
    \right)
    i
    \left(
        \frac{\sqrt{2}}{2}
        -
        \frac{\sqrt{2}}{2}k
    \right)
$$

First, let's calculate $q_1p$:

$$
    q_1p
    =
    \frac{\sqrt{2}}{2}i
    +
    \frac{\sqrt{2}}{2}ki
$$

Remember that:

$$
    ki=j
$$

Therefore:

$$
    q_1p
    =
    \frac{\sqrt{2}}{2}i
    +
    \frac{\sqrt{2}}{2}j
$$

Now let's multiply our resulting quaternion by $q_1^*$:

$$
    p'_1
    =
    \left(
        \frac{\sqrt{2}}{2}i
        +
        \frac{\sqrt{2}}{2}j
    \right)
    \left(
        \frac{\sqrt{2}}{2}
        -
        \frac{\sqrt{2}}{2}k
    \right)
$$

Expanding our multiplication:

$$
    p'_1
    =
    \frac{1}{2}i
    -
    \frac{1}{2}ik
    +
    \frac{1}{2}j
    -
    \frac{1}{2}jk
$$

Remember our quaternion imaginary unit multiplication rules:

$$
    ik=-j
$$

And:

$$
    jk=i
$$

Substituting these values:

$$
    p'_1
    =
    \frac{1}{2}i
    +
    \frac{1}{2}j
    +
    \frac{1}{2}j
    -
    \frac{1}{2}i
$$

Combining all of our identical terms:

$$
    p'_1=0i+1j
$$

Therefore:

$$
    \boxed{
        p'_1=j
    }
$$

Or:

$$
    p'_1=(0,0,1,0)
$$

Extracting our vector component:

$$
    \boxed{
        \vec{v}'_1=(0,1,0)
    }
$$


#### 5.6.4.4. Rotating Our Vector Using the Second Quaternion

Now let's perform the exact same operation using our second rotation quaternion:

$$
    q_2
    =
    -\frac{\sqrt{2}}{2}
    -
    \frac{\sqrt{2}}{2}k
$$

Calculating its conjugate:

$$
    q_2^*
    =
    -\frac{\sqrt{2}}{2}
    +
    \frac{\sqrt{2}}{2}k
$$

Our original pure quaternion remains unchanged:

$$
    p=i
$$

Using our quaternion rotation formula:

$$
    p'_2=q_2pq_2^*
$$

Substituting our quaternions:

$$
    p'_2
    =
    \left(
        -\frac{\sqrt{2}}{2}
        -
        \frac{\sqrt{2}}{2}k
    \right)
    i
    \left(
        -\frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}k
    \right)
$$

First, let's calculate $q_2p$:

$$
    q_2p
    =
    -\frac{\sqrt{2}}{2}i
    -
    \frac{\sqrt{2}}{2}ki
$$

Since:

$$
    ki=j
$$

We get:

$$
    q_2p
    =
    -\frac{\sqrt{2}}{2}i
    -
    \frac{\sqrt{2}}{2}j
$$

Now let's multiply our resulting quaternion by $q_2^*$:

$$
    p'_2
    =
    \left(
        -\frac{\sqrt{2}}{2}i
        -
        \frac{\sqrt{2}}{2}j
    \right)
    \left(
        -\frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}k
    \right)
$$

Expanding our multiplication:

$$
    p'_2
    =
    \frac{1}{2}i
    -
    \frac{1}{2}ik
    +
    \frac{1}{2}j
    -
    \frac{1}{2}jk
$$

Notice something interesting.

We have obtained exactly the same mathematical expression as we obtained when rotating our original vector using our first rotation quaternion.

Using our quaternion imaginary unit multiplication rules:

$$
    ik=-j
$$

And:

$$
    jk=i
$$

We get:

$$
    p'_2
    =
    \frac{1}{2}i
    +
    \frac{1}{2}j
    +
    \frac{1}{2}j
    -
    \frac{1}{2}i
$$

Combining our identical terms:

$$
    \boxed{
        p'_2=j
    }
$$

Or:

$$
    p'_2=(0,0,1,0)
$$

Extracting our vector component:

$$
    \boxed{
        \vec{v}'_2=(0,1,0)
    }
$$


#### 5.6.4.5. Comparing Our Results

Let's compare both of our rotations:

| Property | First rotation | Second rotation |
|---|---|---|
| Rotation angle | $90^\circ$ | $450^\circ$ |
| Quaternion half-angle | $45^\circ$ | $225^\circ$ |
| Rotation quaternion | $q$ | $-q$ |
| Original vector | $(1,0,0)$ | $(1,0,0)$ |
| Rotated vector | $(0,1,0)$ | $(0,1,0)$ |

Even though we used 2 mathematically different rotation quaternions, we obtained exactly the same rotated 3D vector:

$$
    \boxed{
        \vec{v}'_1=\vec{v}'_2
    }
$$

Great! Our numerical example confirms what we have mathematically proven earlier.


### 5.6.5. Negating a Quaternion vs. Conjugating a Quaternion

Before moving forward, I want to make sure that you do not confuse the following 2 mathematical operations:

- Negating a quaternion.
- Calculating the conjugate of a quaternion.

Let's take an arbitrary unit rotation quaternion:

$$
    q=(w,x,y,z)
$$

Negating our quaternion gives us:

$$
    -q=(-w,-x,-y,-z)
$$

While calculating its conjugate gives us:

$$
    q^*=(w,-x,-y,-z)
$$

Notice that the difference between these 2 mathematical operations is what happens to our scalar component.

When negating a quaternion, we reverse the signs of all 4 of its components.

When calculating its conjugate, we reverse the signs of only its 3 imaginary components.

But more importantly, these 2 mathematical operations have different geometrical meanings.


#### 5.6.5.1. Negating a Rotation Quaternion

Remember what we have proven throughout this section:

$$
    \boxed{
        qpq^*=(-q)p(-q)^*
    }
$$

Negating our rotation quaternion does not change the physical 3D rotation that it represents.


#### 5.6.5.2. Conjugating a Rotation Quaternion

Remember our rotation quaternion:

$$
    q
    =
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

Calculating its conjugate:

$$
    q^*
    =
    \left(
        \cos\frac{\theta}{2},
        -\vec{n}\sin\frac{\theta}{2}
    \right)
$$

Remember the following trigonometric identities:

$$
    \cos(-\alpha)=\cos\alpha
$$

And:

$$
    \sin(-\alpha)=-\sin\alpha
$$

Using these identities, we can rewrite our quaternion conjugate as:

$$
    q^*
    =
    \left(
        \cos\left(-\frac{\theta}{2}\right),
        \vec{n}\sin\left(-\frac{\theta}{2}\right)
    \right)
$$

Notice that this is exactly our rotation quaternion construction formula, but with a negative rotation angle.

Therefore:

$$
    \boxed{
        q^*(\theta)=q(-\theta)
    }
$$

Since our rotation quaternion is a unit quaternion:

$$
    q^{-1}=q^*
$$

Which means that the conjugate of our rotation quaternion represents its inverse rotation.

For example, if our original rotation quaternion represents a rotation of $90^\circ$ around the positive Z axis, its conjugate represents a rotation of $-90^\circ$ around the same axis.

Let's summarize the differences:

| Quaternion | Components | Represented 3D rotation |
|---|---|---|
| $q$ | $(w,x,y,z)$ | Original rotation |
| $-q$ | $(-w,-x,-y,-z)$ | Same rotation |
| $q^*$ | $(w,-x,-y,-z)$ | Inverse rotation |
| $-q^*$ | $(-w,x,y,z)$ | Same inverse rotation |

This distinction will become particularly important when we start constructing our camera's view matrix, because we will need to calculate the inverse of our camera's orientation rather than simply negate its quaternion.


### 5.6.6. Why Is This Important for Our Camera?

At this point, you might be wondering why we need to understand that 2 different quaternions can represent the same 3D rotation.

For our interactive camera, we will store its orientation using a unit quaternion.

Let's imagine that at some point our camera's orientation is represented by:

$$
    q_{\text{camera}}
    =
    (w,x,y,z)
$$

And at another point, its orientation is represented by:

$$
    q'_{\text{camera}}
    =
    (-w,-x,-y,-z)
$$

If we simply compare all 4 components of these quaternions, they might appear to represent completely different camera orientations.

However, as we now know:

$$
    q'_{\text{camera}}=-q_{\text{camera}}
$$

Which means that both quaternions represent exactly the same camera orientation.

Both of them will produce the same:

- Camera forward direction.
- Camera up direction.
- Camera right direction.
- Camera position, when rotating the same orbit offset around our target.
- Camera view matrix, assuming the same camera position.

Therefore, when comparing 2 camera orientations, comparing their quaternion components directly is not always enough.

We need to distinguish between comparing quaternions as mathematical objects and comparing the physical 3D rotations that they represent.

This property also becomes particularly important when interpolating between 2 camera orientations.

Interpolation means gradually moving from one orientation to another instead of changing it instantaneously.

Since $q$ and $-q$ represent the same orientation but are located on opposite sides of our unit quaternion space, choosing which quaternion representation to interpolate towards can affect the path taken during the transition.

We will not be implementing quaternion interpolation in this lesson, so I will not elaborate any further on this topic.

For now, just remember that different quaternion components do not necessarily mean different physical 3D orientations.


### 5.6.7. Summary

Throughout this section, we learned that every 3D rotation can be represented by 2 different unit quaternions:

$$
    \boxed{
        q
        \qquad\text{and}\qquad
        -q
    }
$$

Even though:

$$
    q\neq-q
$$

Both quaternions produce exactly the same rotation when used in our quaternion sandwich product:

$$
    \boxed{
        qpq^*=(-q)p(-q)^*
    }
$$

We also mathematically proven that adding $360^\circ$ to our physical rotation angle reverses the signs of all 4 components of our rotation quaternion:

$$
    \boxed{
        q(\theta+360^\circ)=-q(\theta)
    }
$$

While adding $720^\circ$ returns our original rotation quaternion:

$$
    \boxed{
        q(\theta+720^\circ)=q(\theta)
    }
$$

We learned that:

- Physical 3D rotations repeat every $360^\circ$.
- Rotation quaternion components constructed around a fixed normalized axis repeat every $720^\circ$.
- Opposite unit quaternions represent the same physical 3D rotation.
- Unit quaternions form a double cover of the space of 3D rotations.
- Negating a rotation quaternion preserves its represented rotation.
- Conjugating a unit rotation quaternion produces its inverse rotation.

At this point, we know how to construct a quaternion representing a single rotation, how to use it to rotate an arbitrary 3D vector, and why different quaternions can represent equivalent rotations.

But remember that our interactive camera will not be limited to performing a single rotation.

Every time we move our mouse, we will construct new rotation quaternions representing changes to our camera's orientation.

So how do we combine these new rotations with the camera's existing orientation?

Do we need to rotate our camera vectors separately for every individual rotation that has happened since our application started?

Or can we somehow combine all of these rotations into a single rotation quaternion?

Fortunately for us, quaternion multiplication allows us to do exactly that.

And this is what we are going to learn in the next section.


## 5.7. Combining Quaternion Rotations

So far, we have learned how to construct a quaternion that represents a single 3D rotation and how to use it to rotate an arbitrary 3D vector.

But remember that our interactive camera will not be limited to performing a single rotation.

Let's imagine that we perform the following sequence of rotations:

1. Rotate our camera by $30^\circ$ around the Y axis.
2. Rotate our camera by $45^\circ$ around the X axis.
3. Rotate our camera by $15^\circ$ around the Z axis.

Each of these rotations can be represented using a separate rotation quaternion.

But do we really need to store every single rotation quaternion that has been constructed since our application started?

Imagine what would happen if we continuously moved our mouse for several minutes. We could end up with thousands of individual rotation quaternions.

And every time we wanted to calculate our camera orientation, we would have to apply all of these rotations again.

Fortunately for us, just like with rotation matrices, we can combine multiple quaternion rotations into a single mathematical object.

In the case of quaternions, we do this using **quaternion multiplication**.


### 5.7.1. Order of Quaternion Multiplication

Let's imagine that we have an arbitrary 3D vector:

$$
    \vec{v}
$$

Which we represent using a pure quaternion:

$$
    p=(0,\vec{v})
$$

And we have 2 unit quaternions representing 2 different rotations:

$$
    q_1
$$

And:

$$
    q_2
$$

Let's say that we want to perform the following operations:

1. Rotate our original vector using $q_1$.
2. Rotate our resulting vector using $q_2$.

Remember our quaternion rotation formula from [Section 5.5.](#55-rotating-a-vector-using-a-quaternion):

$$
    p'=qpq^*
$$

Using this formula, let's mathematically derive how these 2 separate rotations can be combined into a single rotation quaternion.


#### 5.7.1.1. Performing the First Rotation

First of all, let's rotate our original vector using our first rotation quaternion $q_1$.

Using our quaternion rotation formula:

$$
    p_1=q_1pq_1^*
$$

Our resulting quaternion $p_1$ represents the 3D vector obtained after performing our first rotation:

$$
    p_1=(0,\vec{v}_1)
$$

We can visualize this operation like this:

    Original vector                  Rotated vector
        v                  q₁              v₁
        ────────────────────────────────►


#### 5.7.1.2. Performing the Second Rotation

Now let's rotate our resulting quaternion $p_1$ using our second rotation quaternion $q_2$.

Once again, using our quaternion rotation formula:

$$
    p_2=q_2p_1q_2^*
$$

Notice that we are no longer rotating our original quaternion $p$.

Instead, we are rotating the quaternion $p_1$ that represents the result of our first rotation.

We can visualize the entire sequence like this:

    Original vector       First rotation       Second rotation
          v                     v₁                    v₂
          ──────────q₁─────────►──────────q₂─────────►

From our previous calculations, we know that:

$$
    p_1=q_1pq_1^*
$$

Substituting this expression into our second rotation formula:

$$
    p_2=q_2(q_1pq_1^*)q_2^*
$$

Expanding our parentheses:

$$
    p_2=q_2q_1pq_1^*q_2^*
$$

Remember that quaternion multiplication is associative.

This means that we can change how our quaternion multiplications are grouped without changing the order of the quaternion operands.

For example:

$$
    (q_1q_2)q_3=q_1(q_2q_3)
$$

Using this property, let's regroup our quaternion multiplication:

$$
    p_2=(q_2q_1)p(q_1^*q_2^*)
$$

Notice something interesting.

Our original pure quaternion $p$ is once again placed between 2 quaternion expressions.

On its left side, we have:

$$
    q_2q_1
$$

And on its right side, we have:

$$
    q_1^*q_2^*
$$

This already looks very similar to our original quaternion rotation formula:

$$
    p'=qpq^*
$$

But can we express these 2 quaternion products using a single rotation quaternion and its conjugate?


#### 5.7.1.3. Conjugate of a Quaternion Product

Before continuing our mathematical derivation, we need to understand one more property of quaternion conjugation.

Let's take 2 arbitrary quaternions:

$$
    q_1=(a,\vec{b})
$$

And:

$$
    q_2=(c,\vec{d})
$$

Remember our quaternion multiplication formula:

$$
    q_1q_2
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        a\vec{d}+c\vec{b}+\vec{b}\times\vec{d}
    \right)
$$

What happens if we calculate the conjugate of this entire quaternion product?

Remember that in order to calculate the conjugate of a quaternion, we preserve its scalar component and reverse the signs of its imaginary components.

Therefore:

$$
    (q_1q_2)^*
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        -a\vec{d}-c\vec{b}-\vec{b}\times\vec{d}
    \right)
$$

Now let's separately calculate the conjugates of our original 2 quaternions:

$$
    q_1^*=(a,-\vec{b})
$$

And:

$$
    q_2^*=(c,-\vec{d})
$$

Let's multiply these 2 conjugates together, but in the reverse order:

$$
    q_2^*q_1^*
    =
    (c,-\vec{d})(a,-\vec{b})
$$

Using our quaternion multiplication formula:

$$
    q_2^*q_1^*
    =
    \left(
        ca-(-\vec{d})\cdot(-\vec{b}),
        c(-\vec{b})
        +
        a(-\vec{d})
        +
        (-\vec{d})\times(-\vec{b})
    \right)
$$

Simplifying our negative signs:

$$
    q_2^*q_1^*
    =
    \left(
        ca-\vec{d}\cdot\vec{b},
        -c\vec{b}
        -
        a\vec{d}
        +
        \vec{d}\times\vec{b}
    \right)
$$

Remember that real scalar multiplication is commutative:

$$
    ca=ac
$$

The dot product is also commutative:

$$
    \vec{d}\cdot\vec{b}
    =
    \vec{b}\cdot\vec{d}
$$

However, the cross product is anticommutative:

$$
    \vec{d}\times\vec{b}
    =
    -(\vec{b}\times\vec{d})
$$

Substituting these mathematical relationships into our expression:

$$
    q_2^*q_1^*
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        -c\vec{b}
        -
        a\vec{d}
        -
        \vec{b}\times\vec{d}
    \right)
$$

Rearranging our vector component terms:

$$
    q_2^*q_1^*
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        -a\vec{d}
        -
        c\vec{b}
        -
        \vec{b}\times\vec{d}
    \right)
$$

Now let's compare this result to our previously calculated conjugate of the quaternion product:

$$
    (q_1q_2)^*
    =
    \left(
        ac-\vec{b}\cdot\vec{d},
        -a\vec{d}
        -
        c\vec{b}
        -
        \vec{b}\times\vec{d}
    \right)
$$

Notice that both mathematical expressions are exactly the same.

Therefore:

$$
    \boxed{
        (q_1q_2)^*=q_2^*q_1^*
    }
$$

Great! We have just mathematically proven that the conjugate of a quaternion product is equal to the product of its individual conjugates multiplied in the reverse order.

Notice that the order of multiplication has changed.

In general:

$$
    (q_1q_2)^*\neq q_1^*q_2^*
$$

This is a very important mathematical property, especially when working with multiple quaternion rotations.


#### 5.7.1.4. Constructing the Combined Rotation Quaternion

Let's return to our previously derived expression:

$$
    p_2=(q_2q_1)p(q_1^*q_2^*)
$$

Using our newly proven quaternion conjugation property:

$$
    (q_2q_1)^*=q_1^*q_2^*
$$

Therefore, we can substitute:

$$
    q_1^*q_2^*=(q_2q_1)^*
$$

Into our rotation formula:

$$
    p_2=(q_2q_1)p(q_2q_1)^*
$$

Now let's introduce a new quaternion:

$$
    q_{\text{combined}}=q_2q_1
$$

Substituting this quaternion into our expression:

$$
    p_2
    =
    q_{\text{combined}}
    p
    q_{\text{combined}}^*
$$

Do you recognize this mathematical formula?

It is exactly our original quaternion rotation formula!

This means that instead of performing 2 separate quaternion rotations, we can first multiply both of our rotation quaternions together to construct a single rotation quaternion.

Therefore:

$$
    \boxed{
        q_{\text{combined}}=q_2q_1
    }
$$

And:

$$
    \boxed{
        p'
        =
        q_{\text{combined}}
        p
        q_{\text{combined}}^*
    }
$$

Both approaches produce exactly the same rotated 3D vector.

We can visualize this mathematical relationship like this:

    Performing rotations separately:

         v ──────q₁──────► v₁ ──────q₂──────► v₂


    Performing the combined rotation:

         v ────────────q₂q₁─────────────────► v₂

Instead of applying both rotation quaternions separately, we can construct a single rotation quaternion that contains the combined effect of both rotations.


#### 5.7.1.5. Is Our Combined Rotation Quaternion Still a Unit Quaternion?

Remember that both of our original rotation quaternions are unit quaternions:

$$
    |q_1|=1
$$

And:

$$
    |q_2|=1
$$

But does multiplying 2 unit quaternions together also produce a unit quaternion?

Remember that the magnitude of a quaternion product is equal to the product of the magnitudes of its individual quaternions:

$$
    |q_1q_2|=|q_1||q_2|
$$

Our combined rotation quaternion is:

$$
    q_{\text{combined}}=q_2q_1
$$

Calculating its magnitude:

$$
    |q_{\text{combined}}|
    =
    |q_2q_1|
$$

Using our quaternion magnitude property:

$$
    |q_{\text{combined}}|
    =
    |q_2||q_1|
$$

Substituting our unit quaternion magnitudes:

$$
    |q_{\text{combined}}|=1\cdot1
$$

Therefore:

$$
    \boxed{
        |q_{\text{combined}}|=1
    }
$$

Great!

We have just mathematically proven that multiplying 2 unit quaternions together produces another unit quaternion.

This means that we can continuously combine rotation quaternions without mathematically violating our unit quaternion condition.

However, remember that in computer programming, floating-point calculations are not always perfectly accurate.

After performing hundreds or thousands of quaternion multiplications, small numerical errors can accumulate, causing our quaternion magnitude to become slightly different from 1.

For this reason, when updating our camera's orientation, it is a good idea to normalize the resulting quaternion:

$$
    q_{\text{normalized}}
    =
    \frac{q_{\text{combined}}}{|q_{\text{combined}}|}
$$

This allows us to correct accumulated floating-point errors and maintain a valid unit quaternion.


#### 5.7.1.6. Does the Order of Rotation Matter?

Throughout our previous mathematical derivation, we established that if we first apply rotation $q_1$ and then apply rotation $q_2$, our combined rotation quaternion is:

$$
    q_{\text{combined}}=q_2q_1
$$

But what happens if we reverse the order of our quaternion multiplication?

$$
    q'_{\text{combined}}=q_1q_2
$$

Would we obtain exactly the same rotation?

In general, no.

Remember from [Section 4.3.](#43-introducing-quaternions) that quaternion multiplication is not commutative.

In general:

$$
    \boxed{
        q_1q_2\neq q_2q_1
    }
$$

This is not just some inconvenient mathematical property of quaternions.

It actually reflects how rotations behave in our physical 3D space.

Imagine rotating an object around the X axis and then around the Y axis.

Now imagine performing the exact same rotations, but in the reverse order.

Depending on the rotation axes and rotation angles, the object can end up with a completely different orientation.

Let's mathematically demonstrate this using a relatively simple numerical example.


#### 5.7.1.7. Numerical Example

Let's take the following original 3D vector:

$$
    \vec{v}=(0,0,1)
$$

And let's define 2 rotations:

- A positive $90^\circ$ rotation around the X axis.
- A positive $90^\circ$ rotation around the Y axis.

Our rotation axes are:

$$
    \vec{n}_x=(1,0,0)
$$

And:

$$
    \vec{n}_y=(0,1,0)
$$

Both of our rotation axes are already normalized.

Our desired rotation angles are:

$$
    \theta_x=\theta_y=90^\circ
$$

Calculating our half-angles:

$$
    \frac{\theta_x}{2}
    =
    \frac{\theta_y}{2}
    =
    45^\circ
$$

We know that:

$$
    \cos45^\circ=\sin45^\circ=\frac{\sqrt{2}}{2}
$$

Let's construct our rotation quaternions.


**1. Constructing the X-axis rotation quaternion**

Using our rotation quaternion construction formula:

$$
    q_x
    =
    \left(
        \cos45^\circ,
        \vec{n}_x\sin45^\circ
    \right)
$$

Substituting our calculated values:

$$
    q_x
    =
    \left(
        \frac{\sqrt{2}}{2},
        (1,0,0)\frac{\sqrt{2}}{2}
    \right)
$$

Which gives us:

$$
    \boxed{
        q_x
        =
        \left(
            \frac{\sqrt{2}}{2},
            \frac{\sqrt{2}}{2},
            0,
            0
        \right)
    }
$$

Or, using our imaginary unit notation:

$$
    q_x
    =
    \frac{\sqrt{2}}{2}
    +
    \frac{\sqrt{2}}{2}i
$$


**2. Constructing the Y-axis rotation quaternion**

Analogously:

$$
    q_y
    =
    \left(
        \cos45^\circ,
        \vec{n}_y\sin45^\circ
    \right)
$$

Substituting our calculated values:

$$
    q_y
    =
    \left(
        \frac{\sqrt{2}}{2},
        (0,1,0)\frac{\sqrt{2}}{2}
    \right)
$$

Which gives us:

$$
    \boxed{
        q_y
        =
        \left(
            \frac{\sqrt{2}}{2},
            0,
            \frac{\sqrt{2}}{2},
            0
        \right)
    }
$$

Or:

$$
    q_y
    =
    \frac{\sqrt{2}}{2}
    +
    \frac{\sqrt{2}}{2}j
$$


**3. Combining our rotations: X axis followed by Y axis**

Let's first rotate our original vector around the X axis and then around the Y axis.

Remember that the quaternion representing the rotation performed first is placed on the right side of our quaternion product.

Therefore:

$$
    q_{X\rightarrow Y}=q_yq_x
$$

Substituting our rotation quaternions:

$$
    q_{X\rightarrow Y}
    =
    \left(
        \frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}j
    \right)
    \left(
        \frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}i
    \right)
$$

Expanding our multiplication:

$$
    q_{X\rightarrow Y}
    =
    \frac{1}{2}
    +
    \frac{1}{2}i
    +
    \frac{1}{2}j
    +
    \frac{1}{2}ji
$$

Remember that:

$$
    ji=-k
$$

Therefore:

$$
    \boxed{
        q_{X\rightarrow Y}
        =
        \frac{1}{2}
        +
        \frac{1}{2}i
        +
        \frac{1}{2}j
        -
        \frac{1}{2}k
    }
$$

Or:

$$
    \boxed{
        q_{X\rightarrow Y}
        =
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2},
            -\frac{1}{2}
        \right)
    }
$$


**4. Combining our rotations: Y axis followed by X axis**

Now let's perform our rotations in the reverse order.

First, we rotate our original vector around the Y axis and then around the X axis.

Therefore:

$$
    q_{Y\rightarrow X}=q_xq_y
$$

Substituting our rotation quaternions:

$$
    q_{Y\rightarrow X}
    =
    \left(
        \frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}i
    \right)
    \left(
        \frac{\sqrt{2}}{2}
        +
        \frac{\sqrt{2}}{2}j
    \right)
$$

Expanding our multiplication:

$$
    q_{Y\rightarrow X}
    =
    \frac{1}{2}
    +
    \frac{1}{2}j
    +
    \frac{1}{2}i
    +
    \frac{1}{2}ij
$$

Remember that:

$$
    ij=k
$$

Therefore:

$$
    \boxed{
        q_{Y\rightarrow X}
        =
        \frac{1}{2}
        +
        \frac{1}{2}i
        +
        \frac{1}{2}j
        +
        \frac{1}{2}k
    }
$$

Or:

$$
    \boxed{
        q_{Y\rightarrow X}
        =
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$


**5. Comparing our combined rotation quaternions**

Let's place our 2 resulting quaternions next to each other:

$$
    q_{X\rightarrow Y}
    =
    \left(
        \frac{1}{2},
        \frac{1}{2},
        \frac{1}{2},
        -\frac{1}{2}
    \right)
$$

And:

$$
    q_{Y\rightarrow X}
    =
    \left(
        \frac{1}{2},
        \frac{1}{2},
        \frac{1}{2},
        \frac{1}{2}
    \right)
$$

Notice that their Z imaginary components have different signs.

Therefore:

$$
    q_{X\rightarrow Y}\neq q_{Y\rightarrow X}
$$

But remember from [Section 5.6.](#56-equivalent-rotation-quaternions) that different unit quaternions can sometimes represent the same 3D rotation.

So we also need to check whether these quaternions are negated counterparts of each other.

Negating our first combined rotation quaternion:

$$
    -q_{X\rightarrow Y}
    =
    \left(
        -\frac{1}{2},
        -\frac{1}{2},
        -\frac{1}{2},
        \frac{1}{2}
    \right)
$$

Clearly:

$$
    -q_{X\rightarrow Y}\neq q_{Y\rightarrow X}
$$

Therefore, these are not equivalent rotation quaternions.

They represent 2 genuinely different physical 3D rotations.


**6. Rotating our original vector**

Remember our original vector:

$$
    \vec{v}=(0,0,1)
$$

Its pure quaternion representation is:

$$
    p=k
$$

Let's first rotate it using our first combined rotation quaternion:

$$
    p'_{X\rightarrow Y}
    =
    q_{X\rightarrow Y}
    p
    q_{X\rightarrow Y}^*
$$

Substituting our imaginary unit notation:

$$
    p'_{X\rightarrow Y}
    =
    \frac{1}{2}(1+i+j-k)
    k
    \frac{1}{2}(1-i-j+k)
$$

Moving our real scalar values outside of our quaternion multiplication:

$$
    p'_{X\rightarrow Y}
    =
    \frac{1}{4}
    (1+i+j-k)k(1-i-j+k)
$$

Performing our first quaternion multiplication:

$$
    (1+i+j-k)k
    =
    k+ik+jk-k^2
$$

Remember that:

$$
    ik=-j
$$

$$
    jk=i
$$

$$
    k^2=-1
$$

Therefore:

$$
    (1+i+j-k)k
    =
    1+i-j+k
$$

Substituting our result:

$$
    p'_{X\rightarrow Y}
    =
    \frac{1}{4}
    (1+i-j+k)(1-i-j+k)
$$

Expanding our remaining quaternion multiplication:

$$
    p'_{X\rightarrow Y}
    =
    \frac{1}{4}
    \left(
        (1-i-j+k)
        +
        (1+i-j-k)
        +
        (-1-i-j-k)
        +
        (-1+i-j+k)
    \right)
$$

Combining all of our components:

$$
    p'_{X\rightarrow Y}
    =
    \frac{1}{4}(-4j)
$$

Therefore:

$$
    \boxed{
        p'_{X\rightarrow Y}=-j
    }
$$

Which gives us the following rotated 3D vector:

$$
    \boxed{
        \vec{v}'_{X\rightarrow Y}=(0,-1,0)
    }
$$

Now let's rotate our original vector using our second combined rotation quaternion:

$$
    p'_{Y\rightarrow X}
    =
    q_{Y\rightarrow X}
    p
    q_{Y\rightarrow X}^*
$$

Substituting our quaternions:

$$
    p'_{Y\rightarrow X}
    =
    \frac{1}{4}
    (1+i+j+k)k(1-i-j-k)
$$

Performing our first quaternion multiplication:

$$
    (1+i+j+k)k
    =
    k+ik+jk+k^2
$$

Substituting our imaginary unit multiplication rules:

$$
    (1+i+j+k)k
    =
    -1+i-j+k
$$

Therefore:

$$
    p'_{Y\rightarrow X}
    =
    \frac{1}{4}
    (-1+i-j+k)(1-i-j-k)
$$

Expanding our remaining quaternion multiplication:

$$
    p'_{Y\rightarrow X}
    =
    \frac{1}{4}
    \left(
        (-1+i+j+k)
        +
        (1+i+j-k)
        +
        (-1+i-j-k)
        +
        (1+i-j+k)
    \right)
$$

Combining all of our components:

$$
    p'_{Y\rightarrow X}
    =
    \frac{1}{4}(4i)
$$

Therefore:

$$
    \boxed{
        p'_{Y\rightarrow X}=i
    }
$$

Which gives us the following rotated 3D vector:

$$
    \boxed{
        \vec{v}'_{Y\rightarrow X}=(1,0,0)
    }
$$


**7. Comparing our resulting vectors**

Let's summarize both of our rotations:

| Rotation order | Combined quaternion | Resulting 3D vector |
|---|---|---|
| X axis, then Y axis | $q_yq_x$ | $(0,-1,0)$ |
| Y axis, then X axis | $q_xq_y$ | $(1,0,0)$ |

We can also visualize how both rotation sequences affect our original 3D vector.

First rotation sequence:

    Positive Z axis
          |
          | Rotate 90° around X
          v
    Negative Y axis
          |
          | Rotate 90° around Y
          v
    Negative Y axis

Notice that our second rotation does not change our already rotated vector, because our vector is now parallel to our second rotation axis.

Second rotation sequence:

    Positive Z axis
          |
          | Rotate 90° around Y
          v
    Positive X axis
          |
          | Rotate 90° around X
          v
    Positive X axis

Similarly, our second rotation does not change our already rotated vector, because our vector is now parallel to our second rotation axis.

However, our final vectors are completely different.

Therefore:

$$
    \boxed{
        \vec{v}'_{X\rightarrow Y}
        \neq
        \vec{v}'_{Y\rightarrow X}
    }
$$

This is a practical demonstration of why the order of quaternion multiplication matters when combining 3D rotations.


#### 5.7.1.8. Combining More Than 2 Rotations

Now that we understand how to combine 2 quaternion rotations, let's imagine that we want to combine 3 rotations.

We first apply rotation $q_1$:

$$
    p_1=q_1pq_1^*
$$

Then rotation $q_2$:

$$
    p_2=q_2p_1q_2^*
$$

And finally rotation $q_3$:

$$
    p_3=q_3p_2q_3^*
$$

Substituting our previous rotation results:

$$
    p_3
    =
    q_3
    \left(
        q_2
        (q_1pq_1^*)
        q_2^*
    \right)
    q_3^*
$$

Rearranging our quaternion multiplication parentheses:

$$
    p_3
    =
    (q_3q_2q_1)
    p
    (q_1^*q_2^*q_3^*)
$$

Using our quaternion conjugation property:

$$
    (q_3q_2q_1)^*
    =
    q_1^*q_2^*q_3^*
$$

Therefore:

$$
    p_3
    =
    (q_3q_2q_1)
    p
    (q_3q_2q_1)^*
$$

Introducing our combined rotation quaternion:

$$
    \boxed{
        q_{\text{combined}}=q_3q_2q_1
    }
$$

We get:

$$
    p_3
    =
    q_{\text{combined}}
    p
    q_{\text{combined}}^*
$$

Analogously, if we want to combine an arbitrary number of sequential rotations:

$$
    q_1,q_2,q_3,\ldots,q_m
$$

Our combined rotation quaternion becomes:

$$
    \boxed{
        q_{\text{combined}}
        =
        q_m\cdots q_3q_2q_1
    }
$$

Notice that, when all rotation axes are expressed in the same fixed coordinate system, the first rotation that we want to apply is placed furthest to the right, while the last rotation that we want to apply is placed furthest to the left.


#### 5.7.1.9. Summary

Throughout this section, we learned how to combine multiple rotations into a single rotation quaternion.

We mathematically proved that:

$$
    \boxed{
        (q_1q_2)^*=q_2^*q_1^*
    }
$$

And that if we first perform rotation $q_1$ and then rotation $q_2$, our combined rotation quaternion is:

$$
    \boxed{
        q_{\text{combined}}=q_2q_1
    }
$$

We also learned that:

- Quaternion multiplication is associative.
- Quaternion multiplication is not commutative.
- Multiplying unit quaternions together mathematically produces another unit quaternion.
- Quaternion normalization can be used to correct accumulated floating-point errors.
- The order in which we combine rotations affects the resulting physical 3D orientation.

But there is still one very important question that we need to answer before we can start implementing our quaternion-based camera.

Let's imagine that our camera already has some orientation represented by:

$$
    q_{\text{camera}}
$$

And we construct a new rotation quaternion representing a change in our camera orientation:

$$
    q_{\text{rotation}}
$$

Should we update our camera orientation using:

$$
    q'_{\text{camera}}
    =
    q_{\text{rotation}}q_{\text{camera}}
$$

Or should we use:

$$
    q'_{\text{camera}}
    =
    q_{\text{camera}}q_{\text{rotation}}
$$

As we have just learned, these 2 mathematical operations are not generally equivalent.

So which one should we use?

The answer depends on whether we want to rotate our camera around an axis belonging to our world space or around an axis belonging to our camera's local space.

And this is exactly what we are going to discuss in the next section.


## 5.8. World Space vs. Local Space Rotations

In the previous lesson, we already learned the differences between world space and local space coordinate systems, so I will not be explaining these concepts again.

However, there is one important thing that we need to understand when working with quaternion rotations.

Whenever we construct a rotation quaternion:

$$
    q=
    \left(
        \cos\frac{\theta}{2},
        \vec{n}\sin\frac{\theta}{2}
    \right)
$$

We need to know whether our rotation axis $\vec{n}$ is expressed in world space or local space.

Remember that:

- World space axes remain fixed regardless of an object's orientation.
- Local space axes rotate together with the object.

This distinction determines the order in which we need to multiply our rotation quaternions when updating an object's orientation.


### 5.8.1. Representing Object Orientation Using a Quaternion

Let's imagine that we have an object whose current orientation is represented by a unit quaternion:

$$
    q
$$

Throughout this lesson, our orientation quaternion will represent a rotation from our object's local coordinate system into our world coordinate system.

Therefore, if we have an arbitrary direction vector expressed in local space:

$$
    p_{\text{local}}=(0,\vec{v}_{\text{local}})
$$

We can calculate its world space representation using:

$$
    \boxed{
        p_{\text{world}}=qp_{\text{local}}q^*
    }
$$

Analogously, using the inverse of our orientation quaternion, we can transform a world space direction back into local space:

$$
    \boxed{
        p_{\text{local}}=q^*p_{\text{world}}q
    }
$$

This also means that we can calculate the world space directions of our object's local X, Y and Z axes by rotating their corresponding local basis vectors using our object's orientation quaternion.

In the case of our camera, this will allow us to calculate its right, up and forward directions.


### 5.8.2. Performing a Rotation in World Space

Let's imagine that our object already has an orientation represented by:

$$
    q
$$

And we want to perform an additional rotation around an axis defined in world space, represented by the following rotation quaternion:

$$
    q_{\text{world}}
$$

First, let's transform an arbitrary local direction into world space using our object's existing orientation:

$$
    p_{\text{world}}=qp_{\text{local}}q^*
$$

Since our additional rotation is defined in world space, we need to apply it to our already transformed direction:

$$
    p'_{\text{world}}
    =
    q_{\text{world}}
    p_{\text{world}}
    q_{\text{world}}^*
$$

Substituting our previously calculated world space pure quaternion:

$$
    p'_{\text{world}}
    =
    q_{\text{world}}
    (qp_{\text{local}}q^*)
    q_{\text{world}}^*
$$

Using the associativity property of quaternion multiplication:

$$
    p'_{\text{world}}
    =
    (q_{\text{world}}q)
    p_{\text{local}}
    (q^*q_{\text{world}}^*)
$$

Remember from our previous section that the conjugate of a quaternion product reverses the order of its operands:

$$
    (q_{\text{world}}q)^*
    =
    q^*q_{\text{world}}^*
$$

Therefore:

$$
    p'_{\text{world}}
    =
    (q_{\text{world}}q)
    p_{\text{local}}
    (q_{\text{world}}q)^*
$$

Which means that our object's new orientation quaternion is:

$$
    \boxed{
        q'=q_{\text{world}}q
    }
$$

In other words, when performing a rotation around an axis defined in world space, we multiply our current orientation quaternion by our additional rotation quaternion from the left side.

This operation is called **pre-multiplication**.


### 5.8.3. Performing a Rotation in Local Space

Now let's imagine that instead of performing a rotation around a world space axis, we want to rotate our object around one of its local axes.

Our additional rotation is represented by:

$$
    q_{\text{local}}
$$

Since our additional rotation is defined in local space, we first apply it to our local direction:

$$
    p'_{\text{local}}
    =
    q_{\text{local}}
    p_{\text{local}}
    q_{\text{local}}^*
$$

Then we transform our rotated local direction into world space using our object's existing orientation:

$$
    p'_{\text{world}}
    =
    qp'_{\text{local}}q^*
$$

Substituting our previously calculated local rotation:

$$
    p'_{\text{world}}
    =
    q
    (q_{\text{local}}p_{\text{local}}q_{\text{local}}^*)
    q^*
$$

Using the associativity property of quaternion multiplication:

$$
    p'_{\text{world}}
    =
    (qq_{\text{local}})
    p_{\text{local}}
    (q_{\text{local}}^*q^*)
$$

And since:

$$
    (qq_{\text{local}})^*
    =
    q_{\text{local}}^*q^*
$$

We get:

$$
    p'_{\text{world}}
    =
    (qq_{\text{local}})
    p_{\text{local}}
    (qq_{\text{local}})^*
$$

Which means that our object's new orientation quaternion is:

$$
    \boxed{
        q'=qq_{\text{local}}
    }
$$

In other words, when performing a rotation around an axis defined in local space, we multiply our current orientation quaternion by our additional rotation quaternion from the right side.

This operation is called **post-multiplication**.


### 5.8.4. Comparing World Space and Local Space Rotations

Let's compare both of our mathematically derived orientation update formulas:

| Rotation space | Multiplication type | Orientation update |
|---|---|---|
| World space | Pre-multiplication | $q'=q_{\text{world}}q$ |
| Local space | Post-multiplication | $q'=qq_{\text{local}}$ |

We can visualize the difference between these 2 mathematical operations like this:

    WORLD SPACE ROTATION

    Local vector ──► Existing orientation ──► Additional rotation


    LOCAL SPACE ROTATION

    Local vector ──► Additional rotation ──► Existing orientation

Remember that quaternion multiplication is not commutative.

Therefore, even if we use exactly the same numerical components for our additional rotation quaternion, changing the order of multiplication can produce a completely different resulting orientation.


#### 5.8.4.1. Numerical Example

Let's imagine that our object's current orientation represents a positive $90^\circ$ rotation around the Z axis:

$$
    q=
    \left(
        \frac{\sqrt{2}}{2},
        0,
        0,
        \frac{\sqrt{2}}{2}
    \right)
$$

After performing this rotation, our object's local X axis points along the positive world Y axis, while its local Y axis points along the negative world X axis.

                       +Y world
                       +X local
                           ^
                           |
                           |
    +Y local <-------------O---------------> +X world

Now let's construct another rotation quaternion representing a positive $90^\circ$ rotation around the X axis:

$$
    q_x=
    \left(
        \frac{\sqrt{2}}{2},
        \frac{\sqrt{2}}{2},
        0,
        0
    \right)
$$

If we interpret our additional rotation as a world space rotation:

$$
    q'_{\text{world}}=q_xq
$$

Using quaternion multiplication, we get:

$$
    \boxed{
        q'_{\text{world}}
        =
        \left(
            \frac{1}{2},
            \frac{1}{2},
            -\frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$

However, if we interpret our additional rotation as a local space rotation:

$$
    q'_{\text{local}}=qq_x
$$

We get:

$$
    \boxed{
        q'_{\text{local}}
        =
        \left(
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2},
            \frac{1}{2}
        \right)
    }
$$

Rotating our object's local basis vectors using both of these resulting orientation quaternions gives us the following world space directions:

| Local axis | Existing orientation | After world X rotation | After local X rotation |
|---|---|---|---|
| X axis | $(0,1,0)$ | $(0,0,1)$ | $(0,1,0)$ |
| Y axis | $(-1,0,0)$ | $(-1,0,0)$ | $(0,0,1)$ |
| Z axis | $(0,0,1)$ | $(0,-1,0)$ | $(1,0,0)$ |

Notice that when we rotate our object around its local X axis, the world space direction of that particular local axis remains unchanged.

However, when we rotate our object around the world X axis, its local X axis changes its direction.

Even though we used exactly the same additional rotation quaternion, we obtained 2 different physical 3D orientations.


### 5.8.5. Converting Rotation Quaternions Between Coordinate Systems

Let's imagine that our desired rotation is defined in local space, but we want to apply it using our world space orientation update formula.

We know that applying a local space rotation gives us:

$$
    q'=qq_{\text{local}}
$$

And applying an equivalent world space rotation should give us the same resulting orientation:

$$
    q'=q_{\text{world}}q
$$

Therefore:

$$
    q_{\text{world}}q=qq_{\text{local}}
$$

Let's multiply both sides of our equation by $q^*$ from the right side:

$$
    q_{\text{world}}qq^*
    =
    qq_{\text{local}}q^*
$$

Since our orientation quaternion is a unit quaternion:

$$
    qq^*=1
$$

We get:

$$
    \boxed{
        q_{\text{world}}
        =
        qq_{\text{local}}q^*
    }
$$

Notice that this mathematical operation has exactly the same form as our quaternion sandwich product.

However, instead of rotating a pure quaternion representing an ordinary 3D vector, we are transforming a rotation quaternion.

This operation changes the direction of our rotation axis from local space into world space while preserving our rotation angle.

Analogously, we can perform the opposite conversion:

$$
    \boxed{
        q_{\text{local}}
        =
        q^*q_{\text{world}}q
    }
$$

This means that we can represent the same additional rotation in either coordinate system, as long as we correctly transform its rotation axis.


### 5.8.6. Local Space Rotations in Our Camera

Remember from [Section 2.](#2-yaw-pitch-roll) that we want to control our camera's yaw, pitch and roll.

In our camera, these rotations will be performed around the camera's own local axes:

| Rotation | Local rotation axis |
|---|---|
| Yaw | Camera's up axis |
| Pitch | Camera's right axis |
| Roll | Camera's forward axis |

This means that whenever our camera rotates, its subsequent rotation axes should follow its newly updated orientation.

For example, after performing a roll rotation, our camera's up axis might no longer point along the world Y axis.

Performing yaw around the world Y axis would therefore produce a different result than performing yaw around our camera's local up axis.

Since our camera orientation will be represented by a quaternion:

$$
    q_{\text{camera}}
$$

We can simply construct our additional rotation quaternions using constant local rotation axes.

For yaw:

$$
    q_{\text{yaw}}
    =
    \left(
        \cos\frac{\theta_{\text{yaw}}}{2},
        \vec{u}_{\text{local}}\sin\frac{\theta_{\text{yaw}}}{2}
    \right)
$$

For pitch:

$$
    q_{\text{pitch}}
    =
    \left(
        \cos\frac{\theta_{\text{pitch}}}{2},
        \vec{r}_{\text{local}}\sin\frac{\theta_{\text{pitch}}}{2}
    \right)
$$

And for roll:

$$
    q_{\text{roll}}
    =
    \left(
        \cos\frac{\theta_{\text{roll}}}{2},
        \vec{f}_{\text{local}}\sin\frac{\theta_{\text{roll}}}{2}
    \right)
$$

Since all of these rotation axes are defined in local space, we update our camera's orientation using post-multiplication.

For example, if we first perform a local yaw rotation, followed by a local pitch rotation:

$$
    q_1=q_{\text{camera}}q_{\text{yaw}}
$$

$$
    q_2=q_1q_{\text{pitch}}
$$

Combining both orientation updates:

$$
    \boxed{
        q'_{\text{camera}}
        =
        q_{\text{camera}}q_{\text{yaw}}q_{\text{pitch}}
    }
$$

Notice that we do not need to manually recalculate our rotation axes in world space before performing each rotation.

The order of quaternion multiplication takes care of interpreting these rotation axes relative to our camera's current orientation.

Also, remember to normalize our resulting orientation quaternion to correct accumulated floating-point errors:

$$
    q_{\text{camera}}
    =
    \frac{q'_{\text{camera}}}{|q'_{\text{camera}}|}
$$


### 5.8.7. Summary

Throughout this section, we learned how to perform quaternion rotations in both world and local space.

For world space rotations:

$$
    \boxed{
        q'=q_{\text{world}}q
    }
$$

For local space rotations:

$$
    \boxed{
        q'=qq_{\text{local}}
    }
$$

We also learned how to convert rotation quaternions between both coordinate systems:

$$
    q_{\text{world}}=qq_{\text{local}}q^*
$$

$$
    q_{\text{local}}=q^*q_{\text{world}}q
$$

The most important thing to remember from this section is that the order of quaternion multiplication determines whether an additional rotation is performed relative to our world coordinate system or our object's local coordinate system, assuming that our orientation quaternion transforms local directions into world space.

At this point, we have all of the mathematical knowledge needed to implement our interactive quaternion-based orbit camera.

So let's finally see how all of these mathematical concepts are applied in our actual C++ application.





# 6. Framebuffer and Viewport

In the 1.2.3. section I talked a little bit about GLFW window, OpenGL viewport and OpenGL framebuffer. Here I want to spend a little more time explaining the difference between them, because when finding words to explain their differences I found out that I struggle to do so easily. Because the goal of these lessons is to teach you OpenGL and rendering basics in such a way that even a child could understand I decided that a separate section for this topic is necessary.

I think that explaining GLFW window is not going to be needed here, because you can think about this window the exact same way as any other application you use, that has the ability to be resized. Viewport and framebuffer is a bit different.

As mentioned before, viewport and framebuffer are 2 connected concepts but they cannot be thought as the same thing.

Before continuing I want you to imagine a multiplayer game on a PC or TV where at the same time 4 people can play. Because 4 players play it, there are 4 different camera views, which divide the screen in 4 equal rectangles:

    ┌──────────────────┬──────────────────┐
    │                  │                  │
    │    Camera 1      │    Camera 2      │
    │                  │                  │
    ├──────────────────┼──────────────────┤
    │                  │                  │
    │    Camera 3      │    Camera 4      │
    │                  │                  │
    └──────────────────┴──────────────────┘

As mentioned before:

- **Framebuffer** is a rendering target which stores pixel color values that are ready to be shown on the screen.
- **Viewport** is a rectangular area which specifies where on the framebuffer the rendered geometry should be mapped.

Now imagine these 2 configurations of framebuffer and viewport sizes:

1. Framebuffer - (800, 800), viewport - (400, 400)
2. Framebuffer - (400, 400), viewport - (800, 800)

For the first configuration we would be getting this:

            FRAMEBUFFER (800 × 800)
    ┌──────────────────┬──────────────────┐
    │                  │                  │
    │    Viewport 1    │    Viewport 2    │
    │                  │                  │
    │    400 × 400     │    400 × 400     │
    │                  │                  │
    ├──────────────────┼──────────────────┤
    │                  │                  │
    │    Viewport 3    │    Viewport 4    │
    │                  │                  │
    │    400 × 400     │    400 × 400     │
    │                  │                  │
    └──────────────────┴──────────────────┘

And the code part would look something like this:

```C++
// Top-left
glViewport(0, 400, 400, 400);
draw_camera_1();

// Top-right
glViewport(400, 400, 400, 400);
draw_camera_2();

// Bottom-left
glViewport(0, 0, 400, 400);
draw_camera_3();

// Bottom-right
glViewport(400, 0, 400, 400);
draw_camera_4();
```

Here we have a single framebuffer and 4 different viewports (application can have more than 1 viewport).

In the second configuration, we would have this:

            Viewport (800 × 800)
    ┌──────────────────┬──────────────────┐
    │                  │                  │
    │   Framebuffer 1  │   Framebuffer 2  │
    │                  │                  │
    │    400 × 400     │    400 × 400     │
    │                  │                  │
    ├──────────────────┼──────────────────┤
    │                  │                  │
    │   Framebuffer 3  │   Framebuffer 4  │
    │                  │                  │
    │    400 × 400     │    400 × 400     │
    │                  │                  │
    └──────────────────┴──────────────────┘

Code would looks like this:

```C++
// Framebuffer 1
glBindFramebuffer(GL_FRAMEBUFFER, framebuffer1);
glViewport(0, 0, 400, 400);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
draw_camera_1();

// Framebuffer 2
glBindFramebuffer(GL_FRAMEBUFFER, framebuffer2);
glViewport(0, 0, 400, 400);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
draw_camera_2();

// Framebuffer 3
glBindFramebuffer(GL_FRAMEBUFFER, framebuffer3);
glViewport(0, 0, 400, 400);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
draw_camera_3();

// Framebuffer 4
glBindFramebuffer(GL_FRAMEBUFFER, framebuffer4);
glViewport(0, 0, 400, 400);
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
draw_camera_4();
```

Do you understand the difference now? 

Not to elaborate any more, but I want you to understand that there isn't single "best choice" that works for all the possible situations. There are cases where a single framebuffer wih multiple viewports is better, as there are also situations where a single viewport with multiple framebuffers is better.

Also, if you have a single framebuffer (if app does not use more than 1) and if your framebuffer has a larger dimension than that viewport, you are essentially wasting memory of your system, because parts of the framebuffer are never used, just like in this example:

        FRAMEBUFFER (800 × 800)
    ┌──────────────────────────────┐
    │                              │
    │                              │
    │                              │
    │                              │
    ├──────────────┐               │
    │              │               │
    │      /\      │               │
    │     /  \     │               │
    │    /____\    │               │
    └──────────────┴───────────────┘
        VIEWPORT
        400 × 400

Just remember that viewport tells where on the framebuffer the rendered geometry should be mapped to. 