#include <stdlib.h>
#include <stdio.h>

#include <glad/glad.h>

#include "shader.h"
#include "utils.h"

void load_and_compile_shader(Shader* shader, const char *vertex_path, const char *fragment_path) {

    unsigned int shaderProgram;
    unsigned int vertexShader, fragmentShader;
    int success;
    char infoLog[512];

    const char* vertex_source = read_entire_file(vertex_path);
    if (vertex_source == NULL) {
        printf("Failed to read vertex source %s", vertex_path);
        exit(1);
    }

    const char* fragment_source = read_entire_file(fragment_path);
    if (fragment_source == NULL) {
        printf("Failed to read vertex source %s", fragment_path);
        exit(1);
    }

    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertex_source, NULL);
    glCompileShader(vertexShader);

    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        printf("Failed to compile vertex shader: %s", infoLog);
        return;
    }

    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragment_source, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        printf("Failed to compile fragment shader: %s", infoLog);
        return;
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glUseProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        printf("Failed to link program: %s", infoLog);
        return;
    }

    shader->id = shaderProgram;

    free((void*) vertex_source);
    free((void*) fragment_source);
}

void use_shader(Shader *shader) {
    glUseProgram(shader->id);
}

void shader_set_uniform_bool(Shader *shader, const char *name, bool value) {
    glUniform1i(glGetUniformLocation(shader->id, name), value);
}

void shader_set_uniform_int(Shader *shader, const char *name, int value) {
    glUniform1i(glGetUniformLocation(shader->id, name), value);
}

void shader_set_uniform_float(Shader *shader, const char *name, float value) {
    glUniform1f(glGetUniformLocation(shader->id, name), value);
}

void shader_set_uniform_float4(Shader *shader, const char *name, float *value) {
    glUniformMatrix4fv(glGetUniformLocation(shader->id, name), 1, GL_FALSE, value);
}
