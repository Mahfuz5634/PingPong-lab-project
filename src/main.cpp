// --------------------------------------------------------------------------
//             PART 1: OpenGL Setup, Window/Context, Shaders, Mesh Data
//                (Mahfuz : setup, shader/VAO/VBO, declarations)
// --------------------------------------------------------------------------

#include "glad.h"
#include "glfw3.h"
#include "glm/glm/glm.hpp"
#include "glm/glm/gtc/matrix_transform.hpp"
#include "glm/glm/gtc/type_ptr.hpp"
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>

// Function declarations and shared data
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow *window, float deltaTime);

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"uniform mat4 transform;\n"
"void main()\n"
"{\n"
"    gl_Position = transform * vec4(aPos, 1.0);\n"
"}\0";
const char *fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"uniform vec4 ourColor;\n"
"void main()\n"
"{\n"
"    FragColor = ourColor;\n"
"}\n\0";

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;
const float paddleWidth  = 0.05f;
const float paddleHeight = 0.25f;
const float dividerWidth = 0.01f;
const float ballSize     = 0.06f;

float paddleY1 = 0.0f, paddleY2 = 0.0f;
float ballX = 0.0f, ballY = 0.0f;
float ballSpeedX = 0.0f, ballSpeedY = 0.0f;
float baseSpeed = 0.9f, currentSpeed = baseSpeed;

glm::vec3 leftPaddleColor  = glm::vec3(0.0f, 1.0f, 1.0f);
glm::vec3 rightPaddleColor = glm::vec3(1.0f, 1.0f, 0.0f);
glm::vec3 ballColor        = glm::vec3(1.0f, 1.0f, 1.0f);

bool gameOver = false;
const char* player1Name = "Player Blue";
const char* player2Name = "Player Yellow";
const char* winnerName  = "";

// Axis-aligned bounding box collision between ball and paddle
static inline bool checkCollision(float bx, float by, float px, float py) {
    return (std::fabs(bx - px) < (paddleWidth/2 + ballSize/2) &&
            std::fabs(by - py) < (paddleHeight/2 + ballSize/2));
}

int main()
{
    srand((unsigned)time(NULL));
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "OpenGL Pong", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }

    // ----[ SHADER COMPILATION / PROGRAM LINKING ]----
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    int success; char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // ----[ VERTEX ARRAY / VERTEX BUFFER ]----
    float vertices[] = {
         0.5f,  0.5f, 0.0f,
         0.5f, -0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
         0.5f,  0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        -0.5f,  0.5f, 0.0f
    };
    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glUseProgram(shaderProgram);
    int transformLoc = glGetUniformLocation(shaderProgram, "transform");
    int colorLoc     = glGetUniformLocation(shaderProgram, "ourColor");
    float lastFrame = 0.0f;

    // ----[ END OF PART 1 ]----



// --------------------------------------------------------------------------
//                     Ball Movement, Input, Serve/Reset Logic
//                        (Hrithik: movement, input, start)
// --------------------------------------------------------------------------

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window, deltaTime);

        // Serve logic: SPACE restarts or starts (ball at rest)
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS &&
            ballSpeedX == 0.0f && ballSpeedY == 0.0f) {
            ballX = ballY = 0.0f;
            ballColor = glm::vec3(1.0f, 1.0f, 1.0f);
            currentSpeed = baseSpeed;
            gameOver = false;
            winnerName = "";
            float dirY = ((rand() % 100) / 100.0f) - 0.5f;
            ballSpeedX = (rand() % 2 == 0 ? 1.0f : -1.0f) * baseSpeed;
            ballSpeedY = dirY * baseSpeed;
        }

    // ----[movement, input, start end]----



