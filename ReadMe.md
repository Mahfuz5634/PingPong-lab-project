# 🏓 OpenGL Ping Pong Game

A **2D Ping Pong Game** built using **C++**, **OpenGL (GLFW + GLAD)**, and **GLM** for transformations.  
This project was created as part of our **Computer Graphics Laboratory** course.

---

## 👨‍💻 Team Members

| Name | Student ID |
|------|-------------|
| **Md. Mahfuz** | 0432310005101057 |
| **Shariar Hossain Srabon** | 0432310005101056 |
| **Hrithik Saha** | 0432310005101071 |

---

## 🎮 Game Overview

This is a simple yet fun **Ping Pong (Pong)** game implemented using modern OpenGL (Core Profile 3.3).  
It demonstrates real-time graphics rendering, keyboard input handling, collision detection, and transformation matrices.

---

## ⚙️ Features

- 🟦 Two-player gameplay (Player Blue vs Player Yellow)  
- 🧠 Collision detection and dynamic speed increment  
- 🎨 Paddle and ball color change on hit  
- 🕹️ Real-time movement using keyboard input  
- 💥 Game over detection and winner display in window title  
- 🧭 OpenGL transformations using **GLM**  
- ⚡ Smooth frame timing with `deltaTime`

---

## 🎮 Controls

| Key | Action |
|-----|---------|
| **W / S** | Move Left Paddle (Player Blue) Up / Down |
| **↑ / ↓** | Move Right Paddle (Player Yellow) Up / Down |
| **SPACE** | Start / Serve the ball |
| **ESC** | Exit the game |

---

## 🧩 Technologies Used

- **C++**
- **OpenGL (GLFW, GLAD)**
- **GLM (OpenGL Mathematics)**
- **Shader Programming**
- **Transformations, VBO, VAO**

---

## 🖼️ Game Preview

> 🎨 The game window shows:
> - Center divider line  
> - Left and right paddles  
> - A bouncing ball  
> - Background color and paddle color change effects  

Example title during gameplay:  

---

## 🧠 How It Works

- The **ball** moves according to time (`deltaTime`), speed, and direction.  
- **Collision detection** is handled via axis-aligned bounding boxes (AABB).  
- The **shader program** handles the drawing of rectangles (paddles, ball, divider).  
- On collision, the ball’s **speed increases** slightly, and its **color** changes to the paddle’s color.  
- If the ball passes either side, the opposite player wins.

---

## 🛠️ How to Run

### 1️⃣ Prerequisites
Make sure you have the following installed:
- C++ compiler (g++, clang, or MSVC)
- [GLFW](https://www.glfw.org/)
- [GLAD](https://glad.dav1d.de/)
- [GLM](https://github.com/g-truc/glm)
- OpenGL 3.3 or higher

### 2️⃣ Compile and Run (Example)
```bash
g++ main.cpp -lglfw -lGL -ldl -lX11 -lpthread -lXrandr -lXi -lGLM -o pingpong
./pingpong
