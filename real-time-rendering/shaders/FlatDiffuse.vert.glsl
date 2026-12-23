R"(
    #version 330 core

    // This shader transforms geometry to clip space and computes per‑primitive 
    // diffuse lighting (Lambert) in view space from a single positional light, 
    // outputting a flat-shaded intensity.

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

    layout(location=0) in vec3 VertexPosition;
    layout(location=1) in vec3 VertexNormal;

    flat out vec3 LightIntensity;    // flat for flat shading

    uniform Light light[1];
    uniform Material material;
    uniform mat4 M;         // Model transform matrix
    uniform mat4 V;         // View transform matrix
    uniform mat4 P;         // Projection transform matrix

    // Calculate the light intensity using the Lambert's Cosine Law
    vec3 lambert(vec3 position, vec3 n) 
    {
        // Transform light position to view space
        // The light position is in world space, but our calculations are in view space
        vec3 lightPosInView = (V * vec4(light[0].position, 1.0)).xyz;
    
        // STEP 2: Calculate the light direction vector (L, surface to the light source)
        vec3 L = normalize(lightPosInView - position);
    
        // STEP 3: Calculate the dot product of N & L to get cosθ, angle between surface normal and light
        float NdotL = dot(n, L);
    
        // STEP 4: Clamp to [0, 1] range, the smaller the reflective angle, the more light it gets
        NdotL = max(0.0, NdotL);
    
        // STEP 5: Apply Lambert's Law
        //     Diffuse = Kd * i * (N · L)
        // Where: i/Ld = Diffuse light intensity
        //          Kd = material diffuse reflection coefficient
        vec3 diffuse   = material.Kd * light[0].Ld * NdotL;
    
        return diffuse;
    }

    void main() 
    {
        // Get the vertex position and normal in the view space
        mat4 MV = V * M;                                                     // Model-View transform matrix
        mat3 N = mat3(transpose(inverse(MV)));                               // Normal transform matrix

        vec3 VertexNormalInView = normalize(N * VertexNormal);                 
        vec3 VertexPositionInView = (MV * vec4(VertexPosition, 1.0f)).xyz;   // Normal in view space

        // Get the light intensity for the vertex using an illumination model
        LightIntensity = lambert(VertexPositionInView, VertexNormalInView);

        // Transform the vertex to the clipping space
        gl_Position = P * MV * vec4(VertexPosition, 1.0f);  // just P * VertexPositionInView
    }
)"