R"(
    #version 330 core

    struct Light 
    {
        vec3 position;      // Position of the light source in the world space
        vec3 La;            // Ambient light intensity
        vec3 Ld;            // Diffuse light intensity
        vec3 Ls;            // Specular light intensity
    };

    struct Material 
    {
        vec3 Ka;            // Ambient reflectivity
        vec3 Kd;            // Diffuse reflectivity
        vec3 Ks;            // Specular reflectivity
        float shininess;    // Specular shininess factor
    };

    layout(location=0) in vec3 VertexPosition;
    layout(location=1) in vec3 VertexNormal;

    out vec3 LightIntensity;

    uniform Light light[1];
    uniform Material material;
    uniform mat4 M;         // Model transform matrix
    uniform mat4 V;         // View transform matrix
    uniform mat4 P;         // Projection transform matrix

    vec3 phong(vec3 position, vec3 n) 
    {
        // Illumination = Emission + Ambient + Diffuse + Specular, dont need to do emmision unless its a light soucse 
        // Ambient
        vec3 ambient = light[0].La * material.Ka;


        // Diffuse
        // Transform light position to view space, since it was in world
        vec3 lightPosInView = (V * vec4(light[0].position, 1.0)).xyz;

        // Calculate light direction vector
        vec3 LightDirection = normalize(lightPosInView - position);

        // Calculate the dot product of N & L to get cosθ, angle between surface normal and light
        float NdotL = dot(n, LightDirection);
    
        // Clamp to [0, 1] range, the smaller the reflective angle, the more light it gets
        NdotL = max(0.0, NdotL);

        // Apply Lambert's Law
        //     Diffuse = Kd * i * (N · LightDirection)
        // Where: i/Ld = Diffuse light intensity
        //          Kd = material diffuse reflection coefficient
        vec3 diffuse   = material.Kd * light[0].Ld * NdotL;



        // Specular
        vec3 specular = vec3(0.0);

        // we only calculate if NdotL exist(more then 0)
        if(NdotL > 0)
        {
            // formula: L+V / ||L+V||
            vec3 ViewDirection = normalize(-position); // also know as V

            vec3 H = normalize(LightDirection + ViewDirection);

            float NdotH = max(0.0, dot(n,H));
            specular = material.Ks * light[0].Ls * pow(NdotH, material.shininess);
        }

        return ambient + diffuse + specular;

    }

    void main() 
    {
        // Get the vertex position and normal in the view space
        mat4 MV = V * M;    // Model-View transform matrix
        mat3 N = mat3(transpose(inverse(MV)));  // Normal transform matrix

        vec3 VertexNormalInView = normalize(N * VertexNormal);
        vec3 VertexPositionInView = (MV * vec4(VertexPosition, 1.0f)).xyz;

        // Get the light intensity for the vertex using an illumination model
        LightIntensity = phong(VertexPositionInView, VertexNormalInView);

        // Transform the vertex to the clipping space
        gl_Position = P * MV * vec4(VertexPosition, 1.0f);
    }
)"