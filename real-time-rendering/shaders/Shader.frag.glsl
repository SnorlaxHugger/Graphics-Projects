//R"(
//#version 330 core
//
//uniform vec2 iResolution;   // Viewport resolution (in pixels)
//
//layout(location=0) out vec4 FragColor;
//
//vec4 checkerboardTexture(vec2 uv, int size)
//{
//    uv = uv * size;
//    float color = mod(floor(uv.x) + floor(uv.y), 2.0f) / 5.0f; // x+y even:black  odd:white
//    return vec4(color, color, color, 1.0f);
//}
//
//void main()
//{
//    FragColor = checkerboardTexture(gl_FragCoord.xy / iResolution.xy, 10);
//}
//)"

/*!*****************************************************************************
\file Shader.frag.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/15/2026
\par Course: Course code (CSD2151)
\par Assignment: Assignment 2 (Ray Casting)
\brief
 Fragment shader for full-screen rendering.
*******************************************************************************/

R"(
#version 330 core

uniform vec2 iResolution;   // Viewport resolution (in pixels)
uniform float iTime;        // Shader playback time (in seconds) [Makes it move right]
uniform vec2 Cursor;        // For mouse pos
uniform int Tab;

layout(location=0) out vec4 FragColor;

vec4 MovingCheckerboardTexture(vec2 uv, int size)
{
    // uv moves with the time
    uv = uv * size + iTime;
    float color = mod(floor(uv.x) + floor(uv.y), 2.0f) / 5.0f; // x+y even:black  odd:white
    return vec4(color, color, color, 1.0f);
}

vec4 DynamicColorChange()
{
    // RGB changes overtime like a sin wave. And we make them different so it will be on different point of the wave
    float r = 0.5 + 0.5 * sin(iTime);
    float g = 0.5 + 0.5 * sin(iTime + 5);
    float b = 0.5 + 0.5 * sin(iTime + 10);
    return vec4(r, g, b, 1.0f);
}

vec4 MousePosHighlight(vec2 fragCoord, vec2 uv, int size)
{
    // Make Checkerboard
    uv = uv * size;
    float color = mod(floor(uv.x) + floor(uv.y), 2.0f) / 5.0f; // x+y even:black  odd:white

    // Distance from cursor
    float dist = distance(fragCoord, Cursor);
    
    // First make the intensity of white we want depending on the cursor distance 
    float innerGlow = exp(-dist * 0.05);        // Bright center
    float outerGlow = exp(-dist * 0.025);       // Softer outer glow
    
    // Blend them together
    float totalGlow = innerGlow * 0.8 + outerGlow * 0.5;
    totalGlow = clamp(totalGlow, 0.0, 1.0);
    
    // Blend them all together
    // Checkerboard RGB color will depend on how close it is to the cursor. If its far, totalGlow no affect
    vec3 finalColor = mix(vec3(color), vec3(1.0), totalGlow);
    return vec4(finalColor, 1.0);
}

// function to track distacne of cursor is to button
bool isInCircle(vec2 point, vec2 center, float radius)
{
    return distance(point, center) < radius;
}

void main()
{
    // pos and size of button
    float tabRadius = 12.5;
    float tabY = 25.0;
    vec2 tab0Center = vec2(iResolution.x /2 - 50.0, tabY);
    vec2 tab1Center = vec2(iResolution.x /2, tabY);
    vec2 tab2Center = vec2(iResolution.x /2 + 50.0, tabY);

    if (isInCircle(gl_FragCoord.xy, tab0Center, tabRadius))
    {
        // Gray circle, white if active
        FragColor = vec4(Tab == 0 ? 1.0 : 0.5);
    }
    else if (isInCircle(gl_FragCoord.xy, tab1Center, tabRadius))
    {
        FragColor = vec4(Tab == 1 ? 1.0 : 0.5);
    }

    else if (isInCircle(gl_FragCoord.xy, tab2Center, tabRadius))
    {
        FragColor = vec4(Tab == 2 ? 1.0 : 0.5);
    }

    else if(Tab == 0)
    {
       FragColor = MovingCheckerboardTexture(gl_FragCoord.xy / iResolution.xy, 10);
    }

    else if(Tab == 1)
    {
        FragColor = DynamicColorChange();
    }

    else //Tab == 2
    {
        FragColor = MousePosHighlight(gl_FragCoord.xy, gl_FragCoord.xy / iResolution.xy, 10);
    }
}
)"