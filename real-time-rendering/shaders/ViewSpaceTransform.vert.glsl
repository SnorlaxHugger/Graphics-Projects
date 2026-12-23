/*!*****************************************************************************
\file RayCasting.frag.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/27/2026
\par Course: CSD2151
\par Assignment: Assignment 4 (Blinn-Phong Shading)
\brief   Vertex shader that transforms vertex positions and normals into view space.
         Applies Model-View transformation to position vertices relative to camera.
         Transforms normals using the inverse-transpose of the Model-View matrix
         to correctly handle non-uniform scaling. Passes view-space position,
         transformed normal, and texture coordinates to the fragment shader for
         per-pixel lighting calculations. Computes final clip-space position by
         applying the full Model-View-Projection (MVP) transformation.
*******************************************************************************/
R"(
    #version 330 core

    /*
       Transforms position and normal vectors into view space and passes them, 
       along with texture coordinates, to the fragment shader. 
       It uses the inverse-transpose of the normal matrix to correctly handle 
       cases involving non-uniform scaling during transformation.
    */

    layout(location=0) in vec3 VertexPosition;
    layout(location=1) in vec3 VertexNormal;
    layout(location=2) in vec2 VertexTexCoord;

    uniform mat4 M; // Model
    uniform mat4 V; // View
    uniform mat4 P; // Projection

    out vec3 Position; // Position in view space
    out vec3 Normal;   // Normal in view space
    out vec2 TexCoord; // Texture coordinates

    void main()
    {
        mat4 MV = V * M; // Model-View transform
        mat3 N = mat3(transpose(inverse(MV))); // Normal transform matrix

        Normal = normalize(N * VertexNormal);

        vec4 VertexPositionInView = MV * vec4(VertexPosition, 1.0f);

        Position = vec3(VertexPositionInView);

        TexCoord = VertexTexCoord;

        gl_Position = P * VertexPositionInView; 
    }
)"