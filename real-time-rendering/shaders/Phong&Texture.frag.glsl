R"(
    #version 420

    // This is a shader that combines Blinn-Phong shading with texture mapping.
    // It supports two textures and allows switching between them using a uniform
    // variable. The shader calculates the final color by multiplying 
    // the Blinn-Phong shading result with the sampled texture color.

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

    in vec3 Position;
    in vec3 Normal;
    in vec2 TexCoord;
        
    layout(location=0) out vec4 FragColor;

    // Parameters
    uniform int Binding = 0;    // 0 for Texture0, 1 for Texture1

    layout(binding=0) uniform sampler2D Texture0;
    layout(binding=1) uniform sampler2D Texture1;

    uniform Light light[1];
    uniform Material material;
    uniform mat4 V;             // View transform matrix

    vec3 blinnPhong(vec3 position, vec3 normal, Light light, Material material, mat4 view) 
    {
        // Ambient
        light.La = vec3(0.5f);
        vec3 ambient = light.La * material.Ka;

        //Diffuse(its about the angle its being shined at)
        vec3 LightPosInView = (view * vec4(light.position, 1.0)).xyz;  // world to cam coords
        vec3 LightDirection = normalize(LightPosInView - position);    // direction of light 2 obj
        float NdotL = dot(normal, LightDirection);                     // 90 degree up
        NdotL = max(0.0, NdotL);                                       // 1 = 90 degree(so no shadow)
        vec3 diffuse   = material.Kd * light.Ld * NdotL;

        //Specular(only if duffse is not 0)
        vec3 specular = vec3(0.0);
        if(NdotL > 0)
        {
            // formula: L+V / ||L+V||
            vec3 ViewDirection = normalize(-position); // also know as V

            vec3 H = normalize(LightDirection + ViewDirection);

            float NdotH = max(0.0, dot(normal,H));
            specular = material.Ks * light.Ls * pow(NdotH, material.shininess);
        }

        return ambient + diffuse + specular;
    }

    void main() 
    {
        vec3 texColor = vec3(0.0f);

        // if its the first pass, colour the cow with its actual cow texture while rendering it into the FBO.
        if (Binding==0)
            texColor = vec3(texture(Texture0, TexCoord));
        // if its 2nd pass, read the finish cow photo(from pass 0) and stick it onto the cube.
        else if (Binding==1)
            texColor = vec3(texture(Texture1, TexCoord));

        // calculate the brightness 
        vec3 shadeColor = blinnPhong(Position, normalize(Normal), light[0], material, V);

        // multiply brightness color with texture color.
        FragColor = vec4(shadeColor*texColor, 1.0f);
    }
)"