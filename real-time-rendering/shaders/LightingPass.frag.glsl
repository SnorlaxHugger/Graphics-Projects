R"(
    #version 420

    // This fragment shader implements the second (lightning) pass for deferred 
    // shading that applies lighting calculations using the stored surface data

    layout(location=0) out vec4 FragColor;

    // 2D texture image/png
    layout(binding=3) uniform sampler2D ColorTex;

    // The normal map texture: stores fake normals as colors.(For da lil bumps)
    layout(binding=4) uniform sampler2D NormalMapTex;
   
    // G Buffer Texture
    //layout(binding=0) uniform sampler2D gPosition;
    //layout(binding=1) uniform sampler2D gNormal;
    layout(binding=0) uniform sampler2D gLight;
    layout(binding=1) uniform sampler2D gView;
    layout(binding=2) uniform sampler2D gTexCoord;
    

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

    uniform Material material;
    uniform Light light[1];
    
    uniform int Option = 1;  

    // Blinn-Phong illumination with light and view direction vectors given as parameters.
    // All vector parameters must be normalized.
    vec3 blinnPhong(vec3 color, vec3 normal, vec3 lightDir, vec3 viewDir)
    {
        vec3 ambient = light[0].La * material.Ka * color;

        float lDotN = max(dot(lightDir, normal), 0.0f);
        vec3 diffuse = color * light[0].Ld * material.Kd * lDotN;

        vec3 spec = vec3(0.0f);
        if (lDotN > 0.0f)
        {
            vec3 halfway = normalize(viewDir + lightDir);
            spec = light[0].Ls * material.Ks * 
                     pow(max(dot(halfway, normal), 0.0f), material.shininess);
        }
        return ambient + diffuse + spec;
    }

    void main() 
    {  
       vec2 uv = vec2(texelFetch(gTexCoord, ivec2(gl_FragCoord),0));
       vec3 ViewDirection = vec3(texelFetch(gView,  ivec2(gl_FragCoord), 0));
       vec3 LightDirection = vec3(texelFetch(gLight,  ivec2(gl_FragCoord), 0));

       // if the UV is not on da ogre, jsut make it bg color, which is gray.
       if (all(equal(uv, vec2(0.0, 0.0))))
       {
           FragColor = vec4(0.5);
           return;
       }
       
       if (Option == 1)
       {
           // texture is just sampling(look at the colorz/value of this pixel)
           vec3 normal = vec3(texture(NormalMapTex, uv));

           // remap x and y components from 0-1 back to -1 to 1, 
           normal.xy = 2.0f * normal.xy - 1.0f;

           vec3 color = vec3(texture(ColorTex, uv));

           // Shade the color using the Blinn-Phong illumination model
           color = blinnPhong(color, normal, normalize(LightDirection), normalize(ViewDirection));
          
           // Set with the gamma correction cos its a texture.
           FragColor = vec4(pow(color, vec3(1.0f/2.2f)), 1.0f);
       }
       
       else if (Option == 2)
       {
           FragColor = vec4(LightDirection  * 0.5 + 0.5, 1.0);
       }

       else if (Option == 3)
       {
           FragColor = vec4(ViewDirection * 0.5 + 0.5, 1.0);
       }
    }
)"