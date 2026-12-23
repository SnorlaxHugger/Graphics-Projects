R"(
    #version 420

    // This fragment shader implements normal mapping using 
    // the Blinn-Phong illumination model.

    in vec3 LightDirection;     // tangent light direction
    in vec3 ViewDirection;      // tangent view  direction
    in vec2 TextureCoordinates; // UV coords for texture sampling
    //layout(location=0) out vec4 FragColor;

    // 2D texture image/png
    //layout(binding=3) uniform sampler2D ColorTex;

    // The normal map texture: stores fake normals as colors.(For da lil bumps)
    //layout(binding=4) uniform sampler2D NormalMapTex;

    //in vec3 Pos;
    //in vec3 Norm;
    //in vec3 Tang;
    //in vec3 Binormal;
    //in vec2 TextureCoordinates;

    //G Buffer
    //layout(location=1) out vec3 gPosition;
    //layout(location=2) out vec3 gNormal;

    layout(location=3) out vec2 gTexCoord;
    layout(location=1) out vec3 gLight;
    layout(location=2) out vec3 gView;
    
    void main() 
    {
        // vert alr made it 2 tangent space, so for normal mapping we store view and light into our G Buffer.
        gView = normalize(ViewDirection);
        gLight = normalize(LightDirection);
        gTexCoord = TextureCoordinates;


        //gPosition = Pos;
        //
        //// texture is just sampling(look at the colorz/value of this pixel)
        //vec3 normal = vec3(texture(NormalMapTex, TextureCoordinates));
        //
        //// remap x and y components from 0-1 back to -1 to 1, 
        ////normal.xy = 2.0f * normal.xy - 1.0f;
        //normal = 2.0f * normal - 1.0f;
        //
        //// Convert from tangent space to view space
        //mat3 toViewSpace = mat3( Tang.x     , Tang.y   , Tang.z,
        //                         Binormal.x ,Binormal.y, Binormal.z,
        //                         Norm.x     ,Norm.y    , Norm.z  );
        //
        //gNormal = normalize(toViewSpace * normal);
        //gTexCoord = TextureCoordinates;
    }
)"