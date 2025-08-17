/* Description */



/* Libraries */

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

/* Personal libraries */

#include "engine/nameComplete.h"

/* Macros definition */



/* Global variables */



/* Constants */

const unsigned int WINDOW_SIZE = 800;  // Ventana cuadrada
const char* WINDOW_TITLE = "OpenGL Pixel Renderer";

/* Structs */



/* Inicialization */



/* Functions */

// Función para manejar redimensionamiento de ventana
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

// Función para manejar input del teclado
void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

// Función para asignar color a cada pixel (implementa tu lógica aquí)
void assignPixelColor(int x, int y, float& r, float& g, float& b) {
    // Por ahora, gradiente simple de ejemplo
    // Cambia esta función para implementar tu lógica de color
    r = (float)x / WINDOW_SIZE;          // Rojo aumenta de izquierda a derecha
    g = (float)y / WINDOW_SIZE;          // Verde aumenta de abajo hacia arriba
    b = 0.5f;                            // Azul constante
}

/* Main */

int main() {
    // Inicializar GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Crear ventana
    GLFWwindow* window = glfwCreateWindow(WINDOW_SIZE, WINDOW_SIZE, WINDOW_TITLE, NULL, NULL);
    if (window == NULL) {
        std::cout << "Error: No se pudo crear la ventana GLFW" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Inicializar GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Error: No se pudo inicializar GLAD" << std::endl;
        return -1;
    }

    // Configurar viewport
    glViewport(0, 0, WINDOW_SIZE, WINDOW_SIZE);

    // Crear buffer de píxeles
    std::vector<float> pixels(WINDOW_SIZE * WINDOW_SIZE * 3); // RGB por cada pixel

    // Generar textura para renderizado de píxeles
    unsigned int texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // Vértices para un quad que ocupe toda la pantalla
    float quadVertices[] = {
        // Posiciones   // Coordenadas de textura
        -1.0f, -1.0f,   0.0f, 0.0f,
         1.0f, -1.0f,   1.0f, 0.0f,
         1.0f,  1.0f,   1.0f, 1.0f,
        -1.0f,  1.0f,   0.0f, 1.0f
    };

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    // Crear VAO, VBO, EBO
    unsigned int VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // Configurar atributos de vértices
    // Posiciones
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // Coordenadas de textura
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Shaders básicos
    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec2 aTexCoord;
        
        out vec2 TexCoord;
        
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
            TexCoord = aTexCoord;
        }
    )";

    const char* fragmentShaderSource = R"(
        #version 330 core
        out vec4 FragColor;
        
        in vec2 TexCoord;
        uniform sampler2D ourTexture;
        
        void main() {
            FragColor = texture(ourTexture, TexCoord);
        }
    )";

    // Compilar vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Compilar fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Crear programa de shader
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Limpiar shaders
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    std::cout << "Ventana creada: " << WINDOW_SIZE << "x" << WINDOW_SIZE << " píxeles" << std::endl;
    std::cout << "Presiona ESC para salir" << std::endl;

    // Loop principal
    while (!glfwWindowShouldClose(window)) {
        // Input
        processInput(window);

        // Generar colores para cada píxel
        for (int y = 0; y < WINDOW_SIZE; y++) {
            for (int x = 0; x < WINDOW_SIZE; x++) {
                int index = (y * WINDOW_SIZE + x) * 3;
                float r, g, b;
                
                // Llamar a la función de asignación de color
                assignPixelColor(x, y, r, g, b);
                
                // Guardar en el buffer
                pixels[index] = r;       // Rojo
                pixels[index + 1] = g;   // Verde
                pixels[index + 2] = b;   // Azul
            }
        }

        // Actualizar textura con los nuevos píxeles
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, WINDOW_SIZE, WINDOW_SIZE, 0, GL_RGB, GL_FLOAT, pixels.data());

        // Renderizar
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindTexture(GL_TEXTURE_2D, texture);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        // Intercambiar buffers y procesar eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Limpiar recursos
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);
    glDeleteTextures(1, &texture);

    glfwTerminate();
    return 0;
}