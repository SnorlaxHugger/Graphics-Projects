R"(
    #version 330 core

    // This is the simplest fragment shader: it takes the interpolated light
    // intensity from the vertex shader and outputs it as the fragment color.

    in vec3 LightIntensity;
    layout(location=0) out vec4 FragColor;
    void main() {
        FragColor = vec4(LightIntensity, 1.0f);
    }
)"