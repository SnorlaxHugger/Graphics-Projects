R"(
    #version 330 core

    struct Light 
    {
        vec3 position;      // Position of the light source in the world space
    
        vec3 L;             // Light intensity (for PBR)

        vec3 La;            // Ambient light intensity (for Phong)
        vec3 Ld;            // Diffuse light intensity (for Phong)
        vec3 Ls;            // Specular light intensity (for Phong)
    };

    struct Material 
    {
        // For PBR
        float rough;        // Roughness
        float metal;        // Metallic (1.0f) or dielectric (0.0f)
        vec3 color;         // Diffuse color for metal

        // For Phong
        vec3 Ka;            // Ambient reflectivity
        vec3 Kd;            // Diffuse reflectivity
        vec3 Ks;            // Specular reflectivity
        float shininess;    // Specular shininess factor
    };
    
    in vec3 Position;
    in vec3 Normal;
    in vec2 TexCoord;

    uniform Light light[1];
    uniform Material material;
    uniform mat4 V;         // View transform matrix

    layout(location=0) out vec4 FragColor;

    const float PI = 3.14159265358979323846;

    //
    // The Microgeometry Normal Distribution Function, based on GGX/Trowbrodge-Reitz, 
    // that describes the relative concentration of microfacet normals 
    // in the direction H. It has an effect on the size and shape 
    // of the specular highlight.
    //
    // Parameter is cosine of the angle between the normal and H which is the halfway vector of 
    // both the light direction and the view direction
    //
    float ggxDistribution(float nDotH) 
    {
        float alpha2 = material.rough * material.rough * material.rough * material.rough;
        float d = (nDotH * nDotH) * (alpha2 - 1.0f) + 1.0f;
        return alpha2 / (PI * d * d);
    }

    //
    // The Smith Masking-Shadowing Function describes the probability that microfacets with 
    // a given normal are visible from both the light direction and the view direction.
    //
    // Parameter is cosine of the angle between the normal vector and the view direction.
    //
    float geomSmith(float nDotL) 
    {
        float k = (material.rough + 1.0f) * (material.rough + 1.0f) / 8.0f;
        float denom = nDotL * (1.0f - k) + k;
        return 1.0f / denom;
    }

    //
    // Schlick approximation for Fresnel reflection that defines the probability of light
    // reflected from an optically flat surface.
    //
    // Parameter is cosine of the angle between the light direction vector and 
    // the halfway vector of both the light direction and the view direction
    //
    vec3 schlickFresnel(float lDotH) 
    {
        vec3 f0 = vec3(0.04f); // Dielectrics
        if (material.metal == 1.0f)
            f0 = material.color;
        return f0 + (1.0f - f0) * pow(1.0f - lDotH, 5);
    }

    //
    // Bidirectional Reflectance Distribution Function.
    // This is the common way to model reflectance based on microfacet theory. 
    // This theory was developed to describe reflection from general, non-optically flat surfaces. 
    // It models the surface as consisting of small facets that are optically flat (mirrors) and 
    // are oriented in various directions. Only those that are oriented correctly to reflect toward 
    // the viewer can contribute.
    //
    // Parameters are the position of a fragment and the surface normal in the view space.
    //
    vec3 microfacetModel(vec3 position, vec3 n) 
    {  
        vec3 diffuseBrdf = material.color;

        vec3 lightI = light[0].L;
        vec3 lightPositionInView = (V * vec4(light[0].position, 1.0f)).xyz;

        vec3 l = lightPositionInView - position;
        float dist = length(l);
        l = normalize(l);
        lightI *= 100 / (dist * dist); // Intensity is normalized, so scale up by 100 first

        vec3 v = normalize(-position);
        vec3 h = normalize(v + l);
        float nDotH = dot(n, h);
        float lDotH = dot(l, h);
        float nDotL = max(dot(n, l), 0.0f);
        float nDotV = dot(n, v);
        vec3 specBrdf = 0.25f * ggxDistribution(nDotH) * schlickFresnel(lDotH) * 
                          geomSmith(nDotL) * geomSmith(nDotV);

        return (diffuseBrdf + PI * specBrdf) * lightI * nDotL;
    }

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

    void main() 
    {
        vec3 shade = microfacetModel(Position, normalize(Normal));

        vec3 tex = checkerboardTexture(TexCoord, 10.0f).rgb;

        vec3 color = mix(shade, tex, 0.1f);

        // Gamma correction 
        color = pow(color, vec3(1.0f/2.2f));

        FragColor = vec4(color, 1.0f);
    }
)"