// --------------------------------------------------------------------------
//           Physics, Collision Detection, Game Over Logic 
//                              (Srabon)
// --------------------------------------------------------------------------

        if (!gameOver) {
            // Move ball based on speed and time
            ballX += ballSpeedX * deltaTime;
            ballY += ballSpeedY * deltaTime;

            // Ball bounces off top/bottom screen
            if (ballY > 1.0f)  { ballY = 1.0f;  ballSpeedY = -ballSpeedY; }
            if (ballY < -1.0f) { ballY = -1.0f; ballSpeedY = -ballSpeedY; }

            // Ball bounces off paddles and changes color/speed
            if (checkCollision(ballX, ballY, -0.9f, paddleY1)) {
                float hitPos = (ballY - paddleY1) / (paddleHeight / 2.0f);
                ballSpeedX = std::fabs(currentSpeed);
                ballSpeedY = hitPos * currentSpeed;
                currentSpeed *= 1.05f;
                ballColor = leftPaddleColor;
            }
            if (checkCollision(ballX, ballY,  0.9f, paddleY2)) {
                float hitPos = (ballY - paddleY2) / (paddleHeight / 2.0f);
                ballSpeedX = -std::fabs(currentSpeed);
                ballSpeedY = hitPos * currentSpeed;
                currentSpeed *= 1.05f;
                ballColor = rightPaddleColor;
            }
            // Game over and winner if ball leaves either end
            if (ballX < -1.05f) {
                winnerName = player2Name;
                gameOver = true;
                ballX = ballY = 0.0f; ballSpeedX = ballSpeedY = 0.0f;
                currentSpeed = baseSpeed; ballColor = glm::vec3(1.0f, 1.0f, 1.0f);
            }
            if (ballX > 1.05f) {
                winnerName = player1Name;
                gameOver = true;
                ballX = ballY = 0.0f; ballSpeedX = ballSpeedY = 0.0f;
                currentSpeed = baseSpeed; ballColor = glm::vec3(1.0f, 1.0f, 1.0f);
            }
        }

    // ----[ Physics, Collision Detection, Game Over Logic end ]----


        // Dynamic window title
        std::string title;
        if (gameOver) {
            title = std::string("OpenGL Pong   Winner: ") + winnerName + "   [Press SPACE to Serve]";
        } else {
            title = "OpenGL Pong   [Press SPACE to Serve]";
        }
        glfwSetWindowTitle(window, title.c_str());

        // --------------------------------------------------------------------------
        //       Rendering, UI updates, Cleanup (Hrithik)
        //                                     
        // --------------------------------------------------------------------------

        // Rendering all objects to the screen 
        glClearColor(0.07f, 0.07f, 0.07f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        // Function for rendering rectangles
        auto drawRect = [&](const glm::vec3& pos, const glm::vec2& size, const glm::vec4& color){
            glm::mat4 t = glm::translate(glm::mat4(1.0f), pos);
            t = glm::scale(t, glm::vec3(size.x, size.y, 1.0f));
            glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(t));
            glUniform4f(colorLoc, color.r, color.g, color.b, color.a);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        };
        drawRect(glm::vec3(0.0f, 0.0f, 0.0f), glm::vec2(dividerWidth, 2.0f), glm::vec4(0.5f, 0.5f, 0.5f, 1.0f));
        drawRect(glm::vec3(-0.9f, paddleY1, 0.0f), glm::vec2(paddleWidth, paddleHeight), glm::vec4(leftPaddleColor, 1.0f));
        drawRect(glm::vec3( 0.9f, paddleY2, 0.0f), glm::vec2(paddleWidth, paddleHeight), glm::vec4(rightPaddleColor, 1.0f));
        drawRect(glm::vec3(ballX, ballY, 0.0f), glm::vec2(ballSize, ballSize), glm::vec4(ballColor, 1.0f));

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Resource cleanup
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwTerminate();
    return 0;
}

// Input mapping for paddles
void processInput(GLFWwindow *window, float deltaTime)
{
    float paddleSpeed = baseSpeed * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && paddleY1 + paddleHeight/2 < 1.0f) paddleY1 += paddleSpeed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && paddleY1 - paddleHeight/2 > -1.0f) paddleY1 -= paddleSpeed;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS && paddleY2 + paddleHeight/2 < 1.0f) paddleY2 += paddleSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS && paddleY2 - paddleHeight/2 > -1.0f) paddleY2 -= paddleSpeed;
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}
// Window resize handling
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
