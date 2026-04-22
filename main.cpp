#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>
#include "main.hpp"



float g_pos_x = 0.0f;
float g_pos_y = 0.0f;
float g_pos_z = -5.0f;
float g_rot_y = 0.0f;


const char *vertexShaderSource = "#version 410 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform mat4 MVP;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = MVP * vec4(aPos, 1.0);\n"
    "}\0";

const char *fragmentShaderSource = "#version 410 core\n"
    "out vec4 FragColor;\n"
    "uniform vec3 Ka;\n"    // Ambient
    "uniform vec3 Kd;\n"    // Diffuse
    "uniform vec3 Ks;\n"    // Specular
    "uniform float Ns;\n"   // Shininess
    "uniform float d;\n"    // Opacity
    "void main()\n"
    "{\n"
    // สูตรการผสมสีแบบพื้นฐาน (Ambient + Diffuse)
    // ในอนาคตคุณสามารถเพิ่มการคำนวณทิศทางแสง (Light Direction) ได้ที่นี่
    "   vec3 finalColor = Ka + Kd;\n" 
    "   FragColor = vec4(finalColor, d);\n"
    "}\n\0";
GLuint compile_shaders() {
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return shaderProgram;
}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    (void)scancode;
    (void)mods;
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
        glfwSetWindowShouldClose(window, GL_TRUE);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    (void)xoffset;
    g_pos_z += (float)yoffset * 0.5f; 
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}  

void processInput(GLFWwindow *window)
{
    float move_speed = 0.05f;
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
        

    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    g_pos_y += move_speed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  g_pos_y -= move_speed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  g_pos_x -= move_speed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) g_pos_x += move_speed;
    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) g_rot_y -= move_speed;
    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) g_rot_y += move_speed;
}

int main() {

    t_obj_data  model = parse_obj("teapot.obj");
    t_material  mat;
    printf("Successfully loaded %d vertices and %d faces.\n", model.v_count, model.f_count);
    if (model.mtl_filename != NULL) {
        printf("Material library specified: %s\n", model.mtl_filename);
        mat = parse_mtl(model.mtl_filename);
    } else {
        printf("No material library specified in the OBJ file.\n");
        mat = parse_mtl("teapot2.mtl");
    }
    

    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "SCOP - The Spinning 42", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  
    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);
    glfwSetScrollCallback(window, scroll_callback);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) return -1;

    glEnable(GL_DEPTH_TEST);

    

    GLuint VAO, VBO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    unsigned int *indices = (unsigned int *)malloc(model.f_count * 3 * sizeof(unsigned int));

    for (int i = 0; i < model.f_count; i++)
    {
        indices[i * 3 + 0] = model.faces[i].v[0] - 1;
        indices[i * 3 + 1] = model.faces[i].v[1] - 1;
        indices[i * 3 + 2] = model.faces[i].v[2] - 1;
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, model.v_count * sizeof(t_vec3), model.vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
        model.f_count * 3 * sizeof(unsigned int),
        indices,
        GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(t_vec3), (void*)0);
    glEnableVertexAttribArray(0);
    // GLuint colorLoc = glGetUniformLocation(shaderProgram, "materialColor");


    GLuint shaderProgram = compile_shaders();
    GLint kaLoc = glGetUniformLocation(shaderProgram, "Ka");
    GLint kdLoc = glGetUniformLocation(shaderProgram, "Kd");
    GLint ksLoc = glGetUniformLocation(shaderProgram, "Ks");
    GLint nsLoc = glGetUniformLocation(shaderProgram, "Ns");
    GLint dLoc  = glGetUniformLocation(shaderProgram, "d");
    glEnable(GL_BLEND);    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glUniform3f(kaLoc, mat.ka[0], mat.ka[1], mat.ka[2]);
        glUniform3f(kdLoc, mat.kd[0], mat.kd[1], mat.kd[2]);
        glUniform3f(ksLoc, mat.ks[0], mat.ks[1], mat.ks[2]);
        glUniform1f(nsLoc, mat.ns);
        glUniform1f(dLoc, mat.d);

        processInput(window);
        


        // ==========================================
        // 🧮 อัปเดตเมทริกซ์ MVP ด้วยค่าใหม่
        // ==========================================
        // 1. Projection (มุมมอง Perspective)
        t_mat4 proj = mat4_perspective(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);

        // 2. View (กล้องใช้ค่า g_pos_z ที่ถูกซูมเข้า-ออกด้วยเมาส์)
        t_vec3 camera_pos = {0.0f, 0.0f, g_pos_z};
        t_mat4 view = mat4_translate((t_vec3){0.0f, 0.0f, g_pos_z});

        // 3. Model (เรียงลำดับคูณเมทริกซ์: จัดกึ่งกลาง -> หมุน -> ขยับตามที่กด)
        // 1. ถอยจุดศูนย์กลางกลับมาที่ (0, 0, 0)
        t_mat4 offset_center = mat4_translate((t_vec3){0.0f, 0.0f, -1.4f}); 
        
        // 2. หันหน้าเข้ากล้อง (หมุน 90 องศา = M_PI / 2.0f)
        t_mat4 face_camera = mat4_rotate_y(M_PI / 2.0f);
        
        // 3. การหมุนตามที่ผู้ใช้กดปุ่ม Q/E (g_rot_y)
        t_mat4 rotate_user = mat4_rotate_y(g_rot_y);
        
        // 4. การขยับซ้ายขวาบนล่าง (g_pos_x, g_pos_y)
        t_mat4 move_user = mat4_translate((t_vec3){g_pos_x, g_pos_y, 0.0f});

        // จับคูณรวมกันทีละคู่ (เริ่มจากขวาไปซ้ายของการทำงาน)
        // จัดกลาง -> หันกล้อง -> หมุนผู้ใช้ -> ขยับผู้ใช้
        t_mat4 m1 = mat4_multiply(face_camera, offset_center);
        t_mat4 m2 = mat4_multiply(rotate_user, m1);
        t_mat4 model_matrix = mat4_multiply(move_user, m2);

        // นำไปคูณกับ View และ Projection ต่อตามปกติ
        t_mat4 view_model = mat4_multiply(view, model_matrix);
        t_mat4 mvp = mat4_multiply(proj, view_model);
        // ส่งเมทริกซ์ MVP ทะลุเข้าไปหา Shader
        GLuint mvp_loc = glGetUniformLocation(shaderProgram, "MVP");
        glUniformMatrix4fv(mvp_loc, 1, GL_FALSE, mvp.m);
        // --------------------------------------------------

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, model.f_count * 3, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    free(model.vertices);
    free(model.faces);

    glfwTerminate();
    return 0;
}