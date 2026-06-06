#ifndef SHEADER_H_
#define SHEADER_H_

#include <stdbool.h>

typedef struct {
    unsigned int id;
} Shader;

void load_and_compile_shader(Shader *shader, const char *vertex_path, const char *fragment_path);
void use_shader(Shader *shader);
void shader_set_uniform_bool(Shader *shader, const char *name, bool value);
void shader_set_uniform_int(Shader *shader, const char *name, int value);
void shader_set_uniform_float(Shader *shader, const char *name, float value);
void shader_set_uniform_float4(Shader *shader, const char *name, float *value);

#endif
