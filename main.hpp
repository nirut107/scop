#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <string.h>
#include <cstdlib>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#ifndef MAIN_HPP
#define MAIN_HPP

typedef struct s_mat4 {
    float m[16];
} t_mat4;




typedef struct s_material {
    float ka[3];    // Ambient color
    float kd[3];    // Diffuse color
    float ks[3];    // Specular color
    float ns;       // Specular exponent (Shininess)
    float d;        // Dissolve (Opacity)
    int   illum;    // Illumination model
    char  mtl_filename[256]; // Material library filename (if specified)
} t_material;


typedef struct s_vec3 {
    float x;
    float y;
    float z;
} t_vec3;

typedef struct s_face {
    int v[3];
} t_face;

typedef struct s_v_node {
    t_vec3 vertex;
    struct s_v_node *next;
} t_v_node;


typedef struct s_f_node {
    t_face face;
    struct s_f_node *next;
} t_f_node;


typedef struct s_obj_data {
    t_vec3  *vertices;
    int     v_count;
    t_face  *faces;
    int     f_count;
    char    mtl_filename[256];
} t_obj_data;


t_obj_data      parse_obj(const char *filename);
t_obj_data      parse_obj(const char *filename);
t_mat4  mat4_perspective(float fov_deg, float aspect_ratio, float near, float far);
t_mat4 mat4_identity(void);
t_mat4  mat4_translate(t_vec3 v);
t_mat4  mat4_multiply(t_mat4 a, t_mat4 b);
t_mat4  mat4_rotate_y(float angle_rad);
t_material  parse_mtl(const char *filename);
#endif