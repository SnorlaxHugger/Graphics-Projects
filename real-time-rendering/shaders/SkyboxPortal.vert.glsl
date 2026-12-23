R"(
    #version 330 core

    // Vertex shader for cube mapping that passes non-normalized mapping vector for
    // current vertex and transforms the vertex position to the clipping space.

    layout(location=0) in vec3 VertexPosition;

    uniform mat4 M; // Model transform matrix
    uniform mat4 V; // View transform matrix
    uniform mat4 P; // Projection transform matrix

    out vec3 Vec;
        
    uniform mat4 ProjectorMatrix; // Projection matrix for the projector
    out vec4 ProjTexCoord;        // Texture coordinates for the projected texture

    void main()
    {
        Vec = VertexPosition; 

        // M: moves the vertex from its own local space into the world
        // V: moves it from world space into camera space. 
        // P: squishes it from camera space into screen space.
        gl_Position = P * V * M * vec4(VertexPosition, 1.0f);

        // move it so that its relative to the projector instead of the camera(view)
        ProjTexCoord = ProjectorMatrix * M * vec4(VertexPosition, 1.0f);
    }
)"