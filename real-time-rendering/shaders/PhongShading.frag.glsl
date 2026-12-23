/*!*****************************************************************************
\file RayCasting.frag.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/27/2026
\par Course: CSD2151
\par Assignment: Assignment 4 (Blinn-Phong Shading)
\brief   Fragment shader implementing per-pixel Blinn-Phong illumination.
         Receives interpolated position and normal vectors in view space from
         the vertex shader. Computes lighting with three components:
         - Ambient: Set at 0.1 level for base illumination
         - Diffuse: Uses Lambert's Cosine Law (N·L) for surface brightness
         - Specular: Uses Blinn-Phong method with halfway vector (N·H)
         Transforms light position from world space to view space and calculates
         final color as ambient + diffuse + specular for realistic shading.
*******************************************************************************/
R"(
    #version 330 core

    // This fragment shader computes per pixel lighting using the Phong 
    // illumination model. It takes a single light source and material 
    // properties, transforms lighting into view space, and outputs ambient, 
    // diffuse, and specular contributions for realistic shaded rendering.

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

    uniform Light light[1];
    uniform Material material;
    uniform mat4 V;         // View transform matrix

    layout(location=0) out vec4 FragColor;

    vec3 phong(vec3 position, vec3 normal, Light light, Material material, mat4 view)
    {
        // Ambient (set at level 0.1)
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

    void main() 
    {
        FragColor = vec4(phong(Position, normalize(Normal), light[0], material, V), 1.0f);
    }
)"