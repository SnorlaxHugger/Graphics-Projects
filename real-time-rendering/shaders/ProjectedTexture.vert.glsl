R"(
    #version 330 core

    // The shader transforms vertex positions and normals to view space, passes texture 
    // coordinates, and calculates projected texture coordinates for use in the fragment shader.

    layout(location=0) in vec3 VertexPosition;
    layout(location=1) in vec3 VertexNormal;
    layout(location=2) in vec2 VertexTexCoord;

    uniform mat4 M;     // Model
    uniform mat4 V;     // View
    uniform mat4 P;     // Projection

    out vec3 Position;  // Position in view space
    out vec3 Normal;    // Normal in view space
    out vec2 TexCoord;  // Texture coordinates
        
    uniform mat4 ProjectorMatrix; // Projection matrix for the projector
    out vec4 ProjTexCoord;  // Texture coordinates for the projected texture
    out vec3 Vec; 


    void main()
    {
        Vec = VertexPosition;

        // M: Model coord to world coord
        // V: world coord to view coord
        // combined both = Model-View transform matrix
        mat4 MV = V * M; 

        // Normal transform matrix(POINTS NORMAL IN THE RIGHT DIRECTION WHEN SCALED UNEVENLY)
        mat3 N = mat3(transpose(inverse(MV))); 

        // normalizes it back to length 1
        Normal = normalize(N * VertexNormal);

        // Make it into view coord(just pos since last is 1.0f)
        vec4 VertexPositionInView = MV * vec4(VertexPosition, 1.0f);
        Position = vec3(VertexPositionInView);

        // pass to frag shader
        TexCoord = VertexTexCoord;

        // Applies the projection matrix to get the final clip space position. 
        // This is what tells OpenGL where on screen to draw this vertex. 
        gl_Position = P * VertexPositionInView;

        // move it so that its relative to the projector instead of the camera(view)
        ProjTexCoord = ProjectorMatrix * M * vec4(VertexPosition, 1.0f);
    }
)"