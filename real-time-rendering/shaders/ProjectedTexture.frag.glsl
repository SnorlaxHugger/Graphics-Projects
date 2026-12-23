R"(
    #version 420

    // This is a projected texture mapping shader that combines Blinn-Phong lighting
    // with texture projection capabilities. 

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

    in vec3 Position;       // In view space
    in vec3 Normal;         // In view space
    in vec2 TexCoord;
    in vec4 ProjTexCoord;

    uniform Light light[1];
    uniform Material material;
    uniform mat4 V;         // View transform matrix

    layout(binding=1) uniform sampler2D Texture;

    layout(location=0) out vec4 FragColor;
    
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
        vec4 shadeColor = vec4(blinnPhong(Position, normalize(Normal), light[0], material, V), 1.0f);

        // 1. checks if its infront of the projector(thats why use w)
        // 2 & 3. checks if pixel falls within the left and right edges of the projected image frame. 
        // 4 & 5. checks if pixel falls within the top and bottom edges of the projected image frame.
        if (ProjTexCoord.w > 0.0f &&  
            ProjTexCoord.x > 0.0f && 
            ProjTexCoord.x < ProjTexCoord.w && 
            ProjTexCoord.y > 0.0f && 
            ProjTexCoord.y < ProjTexCoord.w)
            {
               // pixel is inside of projectors beam, put it on the object but not fully opaque
               FragColor = mix(shadeColor, textureProj(Texture, ProjTexCoord), 0.7f);
            }
            
        else
        {
            // else no projection 
            FragColor = shadeColor;
        }
    }
)"