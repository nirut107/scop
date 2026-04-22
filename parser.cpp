#include "main.hpp"

void    add_vertex(t_v_node **head, t_vec3 data) {
    t_v_node *new_node = (t_v_node*)malloc(sizeof(t_v_node));
    new_node->vertex = data;
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
    } else {
        t_v_node *curr = *head;
        while (curr->next != NULL)
            curr = curr->next;
        curr->next = new_node;
    }
}

void    add_face(t_f_node **head, t_face data) {
    t_f_node *new_node = (t_f_node*)malloc(sizeof(t_f_node));
    new_node->face = data;
    new_node->next = NULL;

    if (*head == NULL) {
        *head = new_node;
    } else {
        t_f_node *curr = *head;
        while (curr->next != NULL)
            curr = curr->next;
        curr->next = new_node;
    }
}

t_obj_data  convert_lists_to_arrays(t_v_node *v_list, int v_count, t_f_node *f_list, int f_count) {
    t_obj_data      data;
    t_v_node        *curr_v;
    t_v_node        *next_v;
    t_f_node        *curr_f;
    t_f_node        *next_f;
    int             i;
    
    data.v_count = v_count;
    data.f_count = f_count;

    data.vertices = (t_vec3 *)malloc(sizeof(t_vec3) * v_count);
    data.faces = (t_face *)malloc(sizeof(t_face) * f_count);

    if (!data.vertices || !data.faces) {
        printf("Error: Malloc failed during array conversion.\n");
    }

    curr_v = v_list;
    i = 0;
    while (curr_v != NULL) {
        data.vertices[i] = curr_v->vertex;
        next_v = curr_v->next;
        free(curr_v);
        curr_v = next_v;
        i++;
    }

    curr_f = f_list;
    i = 0;
    while (curr_f != NULL) {
        data.faces[i] = curr_f->face;
        next_f = curr_f->next;
        free(curr_f);
        curr_f = next_f;
        i++;
    }

    return data;
}

t_material parse_mtl(const char *filename)
{
    FILE *file = fopen(filename, "r");
    t_material mat = {
        .ka = {0.0f, 0.0f, 0.0f},
        .kd = {0.8f, 0.8f, 0.8f},
        .ks = {0.8f, 0.8f, 0.8f},
        .ns = 0.0f,
        .d = 1.0f,
        .illum = 2,
        .mtl_filename = NULL
    };
    char line[256];

    if (!file) return mat;

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "Ka ", 3) == 0)
            sscanf(line, "Ka %f %f %f", &mat.ka[0], &mat.ka[1], &mat.ka[2]);
        else if (strncmp(line, "Kd ", 3) == 0)
            sscanf(line, "Kd %f %f %f", &mat.kd[0], &mat.kd[1], &mat.kd[2]);
        else if (strncmp(line, "Ks ", 3) == 0)
            sscanf(line, "Ks %f %f %f", &mat.ks[0], &mat.ks[1], &mat.ks[2]);
        else if (strncmp(line, "Ns ", 3) == 0)
            sscanf(line, "Ns %f", &mat.ns);
        else if (strncmp(line, "d ", 2) == 0)
            sscanf(line, "d %f", &mat.d);
        else if (strncmp(line, "illum ", 6) == 0)
            sscanf(line, "illum %d", &mat.illum);
        else if (strncmp(line, "mtllib ", 8) == 0)
            sscanf(line, "mtllib %s", mat.mtl_filename);
    }

    fclose(file);
    return mat;
}

t_obj_data  parse_obj(const char *filename) {

    char        line[256];
    t_v_node    *v_list = NULL;
    t_f_node    *f_list = NULL;
    int         v_count = 0;
    int         f_count = 0;

    t_obj_data empty_data = {NULL, 0, NULL, 0};
    FILE *file = fopen(filename, "r");
    if (!file) return empty_data;

    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "v ", 2) == 0) {
            t_vec3 v;
            sscanf(line, "v %f %f %f", &v.x, &v.y, &v.z);
            add_vertex(&v_list, v);
            v_count++;
        }
        else if (strncmp(line, "f ", 2) == 0) {
            int v1, v2, v3, v4;
            int matches = sscanf(line, "f %d %d %d %d", &v1, &v2, &v3, &v4);
            
            if (matches == 3) {
                t_face f = {{v1, v2, v3}};
                add_face(&f_list, f);
                f_count++;
            } 
            else if (matches == 4) {
                t_face f1 = {{v1, v2, v3}};
                t_face f2 = {{v1, v3, v4}};
                add_face(&f_list, f1);
                add_face(&f_list, f2);
                f_count += 2;
            }
        }
        else if (strncmp(line, "mtllib ", 8) == 0){
            sscanf(line, "mtllib %s", empty_data.mtl_filename);
        }
    }
    fclose(file);
    
    printf("Parsing Complete: %d Vertices, %d Triangle Faces\n", v_count, f_count);

    return convert_lists_to_arrays(v_list, v_count, f_list, f_count);
}
