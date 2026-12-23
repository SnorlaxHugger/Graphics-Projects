R"(
    #version 420

    // Given per-fragment reflection and refraction direction vectors (in world 
    // space), this shader samples a cubemap for each and linearly blends the 
    // two using a material reflection factor. It applies gamma correction and 
    // outputs an RGBA color

    // Material properties for reflection and refraction
    struct Material 
    {
        vec3 color;             
        float reflectionFactor; // The light reflection factor
        float eta;              // The ratio of indices of refraction
    };

    layout(binding=0) uniform samplerCube CubeMapTex;

    layout(location=0) out vec4 FragColor;

    in vec3 ReflectDir;
    in vec3 RefractDir;

    uniform Material material;

    // task 2, Implement a skybox using procedural texture checkerboardTexture and custom texturemapping vec2uv.
    vec4 checkerboardTexture(vec2 uv, float size)
    {
        // Scale UV coordinates by size (size = number of squares along each axis)
        float u = uv.x * size;
        float v = uv.y * size;

        // Which grid coord we in 
        float x = floor(u);
        float y = floor(v);
    
        // Checkerboard pattern: if (x + y) = Even -> Black, Odd -> White
        float checker = mod(x + y, 2.0);

        vec4 black = vec4(0.0, 0.0, 0.0, 1.0);
        vec4 white = vec4(1.0, 1.0, 1.0, 1.0);
    
        // depening on checker it return white or black
        return mix(black, white, checker);
    }
    
    vec2 vec2uv(vec3 v)
    {
        // Normalize view direction
        vec3 dir = normalize(v);
    
        // Front face (z = -1)
        if (dir.z < 0.0)
        {
            float t = -1.0 / dir.z;   // Ray-plane intersection
            float x = t * dir.x;      // x pos at intersection
            float y = t * dir.y;      // y pos at intersection
        
            // Check if intersection is within face bounds
            if (x >= -1.0 && x < 1.0 && y >= -1.0 && y < 1.0)
            {
                // Convert world coords to UV space
                return vec2((x + 1.0) / 2.0, (y + 1.0) / 2.0);
            }
        }
    
        // Back face (z = 1)
        if (dir.z > 0.0)
        {
            float t = 1.0 / dir.z;
            float x = t * dir.x;
            float y = t * dir.y;
        
            if (x >= -1.0 && x < 1.0 && y >= -1.0 && y < 1.0)
            {
                // Flip x for back face (looking from inside)
                return vec2((1.0 - x) / 2.0, (y + 1.0) / 2.0);
            }
        }
    
        // Left face (x = -1)
        if (dir.x < 0.0)
        {
            float t = -1.0 / dir.x;
            float z = t * dir.z;
            float y = t * dir.y;
        
            if (z >= -1.0 && z < 1.0 && y >= -1.0 && y < 1.0)
            {
                return vec2((z + 1.0) / 2.0, (y + 1.0) / 2.0);
            }
        }
    
        // Right face (x = 1)
        if (dir.x > 0.0)
        {
            float t = 1.0 / dir.x;
            float z = t * dir.z;
            float y = t * dir.y;
        
            if (z >= -1.0 && z < 1.0 && y >= -1.0 && y < 1.0)
            {
                // Flip z for right face
                return vec2((1.0 - z) / 2.0, (y + 1.0) / 2.0);
            }
        }
    
        // All else fail (hit top/bottom)
        return vec2(0.0, 0.0);
    }


    void main()
    {
        // Calculate where reflection and refraction ray hits the skybox
        vec2 reflectUV = vec2uv(ReflectDir);
        vec2 refractUV = vec2uv(RefractDir);

        // Chckpoint pattern
        vec3 reflectColor = checkerboardTexture(reflectUV, 10.0).rgb;
        vec3 refractColor = checkerboardTexture(refractUV, 10.0).rgb;

        // Access the cubemap texture(Pisa)
        //vec3 reflectColor = vec3(texture(CubeMapTex, ReflectDir));
        //vec3 refractColor = vec3(texture(CubeMapTex, RefractDir));
    
        // Blend reflection and refraction based on material| 
        // reflectionFactor = 0.0 means can see thru(refraction) 
        // reflectionFactor = 1.0 means full reflection
        vec3 color = mix(refractColor, reflectColor, material.reflectionFactor);

        // Gamma correction
        color = pow(color, vec3(1.0f/2.2f));
    
        FragColor = vec4(color, 1.0f);
    }
)"