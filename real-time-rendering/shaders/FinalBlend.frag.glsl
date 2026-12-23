R"(
    #version 420

    
    layout(location=0) out vec4 FragColor;

    layout(binding=3) uniform sampler2D EdgeTexture;
    layout(binding=4) uniform sampler2D CartoonTexture;
    uniform float Alpha = 1.0f;
    uniform bool BlurEnabled = true;
    uniform bool EdgeEnabled = true;

    float Weight[5] = float[5]( 0.158435f, 0.148836f, 0.123389f, 
                                0.0902733f, 0.0582848f );

    void main()
    {
        ivec2 pix = ivec2(gl_FragCoord.xy);

        // get the edge and cartoon colour for this pixel rn
        vec4 edge = texelFetch(EdgeTexture, pix, 0);
        //vec4 cartoon = texelFetch(CartoonTexture, pix, 0);
        vec4 cartoon;

        // enable blurr here too cos 2nd render too
        if (BlurEnabled)
        {
            // apply blur to the cartoon output
            cartoon  = texelFetch(CartoonTexture, pix, 0) * Weight[0];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2(-4,0)) * Weight[4];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2(-3,0)) * Weight[3];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2(-2,0)) * Weight[2];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2(-1,0)) * Weight[1];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2( 1,0)) * Weight[1];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2( 2,0)) * Weight[2];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2( 3,0)) * Weight[3];
            cartoon += texelFetchOffset(CartoonTexture, pix, 0, ivec2( 4,0)) * Weight[4];
        }
        else
        {
            cartoon = texelFetch(CartoonTexture, pix, 0);
        }



        FragColor = mix(edge, edge * cartoon, Alpha);
    }
)"