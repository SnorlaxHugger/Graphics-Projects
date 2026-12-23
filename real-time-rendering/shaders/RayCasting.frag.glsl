/*!*****************************************************************************
\file RayCasting.frag.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/15/2026
\par Course: CSD2151
\par Assignment: Assignment 2 (Ray Casting)
\brief   Fragment shader that renders the 3D first-person view using ray casting data.
         For each pixel column, it reads wall distances and IDs from the compute shader
         to draw walls that scale with distance (closer = taller, farther = shorter).
         Walls are colored by ID type and with a checkerboard patterns and darkens as distance
         increases. The floor shows simple dark reflections where walls are visible,
         and the ceiling renders as a solid color.
*******************************************************************************/

R"(
    #version 430 core

    layout(std430, binding = 0) buffer RayDistances {
        float distances[];
    };

    layout(std430, binding = 1) buffer RayTextureCoordinates {
        float coordinates[];
    };

    layout(std430, binding = 2) buffer RayTextureIds {
        int ids[];
    };

    uniform vec2 iResolution;

    out vec4 FragColor;

    // Change color based on the ID
    vec3 getWallColor(int id, float u, float v)
    {
        vec3 baseColor;

        if (id == 1) { baseColor = vec3(0.5, 0.5, 0.5);}
        else if (id == 2) { baseColor = vec3(0.2, 0.2 , 1.0);}
        else if (id == 3) { baseColor = vec3(0.66, 0.0, 1.0);} 
        else if (id == 4) {baseColor = vec3(1.0, 0.2, 0.2);}
        else if (id == 5) {baseColor = vec3(0.2, 1.0, 0.2);}
        else {baseColor = vec3(0.7, 0.5, 0.3);}
        
        // Determine if this is a light or dark square by alternation odd and even(0 or 1). The pattern will be 4 by 6
        float checker = mod(floor(u * 4.0) + floor(v * 6.0), 2.0);
        
        // Make every other square darker
        if (checker < 0.5) {
            baseColor *= 0.75;  // Darker squares
        }

        return baseColor;
    }

    void main() 
    {  
        float dist = distances[int(gl_FragCoord.x)];    // distance to wall
        int id = ids[int(gl_FragCoord.x)];              // texture id
        float u = coordinates[int(gl_FragCoord.x)];     // u texture coordinate
    
        // Instead of making the wall always same height, we scale it base on the distance of palyer is to the wall. We have max(since we dw divide by 0))
        float wallHeight = iResolution.y / max(dist, 0.1) * 1.5;
        
        // Clamp wall height to screen height.
        wallHeight = min(wallHeight, iResolution.y);


        float wallBottom = (iResolution.y - wallHeight) / 2.0f;
        float wallTop = wallBottom + wallHeight;
    
        if (gl_FragCoord.y < wallBottom) // Floor
        {
            // Make it so that case color will just be light grey
            vec3 BaseFloorColor = vec3(0.75f, 0.75f, 0.75f);
            
            float ReflectedWall = wallBottom - gl_FragCoord.y; 
            float ReflectedPixelPos = wallBottom + ReflectedWall; 

            // Only flloor and those directly below the walls can have the reflection
            if (ReflectedPixelPos >= wallBottom && id > 0)
            {
                // How far the reflection can be 
                float maxReflectionDistance = iResolution.y * 0.3;

                //Calculaytes the reflection color depending on how far u are from the wall. Further = smaller, Closer = bigger 
                float reflectionStrength = clamp(1.0 - (ReflectedWall / maxReflectionDistance), 0.0, 0.5);
        
                // use a darker color of grey as the reflection color 
                vec3 darkReflection = vec3(0.25, 0.25, 0.25);  // Dark gray
        
                // Mix the floor light grey with the dark grey
                BaseFloorColor = mix(BaseFloorColor, darkReflection, reflectionStrength);
            }

            FragColor = vec4(BaseFloorColor, 1.0);
        } 

        else if (gl_FragCoord.y < wallTop) // Wall
        {
            // Calculate V coordinate => vertical position on wall 0 to 1. How much of the screen is being blocked by it ig? :p
            float v = (gl_FragCoord.y - wallBottom) / (wallTop - wallBottom);
            
            // Get wall color
            vec3 wallColor = getWallColor(id, u, v);

            // clamp to 0 to 1. The further u are from the wall, the smaller the value which will be multiplied with the wallColor
            float brightness = clamp(1.0f / (1.0f + dist * 0.2), 0.0f, 1.0f);
            FragColor =  vec4(wallColor * brightness, 1.0);
        }

        else // Ceiling
        {
            FragColor = vec4(0.9f, 0.9f, 0.7f, 1.0f);
        }
    }
)"