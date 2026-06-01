// main.cpp
// Plano 3D como malha regular - OpenGL Moderno
// Sem textura e sem iluminação

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>
#include <vector>

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

struct Vertex {
    glm::vec3 position;
};

const char* vertexShaderSource = R"(
#version 330 core

layout(location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

const char* fragmentShaderSource = R"(
#version 330 core

out vec4 FragColor;

uniform vec3 objectColor;

void main()
{
    FragColor = vec4(objectColor, 1.0);
}
)";

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

unsigned int compileShader(unsigned int type, const char* source)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    char infoLog[512];

    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Erro ao compilar shader:\n" << infoLog << std::endl;
    }

    return shader;
}

unsigned int createShaderProgram()
{
    unsigned int vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    unsigned int fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    unsigned int shaderProgram = glCreateProgram();

    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    int success;
    char infoLog[512];

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "Erro ao linkar shader program:\n" << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

// =====================================================
// CRIAÇÃO DO PLANO COMO MALHA REGULAR
// =====================================================
//
// O plano é construído no eixo XZ.
// A coordenada Y permanece igual a zero.
//
// rows = quantidade de linhas da malha
// cols = quantidade de colunas da malha
//
// Total de vértices:
//
// rows * cols
//
// Total de quadriláteros:
//
// (rows - 1) * (cols - 1)
//
// Cada quadrilátero é dividido em dois triângulos.
// Portanto, o total de triângulos é:
//
// 2 * (rows - 1) * (cols - 1)
//
void createPlane(
    std::vector<Vertex>& vertices,
    std::vector<unsigned int>& indices,
    float width,
    float depth,
    unsigned int rows,
    unsigned int cols
) {
    vertices.clear();
    indices.clear();

    float halfWidth = 0.5f * width;
    float halfDepth = 0.5f * depth;

    float dx = width / static_cast<float>(cols - 1);
    float dz = depth / static_cast<float>(rows - 1);

    // =====================================================
    // GERAÇÃO DOS VÉRTICES
    // =====================================================

    for (unsigned int i = 0; i < rows; ++i) {
        float z = halfDepth - i * dz;

        for (unsigned int j = 0; j < cols; ++j) {
            float x = -halfWidth + j * dx;

            Vertex vertex;
            vertex.position = glm::vec3(x, 0.0f, z);

            vertices.push_back(vertex);
        }
    }

    // =====================================================
    // GERAÇÃO DOS ÍNDICES
    // =====================================================

    for (unsigned int i = 0; i < rows - 1; ++i) {
        for (unsigned int j = 0; j < cols - 1; ++j) {
            unsigned int i0 = i * cols + j;
            unsigned int i1 = i * cols + (j + 1);
            unsigned int i2 = (i + 1) * cols + j;
            unsigned int i3 = (i + 1) * cols + (j + 1);

            indices.push_back(i0);
            indices.push_back(i1);
            indices.push_back(i2);

            indices.push_back(i2);
            indices.push_back(i1);
            indices.push_back(i3);
        }
    }
}

int main()
{
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        SCR_WIDTH,
        SCR_HEIGHT,
        "Plano 3D - Malha Regular",
        nullptr,
        nullptr
    );

    if (window == nullptr) {
        std::cerr << "Erro ao criar janela GLFW." << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Erro ao inicializar GLAD." << std::endl;
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    unsigned int shaderProgram = createShaderProgram();

    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    createPlane(
        vertices,
        indices,
        4.0f,  // largura no eixo X
        4.0f,  // profundidade no eixo Z
        6,     // linhas
        6      // colunas
    );

    unsigned int VAO, VBO, EBO;

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(
        GL_ARRAY_BUFFER,
        vertices.size() * sizeof(Vertex),
        vertices.data(),
        GL_STATIC_DRAW
    );

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        indices.size() * sizeof(unsigned int),
        indices.data(),
        GL_STATIC_DRAW
    );

    glVertexAttribPointer(
        0,
        3,
        GL_FLOAT,
        GL_FALSE,
        sizeof(Vertex),
        (void*)offsetof(Vertex, position)
    );
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);

    while (!glfwWindowShouldClose(window)) {
        processInput(window);

        glClearColor(0.08f, 0.08f, 0.10f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        float time = static_cast<float>(glfwGetTime());

        glm::mat4 model = glm::mat4(1.0f);

        model = glm::rotate(
            model,
            time * glm::radians(20.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 3.0f, 6.0f),
            glm::vec3(0.0f, 0.0f, 0.0f),
            glm::vec3(0.0f, 1.0f, 0.0f)
        );

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        if (height == 0)
            height = 1;

        float aspectRatio =
            static_cast<float>(width) / static_cast<float>(height);

        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            aspectRatio,
            0.1f,
            100.0f
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "model"),
            1,
            GL_FALSE,
            glm::value_ptr(model)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "view"),
            1,
            GL_FALSE,
            glm::value_ptr(view)
        );

        glUniformMatrix4fv(
            glGetUniformLocation(shaderProgram, "projection"),
            1,
            GL_FALSE,
            glm::value_ptr(projection)
        );

        glUniform3f(
            glGetUniformLocation(shaderProgram, "objectColor"),
            0.20f,
            0.75f,
            0.30f
        );

        glBindVertexArray(VAO);

        // GL_LINE mostra a malha triangulada.
        // Troque para GL_FILL para visualizar o plano preenchido.
        //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

        glDrawElements(
            GL_TRIANGLES,
            static_cast<unsigned int>(indices.size()),
            GL_UNSIGNED_INT,
            0
        );

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);

    glfwTerminate();

    return 0;
}