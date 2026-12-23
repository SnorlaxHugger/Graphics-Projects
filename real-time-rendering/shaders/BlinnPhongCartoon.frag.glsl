R"(
    #version 330 core

    struct Light 
    {
        vec3 position;      // Position of the light source in the world space

        vec3 L;             // Light intensity (for PBR)

        vec3 La;            // Ambient light intensity
        vec3 Ld;            // Diffuse light intensity
        vec3 Ls;            // Specular light intensity


        // For Spotlight demo
        vec3 Direction;     // Direction of the spotlight in world space
        float Exponent;     // Angular attenuation exponent
        float Cutoff;       // Cutoff angle (between 0 and pi/2)
    };

    struct Material 
    {
        // For PBR
        float rough;        // Roughness
        float metal;        // Metallic (1.0f) or dielectric (0.0f)
        vec3 color;         // Diffuse color for metal

        vec3 Ka;            // Ambient reflectivity
        vec3 Kd;            // Diffuse reflectivity
        vec3 Ks;            // Specular reflectivity
        float shininess;    // Specular shininess factor
        float effect;       // 0 = No effect , 1 = Discard, 2 = Cartoon, 3 = Checkerboard texture
    };

    struct Fog 
    {
      float minDist;
      float maxDist;
      vec4 color;
    };

    in vec2 TexCoord;
    in vec3 Position;
    in vec3 Normal;

    uniform Light light[1];
    uniform Material material;
    uniform Fog fog;
    uniform mat4 V;     // View transform matrix

    layout(location=0) out vec4 FragColor;

   

    // Cartoon shading function
    float cartoon(float value)
    {
        int levels = 4;
        float scaleFactor = 1.0f / levels;
        return floor(value * levels) * scaleFactor;
    }

    // The default
    vec3 blinnPhong(vec3 position, vec3 normal, Light light, Material material, mat4 view)
    {
        // Ambient 
        light.La = vec3(5.0f);
        vec3 ambient = light.La * material.Ka;


        // Diffuse (using Lambert Cosine Law)
        // Transform light position to view space, since it was in world
        vec3 lightPosInView = (view * vec4(light.position, 1.0)).xyz;

        // Calculate light direction vector
        vec3 LightDirection = normalize(lightPosInView - position);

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
            vec3 ViewDirection = normalize(-position); // also know as V

            vec3 H = normalize(LightDirection + ViewDirection);

            float NdotH = max(0.0, dot(normal,H));
            specular = material.Ks * light.Ls * pow(NdotH, material.shininess);
        }

        //color = ambient + diffuse + specular
        return ambient + diffuse + specular;
    }

    // Only for cartoon mode :>
    vec3 blinnPhongCartoon(vec3 position, vec3 normal, Light light, Material material, mat4 view)
    {
        // Ambient 
        light.La = vec3(0.1f);
        vec3 ambient = light.La * material.Ka;


        // Diffuse (using Lambert Cosine Law)
        // Transform light position to view space, since it was in world
        vec3 lightPosInView = (view * vec4(light.position, 1.0)).xyz;

        // Calculate light direction vector
        vec3 LightDirection = normalize(lightPosInView - position);

        // Calculate the dot product of N & L to get cosO, angle between surface normal and light
        float NdotL = dot(normal, LightDirection);
    
        // Clamp to [0, 1] range, the smaller the reflective angle, the more light it gets
        NdotL = max(0.0, NdotL);

        // Apply Lambert's Law
        //     Diffuse = Kd * i * (N · LightDirection)
        // Where: i/Ld = Diffuse light intensity
        //          Kd = material diffuse reflection coefficient
        vec3 diffuse   = material.Kd * light.Ld * cartoon(NdotL);



        // Specular (using Blinn-Phong method)
        vec3 specular = vec3(0.0);

        // we only calculate if NdotL exist(more then 0)
        if(NdotL > 0)
        {
            // formula: L+V / ||L+V||
            vec3 ViewDirection = normalize(-position); // also know as V

            vec3 H = normalize(LightDirection + ViewDirection);

            float NdotH = max(0.0, dot(normal,H));
            specular = material.Ks * light.Ls * cartoon(pow(NdotH, material.shininess));
        }

        //color = ambient + diffuse + specular
        return ambient + diffuse + specular;
    }


    void main()
    {
        // 1.. For cartoon look, in diffuse, just use cartoon function where we snap the diffuse value 
        FragColor = vec4(blinnPhongCartoon(Position, normalize(Normal), light[0], material, V), 1.0f);    
    }
)"