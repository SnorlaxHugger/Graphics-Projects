R"(
    #version 420

    // This fragment shader implements the second (lightning) pass for deferred 
    // shading that applies lighting calculations using the stored surface data

    layout(location=0) out vec4 FragColor;

    // G Buffer texture
    layout(binding=0) uniform sampler2D gPosition;
    layout(binding=1) uniform sampler2D gNormal;
    layout(binding=2) uniform sampler2D gTexture;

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

    uniform Material material;
    uniform Light light[1];
    uniform mat4 V;         // View transform matrix
    
    uniform int Option = 1;

    // Blinn-Phong shading function for deferred shading with 
    // additional check to handle background pixels with zero normals
    vec3 blinnPhong(vec3 position, vec3 normal, Light light, Material material, mat4 view)
    {
        vec3 color = vec3(0.0f);

        if (any(notEqual(normal, vec3(0.0f, 0.0f, 0.0f))))
        {
            // Ambient 
            light.La = vec3(0.1f);
            vec3 ambient = light.La * material.Ka;


            // Diffuse (using Lambert Cosine Law)
            // Transform light position to view space, since it was in world
            vec3 lightPosInView = (view * vec4(light.position, 1.0)).xyz;

            // Calculate light direction vector
            vec3 LightDirection = normalize(lightPosInView - position);

            if (any(notEqual(LightDirection, vec3(0.0f, 0.0f, 0.0f))))
            {
                 // Calculate the dot product of N & L to get cosO, angle between surface normal and light
                float NdotL = dot(normal, LightDirection);
    
                // Clamp to [0, 1] range, the smaller the reflective angle, the more light it gets
                NdotL = max(0.0, NdotL);

                // Apply Lambert's Law
                //     Diffuse = Kd * i * (N · LightDirection)
                // Where: i/Ld = Diffuse light intensity
                //          Kd = material diffuse reflection coefficient
                vec3 diffuse   = material.Kd * light.Ld * NdotL;



                // Specular (using Blinn-Phong method)
                vec3 specular = vec3(0.0);

                // we only calculate if NdotL exist(more then 0)
                if(NdotL > 0)
                {
                    // formula: L+V / ||L+V||
                    vec3 ViewDirection = normalize(-position); // also know as V(direction from the surface toward your eye)

                    vec3 H = normalize(LightDirection + ViewDirection);

                    // Halfway vector
                    float NdotH = max(0.0, dot(normal,H));
                    specular = material.Ks * light.Ls * pow(NdotH, material.shininess);
                }

                color = ambient + diffuse + specular;
            }
        }
        return color;
    }

    void main() 
    {
        // Retrieve position and normal information from textures
        vec3 position = vec3(texelFetch(gPosition, ivec2(gl_FragCoord), 0));
        vec3 normal = vec3(texelFetch(gNormal, ivec2(gl_FragCoord), 0));

        FragColor = vec4(blinnPhong(position, normal, light[0], material, V), 1.0f);
    }
)"