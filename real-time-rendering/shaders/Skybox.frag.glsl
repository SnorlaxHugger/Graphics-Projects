R"(
    #version 420

    // Fragment shader for cube mapping with gamma correction.

    in vec3 Vec;

    // bring in the Pisa Cubemap texture
    layout(binding=0) uniform samplerCube CubeMapTex;

    // output the color ltr
    layout(location=0) out vec4 FragColor;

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
    
        // Try front face (z = -1)
        if (dir.z < 0.0)
        {
            float t = -1.0 / dir.z;   // Similar triangles: when does ray hit z=-1?
            float x = t * dir.x;      // x position at intersection
            float y = t * dir.y;      // y position at intersection
        
            // Check if intersection is within face bounds (-1, 1)
            if (x >= -1.0 && x < 1.0 && y >= -1.0 && y < 1.0)
            {
                // Convert from world space [-1, 1) to UV space [0, 1)
                // (0,0) is bottom-left, (1,1) is top-right
                return vec2((x + 1.0) / 2.0, (y + 1.0) / 2.0);
            }
        }
    
        // Try back face (z = 1)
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
    
        // Try left face (x = -1)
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
    
        // Try right face (x = 1)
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
    
        // Hit top or bottom face - return (0,0) as specified
        return vec2(0.0, 0.0);
    }

    void main() 
    {
        // Access the cube map texture
        //vec3 color = vec3(texture(CubeMapTex, normalize(Vec)));

        // Get UV coordinates from view direction
        vec2 uv = vec2uv(normalize(Vec));
    
        // Generate 10 by 10 size checkerboard 
        vec4 color = checkerboardTexture(uv, 10.0);


        // COMMENT OUT COS Gamma correction: Usually, we make such correction in the final pass of multi-pass rendering 
        //                                   process, otherwise the correction will be wrongly applied multiple times.
        // Gamma correction
        //color = pow(color, vec3(1.0f/2.2f));
        //color.rgb = pow(color.rgb, vec3(1.0 / 2.2));  // do this cos checkerboardTexture gib vec 4 alr

        FragColor = color;
    }
)"