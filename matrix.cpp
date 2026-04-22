#include "main.hpp"

t_mat4 mat4_identity(void) {
    t_mat4 res;
    memset(res.m, 0, sizeof(res.m));
    
    res.m[0]  = 1.0f;
    res.m[5]  = 1.0f;
    res.m[10] = 1.0f;
    res.m[15] = 1.0f;
    
    return res;
}
t_mat4  mat4_multiply(t_mat4 a, t_mat4 b) {
    t_mat4 res;
    
    for (int col = 0; col < 4; col++) {
        for (int row = 0; row < 4; row++) {
            res.m[col * 4 + row] = 
                a.m[0 * 4 + row] * b.m[col * 4 + 0] +
                a.m[1 * 4 + row] * b.m[col * 4 + 1] +
                a.m[2 * 4 + row] * b.m[col * 4 + 2] +
                a.m[3 * 4 + row] * b.m[col * 4 + 3];
        }
    }
    return res;
}


t_mat4  mat4_translate(t_vec3 v) {
    t_mat4 res = mat4_identity();

    res.m[12] = v.x;
    res.m[13] = v.y;
    res.m[14] = v.z;
    
    return res;
}


t_mat4  mat4_rotate_y(float angle_rad) {
    t_mat4 res = mat4_identity();
    float c = cos(angle_rad);
    float s = sin(angle_rad);
    
    res.m[0]  = c;
    res.m[2]  = -s;
    res.m[8]  = s;
    res.m[10] = c;
    
    return res;
}

t_mat4  mat4_perspective(float fov_deg, float aspect_ratio, float near, float far) {
    t_mat4 res;
    memset(res.m, 0, sizeof(res.m));

    float fov_rad = fov_deg * (M_PI / 180.0f);
    
    float f = 1.0f / tan(fov_rad / 2.0f);

    res.m[0]  = f / aspect_ratio;
    res.m[5]  = f;
    res.m[10] = -(far + near) / (far - near);
    res.m[11] = -1.0f;
    res.m[14] = -(2.0f * far * near) / (far - near);

    return res;
}