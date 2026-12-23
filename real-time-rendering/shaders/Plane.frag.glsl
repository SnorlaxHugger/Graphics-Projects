R"(
    #version 330 core

    // This fragment shader applies a procedural checkerboard texture to a surface

    in vec2 TexCoord;

    layout(location=0) out vec4 FragColor;

    // This function implements a procedural texture mapping to be used to apply 
    // a checkerboard-like texture to a surface
    vec4 checkerboardTexture(vec2 uv, float size)
    {
        uv *= size;
        float color = mod(floor(uv.x) + floor(uv.y), 2.0f); // x+y even:black  odd:white
        return vec4(color, color, color, 1.0f);
    }

    void main() 
    {
        FragColor = checkerboardTexture(TexCoord.xy, 10.0f);
    }
)"