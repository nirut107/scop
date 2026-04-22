// เพิ่ม uniform เหล่านี้ใน Fragment Shader
uniform vec3 lightPos; 
uniform vec3 viewPos;
in vec3 FragPos;  // รับมาจาก Vertex Shader
in vec3 Normal;   // รับมาจาก Vertex Shader

void main()
{
    // 1. Ambient (แสงรอบๆ)
    vec3 ambient = 0.1 * Ka;

    // 2. Diffuse (แสงตกกระทบ)
    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    float diff = max(dot(norm, lightDir), 0.0);
    vec3 diffuse = diff * Kd;

    // 3. Specular (ความเงา - ตรงนี้แหละที่ Ns ทำงาน!)
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);  
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), Ns); // Ns คือเลขยกกำลัง
    vec3 specular = Ks * spec;

    vec3 result = ambient + diffuse + specular;
    FragColor = vec4(result, d);
}