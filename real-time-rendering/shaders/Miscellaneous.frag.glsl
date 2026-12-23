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
        // 1. Ambient
        light.La = vec3(0.1f);
        vec3 ambient = light.La * material.Ka;


        // 2. Diffuse (using Lambert Cosine Law)
        // Transform light position to view space, since it was in world
        vec3 lightPosInView = (view * vec4(light.position, 1.0)).xyz;

        // Calculate light direction vector
        vec3 LightDirection = lightPosInView - position;

        // Grab distacne from obj to light source
        float dist = length(LightDirection);

        // Grab the direction 
        LightDirection = normalize(LightDirection);
        
        // Adjust the color based on the distance of the light jsut like PBR does
        light.Ld *= 100.0f / (dist * dist);
        light.Ls *= 100.0f / (dist * dist);


        // Calculate the dot product of N & L to get cosO, angle between surface normal and light
        float NdotL = dot(normal, LightDirection);
    
        // Clamp to [0, 1] range, the smaller the reflective angle, the more light it gets
        NdotL = max(0.0, NdotL);

        // Apply Lambert's Law
        //     Diffuse = Kd * i * (N · LightDirection)
        // Where: i/Ld = Diffuse light intensity
        //          Kd = material diffuse reflection coefficient
        vec3 diffuse   = material.Kd * light.Ld * cartoon(NdotL);


        // 3. Specular (using Blinn-Phong method)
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

        // 4. Add them tgt
        return ambient + diffuse + specular;
    }


    // Blinn-Phong shading function with a spotlight
    vec3 blinnPhongSpot(vec3 position, vec3 normal, Light light, Material material, mat4 view)
    {
        // Ambient
        light.La = vec3(0.5f);
        vec3 ambient = light.La * material.Ka;


        // 2. Diffuse (using Lambert Cosine Law)
        // Transform light position to view space, since it was in world
        vec3 lightPosInView = (view * vec4(light.position, 1.0)).xyz;

        // Calculate light direction vector
        vec3 LightDirection = normalize(lightPosInView - position);

        // Transform spotlight direction to view space
        mat3 N = mat3(view);
        vec3 lightDirectionInView = N * light.Direction;

        // Angle between fragment and spotlight cone
        float cosAng = dot(-LightDirection, normalize(lightDirectionInView));
        float angle = acos(cosAng);

        vec3 diffuse = vec3(0.0f);
        vec3 specular = vec3(0.0f);

        // Only when shade fragments is inside the cone
        if (angle >= 0.0f && angle < light.Cutoff)
        {
            float NdotL = max(dot(normal, LightDirection), 0.0f);
            diffuse = material.Kd * light.Ld * NdotL;

            if (NdotL > 0.0f)
            {
                // formula: L+V / ||L+V||
                vec3 ViewDirection = normalize(-position); // also know as V

                vec3 H = normalize(LightDirection + ViewDirection);

                float NdotH = max(0.0, dot(normal,H));
                specular = material.Ks * light.Ls * pow(NdotH, material.shininess);
            }
        }

        return ambient + pow(cosAng, light.Exponent) * (diffuse + specular);
    }


    void main()
    {
        // 1. JUST THE FOG
        //vec3 color = blinnPhong(Position, normalize(Normal), light[0], material, V); // Just apply normal color
        //float dist = length(Position); //How far fragment is from cam

        // apply fog color to final color based on distanced, 0 for none, 1 for max amount, cant see anything but fog color xd
        //float fogFactor = clamp((dist - fog.minDist) / (fog.maxDist - fog.minDist), 0.0f, 1.0f); 
        //FragColor = mix(vec4(color, 1.0f), fog.color, fogFactor); // blend in fog and color to get final color


        // 2. For cartoon look, in diffuse, just use cartoon function where we snap the diffuse value 
        //FragColor = vec4(blinnPhongCartoon(Position, normalize(Normal), light[0], material, V), 1.0f);


        // 3. Discard Example, kill the fragment if its in the whole we made vvvs
        //vec2 fraction = fract(TexCoord * 10.0f); // Scaled up by the number of lines per polygon
        //if (all(greaterThan(fraction, vec2(0.2f, 0.2f))) && all(lessThan(fraction, vec2(0.8f, 0.8f))))
        //{
        //    discard;
        //}
        // Probably need to inverse the normal here if not gl_FrontFacing
        //FragColor = vec4(blinnPhong(Position, normalize(Normal), light[0], material, V), 1.0f);

        // 4. Spotlight, Only values inside the cone get diffuse and specular added. Else is jsut ambients value
        //FragColor = vec4(blinnPhongSpot(Position, normalize(Normal), light[0], material, V), 1.0f);



        // 5. The actually assignment
        vec3 color = vec3(0.0f);

        if (material.effect == 0.0f) // No effect
        {
            //color = blinnPhong(Position, normalize(Normal), light[0], material, V);
            vec3 shade = microfacetModel(Position, normalize(Normal));  // PBR
            shade = pow(shade, vec3(1.0f / 2.2f));                      // gamma correction
            color = shade;
        }
        
        else if (material.effect == 1.0f) // Discard
        {
            // make it 10 by 10
            vec2 tile = fract(TexCoord * 10.0f);

            //start from the center cos idk how 2 make it from the side XD
            vec2 center = tile - vec2(0.5f);
            float dist = length(center);

            // discard those from 0.0 to 0.9
            if (dist < 0.45f)  // outside the circle = discard
            {
                discard;
            }

            //Probably need to inverse the normal here if not gl_FrontFacing, bruhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhhh
            vec3 n = gl_FrontFacing ? normalize(Normal) : normalize(-Normal);
            //color = blinnPhong(Position, n, light[0], material, V);
            vec3 shade = microfacetModel(Position, n); // PBR
            shade = pow(shade, vec3(1.0f / 2.2f));     // gamma correction
            color = shade;
        }
        
        else if (material.effect == 2.0f) // Cartoon
        {
            color = blinnPhongCartoon(Position, normalize(Normal), light[0], material, V);
        }

        else if (material.effect == 3.0f) // Checkerboard texture
        {
            // Checkboard pattern
            vec2 t = floor(TexCoord * 10.0f);
            float pattern = mod(t.x + t.y, 2.0f);
            vec3 checkerColor = mix(vec3(0.0f), vec3(1.0f), pattern); 

            // Add in blinn phong to flloor
            //vec3 shade = blinnPhong(Position, normalize(Normal), light[0], material, V);
            vec3 shade = microfacetModel(Position, normalize(Normal)); // PBR
            shade = pow(shade, vec3(1.0f/2.2f));                       // gamma correction
            color = mix(shade, checkerColor, 0.5f);
        }

        // apply fog 2 EVERYTHINGGGGGGGGG
        float dist = length(Position);
        float fogFactor = clamp((dist - fog.minDist) / (fog.maxDist - fog.minDist), 0.0f, 1.0f);
        FragColor = mix(vec4(color, 1.0f), fog.color, fogFactor);
    }
)"