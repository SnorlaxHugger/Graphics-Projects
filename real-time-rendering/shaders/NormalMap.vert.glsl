R"(
    #version 330 core

    // Calculates the light and view direction vectors and passes them,
    // along with texture coordinates, to the fragment shader

    // All of these are for texture mapping. 
    layout(location=0) in vec3 VertexPosition;  // 3D pos of the vertex from the mesh
    layout(location=1) in vec3 VertexNormal;    // Geometric normal of this vertex coming from the mesh
    layout(location=2) in vec2 VertexTexCoord;  // UV texture vertex is using
    layout(location=3) in vec4 VertexTangent;   // Tangent vector of this vertex, vec4 cos of the w coord

    struct Light 
    {
        vec3 position;      // Position of the light source in the world space
        vec3 La;            // Ambient light intensity
        vec3 Ld;            // Diffuse light intensity
        vec3 Ls;            // Specular light intensity
    };

    uniform Light light[1];
    uniform mat4 M;         // Model transform matrix
    uniform mat4 V;         // View transform matrix
    uniform mat4 P;         // Projection transform matrix

    out vec3 LightDirection;
    out vec3 ViewDirection;
    out vec2 TextureCoordinates;

    void main()
    {
        mat4 MV = V * M;                        // Model-View transform matrix
        mat3 N = mat3(transpose(inverse(MV)));  // Normal transform matrix

        // Transform normal and tangent to view space using normal matrix 
        vec3 norm = normalize(N * VertexNormal);
        vec3 tang = normalize(N * vec3(VertexTangent));

        // Then compute the third axis that is perpendicular to both.
        vec3 binormal = normalize(cross(norm, tang)) * VertexTangent.w;



        // Matrix for transformation to the tangent space
        mat3 toTangentSpace = mat3( tang.x, binormal.x, norm.x,
                                    tang.y, binormal.y, norm.y,
                                    tang.z, binormal.z, norm.z  );


        // Transform the vertex pos to view space
        vec3 vertexPositionInView = vec3(MV * vec4(VertexPosition, 1.0f));

        // Transform the light pos to view space
        vec3 lightPositionInView = vec3(V * vec4(light[0].position, 1.0f));

        // Calculates the vector from the surface point to the light and multiply it with 
        // toTangentSpace to bring the direction into tangent space.
        LightDirection = toTangentSpace * (lightPositionInView - vertexPositionInView);

        // Since cam(eye) is seating at (0,0,0), just inverse it to get the direction from pos to the eye
        ViewDirection = toTangentSpace * normalize(-vertexPositionInView);

        // send UV coords to frag.
        TextureCoordinates = VertexTexCoord;

        // Apply model, view, and projection matrix to vertex to land it in 
        // the correct clip space position on screen.
        gl_Position = P * MV * vec4(VertexPosition, 1.0f);
    }
)"