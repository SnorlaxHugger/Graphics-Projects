/*!*****************************************************************************
\file RayCasting.comp.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/15/2026
\par Course: CSD2151
\par Assignment: Assignment 2 (Ray Casting)
\brief  Compute shader that creates a first-person 3D view from a 2D map. For each
        vertical column of the screen, it shoots a ray from the player's position
        and walks forward in small steps until hitting a wall. It calculates how far
        the wall is, which part of the wall was hit, and what type of wall it is.
        These results are passed to the fragment shader to draw walls that appear
        taller when close and shorter when far away, creating a 3D perspective effect.
*******************************************************************************/

R"(
    #version 430 core

    layout(local_size_x = 1, local_size_y = 1) in;

    layout(std430, binding = 0) buffer RayDistances {
        float distances[];
    };

    layout(std430, binding = 1) buffer RayTextureCoordinates {
        float coordinates[];
    };

    layout(std430, binding = 2) buffer RayTextureIds {
        int ids[];
    };

    layout(std430, binding = 3) buffer WorldMap {
        int map[];
    };

    uniform vec2 playerPos;
    uniform vec2 playerDir;
    uniform int mapWidth;
    uniform int mapHeight;
    uniform int numRays;

    void main() 
    {
        uint rayIndex = gl_GlobalInvocationID.x;

        // Calculate ray direction based on ray index
        float x = (rayIndex * 2.0f - numRays) / numRays;
        vec2 target = playerDir + vec2(-playerDir.y, playerDir.x) * x;
        vec2 rayDir = normalize(target);
        vec2 rayPos = playerPos;
    
        float distance = 0.0f;
        int id = 0;     // Wall/texture id
        const float maxDistance = 20.0f;
        const float stepSize = 0.001f;
    
        // DDA-like algorithm
        while (true) 
        {
            // Step along the ray; increment distance
            rayPos += rayDir * stepSize;
            distance += stepSize;
        
            // Map coordinates
            int mapX = int(floor(rayPos.x));
            int mapY = int(floor(rayPos.y));
        
            // Check for out of bounds
            if (mapX < 0 || mapX >= mapWidth || mapY < 0 
                || mapY >= mapHeight || distance >= maxDistance) 
            {
                distance = maxDistance;
                break;
            }
        
            if (map[mapY * mapWidth + mapX] != 0) // Hit a wall
            {
                id = map[mapY * mapWidth + mapX];
                break;
            }
        }
    
        // Fix fish-eye effect
        distances[rayIndex] = distance * dot(playerDir, rayDir);

        // Calculate texture coordinates
        coordinates[rayIndex] = clamp(fract(rayPos.x + rayPos.y), 0.0f, 0.9999f);

        // Set texture id
        ids[rayIndex] = id;
    }
)"