R"(
    #version 420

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
    in vec3 Vec;
    in vec4 ProjTexCoord;

    uniform Light light[1];
    uniform Material material;
    uniform mat4 V;         // View transform matrix

    layout(binding=0) uniform samplerCube CubeMapTex;
    layout(binding=1) uniform sampler2D PortalTex;

    layout(location=0) out vec4 FragColor;

    void main()
    {
        // grabs the color this pixel at this texture coord
        vec3 color = vec3(texture(CubeMapTex, normalize(Vec)));

        // Gamma correction
        color = pow(color, vec3(1.0f / 2.2f));

        vec4 shadeColor = vec4(color, 1.0f);

        // check if its insdie the projection beam
        if (ProjTexCoord.w > 0.0f &&
            ProjTexCoord.x > 0.0f && ProjTexCoord.x < ProjTexCoord.w &&
            ProjTexCoord.y > 0.0f && ProjTexCoord.y < ProjTexCoord.w)
        {
            // just so idn hard code the alpha and it also gets rid of the border bg :p
            vec4 portalSample = textureProj(PortalTex, ProjTexCoord);   // grab the color of the projection at this texture coord(ProjTexCoord)
            FragColor = mix(shadeColor, portalSample, portalSample.a);
        }

        else
        {
            FragColor = shadeColor;
        }
    }
)"