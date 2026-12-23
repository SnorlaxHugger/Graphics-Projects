
#define _USE_MATH_DEFINES
#include <cmath>

#include "imgui.h"

#include <glbinding/gl/gl.h>
#include <glbinding/Binding.h>
using namespace gl;

#include <glu.h>                // For gluErrorString

#include <algorithm> 
#include "shader.h"
#include "object.h"
#include "student_code.h"
#include "transform.h"
#include <stdio.h>

// Forward declaration
Sphere ComputeRitterSphere(const std::vector<vec3>& pts);
Sphere ComputeLarssonSphere(const std::vector<vec3>& pts);


vec3 Hdiv(const vec4& H)
{
    return H.xyz()/H.w;
}

////////////////////////////////////////////////////////////////////////
// This macro makes it easy to sprinkle checks for OpenGL errors
// throughout your code.  Most OpenGL calls can record errors, and a
// careful programmer will check the error status *often*, perhaps as
// often as after every OpenGL call.  At the very least, once per
// refresh will tell you if something is going wrong.
#define CHECKERROR {GLenum err = glGetError(); if (err != GL_NO_ERROR) { fprintf(stderr, "OpenGL error (at line scene.cpp:%d): %s\n", __LINE__, gluErrorString(err)); exit(-1);} }
//
////////////////////////////////////////////////////////////////////////

// @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.) 
static unsigned int segmentVao;

void Setup(int programId, mat4& mtr, vec3& color)
{
    const int debugId = 5;
    
    int loc = glGetUniformLocation(programId, "objectId");
    glUniform1i(loc, debugId);
    
    loc = glGetUniformLocation(programId, "diffuse");
    glUniform3fv(loc, 1, &color[0]);
    
    loc = glGetUniformLocation(programId, "ModelTr");
    glUniformMatrix4fv(loc, 1, GL_FALSE, Pntr(mtr));
    
}

unsigned int VaoFromPoints(std::vector<vec4> Pnt, std::vector<int> Ind)
{
    CHECKERROR;
    //printf("VaoFromPoints %ld %ld\n", Pnt.size(), Ind.size());
    unsigned int vaoID;
    glGenVertexArrays(1, &vaoID);
    glBindVertexArray(vaoID);

    GLuint Pbuff;
    glGenBuffers(1, &Pbuff);
    glBindBuffer(GL_ARRAY_BUFFER, Pbuff);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float)*4*Pnt.size(),
                 &Pnt[0][0], GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    GLuint Ibuff;
    glGenBuffers(1, &Ibuff);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Ibuff);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(int)*Ind.size(),
                 &Ind[0], GL_STATIC_DRAW);

    glBindVertexArray(0);

    CHECKERROR;
    return vaoID;
}

StudentCode::StudentCode()
{
    CHECKERROR;
    
    // @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.)
    // This creates a VAO for a generic segment from (0,0,0) to (1,1,1).
    std::vector<vec4> segVerexList = {vec4(0,0,0,1), vec4(1,1,1,1)};
    std::vector<int> segIndexList = {0,1};
    segmentVao = VaoFromPoints(segVerexList, segIndexList);

    // Sphere wireframe using 3 circles, one in each plane which all object will use then resize ltr with ritter or larsson
    const float PI = 3.14159265f;
    int segments = 40;                          // smoothness of each circle

    std::vector<vec4> SpherePts;
    std::vector<int>  SphereIdx;

    // plane 0 = XY, plane 1 = XZ, plane 2 = YZ
    for (int plane = 0; plane < 3; plane++)
    {
        int base = static_cast<int>(SpherePts.size());

        // place points evenly around this circle
        for (int i = 0; i < segments; i++)
        {
            float a = 2.0f * PI * i / segments;
            float c = cos(a), s = sin(a);
            vec3 p;
            if (plane == 0) p = vec3(c, s, 0);  // flat ring
            if (plane == 1) p = vec3(c, 0, s);  // upright ring
            if (plane == 2) p = vec3(0, c, s);  // upright ring
            SpherePts.push_back(vec4(p, 1.0f));
        }

        // connect each point to the next one beside it
        for (int i = 0; i < segments; i++)
        {
            SphereIdx.push_back(base + i);
            SphereIdx.push_back(base + (i + 1) % segments);
        }
    }

    // Send away to HELL (GPU)
    SphereVao = VaoFromPoints(SpherePts, SphereIdx);
    SphereIndexCount = static_cast<int>(SphereIdx.size());
    
}

void StudentCode::SetTransforms(mat4& _vi, mat4& _pi)
{
    ViewInverse = _vi;
    ProjInverse = _pi;
}

bool StudentCode::IsStepLegal(vec3 eye, vec3& direction, float step)
{
    // The line from where I am looking to my next step.
    Segment seg(eye, eye + step * direction);

    // If that line crosses any triangle, NO step.
    for (Triangle& t : triangles)
    {
        if (Intersects(seg, t))
        {
            return false;   // you are being blocked!!!!!!! NO STEP
        }
    }

    return true;
}

void StudentCode::ObjectTriangles(std::vector<vec4>& Pnt,  // vertex array
                                  std::vector<vec3>&  Nrm, // Triangle index array
                                  std::vector<ivec3>& Tri, // Triangle index array
                                  mat4& iTr,               // instance transformation.
                                  Object* obj              // Object containing this triangle)
                                  )
{
    // @@ Multiple calls to this procedure (on per object) gives you
    // access to all the triangles in the scene.  You must store these
    // triangles in some (spatial) data structure.  Other calls will
    // cause you to traverse this structure of triangles to answer
    // various queries.

    // As a start, here is how to access the world coordinate vertices
    // of every triangle:
    for (ivec3 tri : Tri) 
    {
        vec3 P0 = (iTr*Pnt[tri[0]]).xyz();
        vec3 P1 = (iTr*Pnt[tri[1]]).xyz();
        vec3 P2 = (iTr*Pnt[tri[2]]).xyz();

        // Store the triangle that are in world space.
        triangles.push_back(Triangle(P0, P1, P2));

        // Build the axis aligned bounding box (center + half extents).
        vec3 low = glm::min(glm::min(P0, P1), P2);
        vec3 high = glm::max(glm::max(P0, P1), P2);
        Boxes.push_back(Box(0.5f*(low+high), 0.5f*(high-low)));
    }

    // One bounding box for the WHOLE object
    // Only box the ellipsoids which are tag 4
    if (obj->objectId == 4) 
    {
        std::vector<vec3> worldPts;       // For objects points 
        vec3 lo(FLT_MAX);
        vec3 hi(-FLT_MAX);
        for (vec4 p : Pnt) 
        {
            vec3 w = (iTr * p).xyz();     // this point, moved into world space
            worldPts.push_back(w);        // save the points
            lo = glm::min(lo, w);         // keep the smallest x,y,z seen
            hi = glm::max(hi, w);         // keep the largest  x,y,z seen
        }
        ObjectBoxes.push_back(Box(0.5f*(lo+hi), 0.5f*(hi-lo)));

        // Use the object points to find the objects tighest Ritter Method Sphere 
        RitterSpheres.push_back(ComputeRitterSphere(worldPts));

        // Larsson sphere for this object too
        LarssonSpheres.push_back(ComputeLarssonSphere(worldPts));
    }
}

void StudentCode::EndOfTriangles()
{
    // @@ This is called when all triangles have been passed in via
    // ObjectTriangles calls. Build your spatial data structure here.
    // @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.)
    debugSegs.push_back(new Segment(vec3(0,0,0), vec3(1,1,1)));

    // Pack every triangle's 3 edges into one VAO so all triangles can be drawn 
    // in a single glDrawElements() call.
    std::vector<vec4> pts;
    std::vector<int>  idx;
    for (Triangle& t : triangles) 
    {
        int base = static_cast<int>(pts.size());
        pts.push_back(vec4(t[0], 1.0f));
        pts.push_back(vec4(t[1], 1.0f));
        pts.push_back(vec4(t[2], 1.0f));

        idx.push_back(base+0); idx.push_back(base+1);   // edge P0 - P1
        idx.push_back(base+1); idx.push_back(base+2);   // edge P1 - P2
        idx.push_back(base+2); idx.push_back(base+0);   // edge P2 - P0
    }

    if (!pts.empty())
    {
        TriangleVao = VaoFromPoints(pts, idx);
    }

    TriangleIndexCount = static_cast<int>(idx.size());

    printf("Triangles: %ld\n", triangles.size());



    // Now we do the box VAO
    std::vector<vec4> BoxPts;
    std::vector<int>  BoxIdx;
    for (Box& b : ObjectBoxes)
    {
        vec3 c = b.center;                            // middle of the box
        vec3 e = b.extents;                           // how far it reaches out in x, y, z
        int base = static_cast<int>(BoxPts.size());   // bookmark, same trick as triangles

        // The 8 corners of the box = center + every mix of  (-e or +e) for each axis.
        BoxPts.push_back(vec4(c + vec3(-e.x, -e.y, -e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(+e.x, -e.y, -e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(+e.x, -e.y, +e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(-e.x, -e.y, +e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(-e.x, +e.y, -e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(+e.x, +e.y, -e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(+e.x, +e.y, +e.z), 1.0f)); 
        BoxPts.push_back(vec4(c + vec3(-e.x, +e.y, +e.z), 1.0f)); 

        // The 12 edges of the box
        int E[12][2] = {
            {0,1},{1,2},{2,3},{3,0},   // bottom square
            {4,5},{5,6},{6,7},{7,4},   // top square
            {0,4},{1,5},{2,6},{3,7}    // 4 line connecting bottom to top square
        };
        
        for (int k = 0; k < 12; k++) 
        {
            BoxIdx.push_back(base + E[k][0]);
            BoxIdx.push_back(base + E[k][1]);
        }
    }

    if (!BoxPts.empty())
    {
        BoxVao = VaoFromPoints(BoxPts, BoxIdx);
    }

    BoxIndexCount = static_cast<int>(BoxIdx.size());


    // Build normal for each triangle
    std::vector<vec4> NormPts;
    std::vector<int>  NormIdx;
    float len = 0.25f;                                              // spike length
    for (Triangle& t : triangles) 
    {
        vec3 center = (t[0] + t[1] + t[2]) / 3.0f;                 // find the center of triangle
        vec3 normal = normalize(cross(t[1] - t[0], t[2] - t[0]));  // straight up arrow using cross product
        vec3 tip = center + normal * len;                          // far end of the spike

        int base = static_cast<int>(NormPts.size());
        NormPts.push_back(vec4(center, 1.0f));   // spike start
        NormPts.push_back(vec4(tip, 1.0f));      // spike end
        NormIdx.push_back(base + 0);
        NormIdx.push_back(base + 1);
    }

    if (!NormPts.empty())
    {
        NormalVao = VaoFromPoints(NormPts, NormIdx);
    }

    NormalIndexCount = static_cast<int>(NormIdx.size());
}

void StudentCode::Destroy()
{
}

void StudentCode::DrawDebug(unsigned int programId)
{
    // The ray from the eye through the center pixel.
    vec3 eye = Hdiv(ViewInverse*vec4(0,0,0,1));
    vec3   T = Hdiv(ViewInverse*ProjInverse*vec4(0,0,-1,1));
    Ray ray(eye, T-eye);
    
    // @@ This is where you should debug draw the first triangle hit by the ray.
    // Find the NEAREST triangle the center ray hits.
    float bestT = FLT_MAX;    // start HUGE so the first hit is always closer
    int   bestIdx = -1;
    for (int i = 0; i < static_cast<int>(triangles.size()); i++)
    {
        float t;

        // does the laser hit this triangle?
        if (Intersects(ray, triangles[i], &t))  
        {
            // do til we have the closest one
            if (t > 0 && t < bestT)              
            {
                bestT = t;
                bestIdx = i;
            }
        }
    }

    // Draw the hit triangle 3 edges 
    if (bestIdx >= 0)
    {
        Triangle& tri = triangles[bestIdx];
        Segment e0(tri[0], tri[1]);
        Segment e1(tri[1], tri[2]);
        Segment e2(tri[2], tri[0]);
        DrawDebug(programId, &e0, vec3(1, 1, 0));
        DrawDebug(programId, &e1, vec3(1, 1, 0));
        DrawDebug(programId, &e2, vec3(1, 1, 0));
    }


    // Draw all triangle wireframes
    if (DrawDebugTris && TriangleVao) 
    {
        mat4 I = mat4(1.0f);            // Identity: points are already in world space
        vec3 yellow = vec3(1, 1, 0);
        Setup(programId, I, yellow);
        glBindVertexArray(TriangleVao);
        glDrawElements(GL_LINES, TriangleIndexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    // Draw all Boxes
    if (DrawDebugBoxes && BoxVao) 
    {
        mat4 I = mat4(1.0f);            // Identity: corners are already in world space
        vec3 yellow = vec3(1, 1, 0);
        Setup(programId, I, yellow);
        glBindVertexArray(BoxVao);
        glDrawElements(GL_LINES, BoxIndexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    // Draw all Normal spikes 
    if (drawDebugSegs && NormalVao) 
    {
        mat4 I = mat4(1.0f);           // Identity: spikes are already in world space
        vec3 yellow = vec3(1, 1, 0);
        Setup(programId, I, yellow);
        glBindVertexArray(NormalVao);
        glDrawElements(GL_LINES, NormalIndexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    // Draw for sphere
    if (DrawDebugSpheres && SphereVao) 
    {
        vec3 yellow = vec3(1, 1, 1);
        for (Sphere& s : RitterSpheres)         
        {
            vec3  center = s.center;            
            float radius = s.radius;            

            // move to the object center, then scale the circle to the smallest one for that object
            mat4 mtr = Translate(center) * Scale(radius, radius, radius);
            Setup(programId, mtr, yellow);
            glBindVertexArray(SphereVao);
            glDrawElements(GL_LINES, SphereIndexCount, GL_UNSIGNED_INT, 0);
        }
        glBindVertexArray(0);
    }

    // Draw the Larsson spheres 
    if (DrawDebugLarsson && SphereVao)
    {
        vec3 yellow = vec3(1, 1, 0);
        for (Sphere& s : LarssonSpheres)
        {
            mat4 mtr = Translate(s.center) * Scale(s.radius, s.radius, s.radius);
            Setup(programId, mtr, yellow);
            glBindVertexArray(SphereVao);
            glDrawElements(GL_LINES, SphereIndexCount, GL_UNSIGNED_INT, 0);
        }
        glBindVertexArray(0);
    }

    // @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.)
    if (drawDebugSegs   )  for (Segment*  seg : debugSegs)    DrawDebug(programId, seg);
}

// @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.)
// You have access to the following functions that return 4x4 transformations:
//    mat4 Rotate(const int axis, const float theta); // axis-0,1,2;  theta in degrees
//    mat4 Scale(const float x, const float y, const float z);
//    mat4 Scale(vec3);
//    mat4 Translate(const float x, const float y, const float z);
//    mat4 Translate(vec3);
//
// Products of these 4x4 transformations will have effect right to left
//    (That's possibly backward of what you might expect.)

void StudentCode::DrawDebug(unsigned int programId, Segment* seg, vec3 color)
{
    vec3& A = seg->point1;
    vec3& B = seg->point2;
    mat4 mtr = Translate(A)*Scale(B-A);

    Setup(programId, mtr, color);
    glBindVertexArray(segmentVao);
    glDrawElements(GL_LINES, 2, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}


void StudentCode::DrawGui()
{
    static bool popup = false;
    if (ImGui::Checkbox("Report", &popup))ImGui::OpenPopup("Report");
    
    if (ImGui::BeginPopupModal("Report", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("FPS = 165 with 100       triangles \nFPS = 165 with 1000      triangles \nFPS = 165 with 10,000    triangles \nFPS = 162 with 100,000   triangles \nFPS = 41  with 1,000,000 triangles \nFPS = 24  with 2,000,000 triangles");
        if (ImGui::Button("Close", ImVec2(60, 0)))ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }

    // @@ Example debug for Segments.  (Needs Triangles, Boxes, and Spheres.)
    ImGui::Checkbox("Draw Segments",  &drawDebugSegs);
    ImGui::Checkbox("Draw Triangles", &DrawDebugTris);  
    ImGui::Checkbox("Draw Boxes", &DrawDebugBoxes);  
    ImGui::Checkbox("Draw Ritter Spheres", &DrawDebugSpheres);
    ImGui::Checkbox("Draw Larsson Spheres", &DrawDebugLarsson);
}

void StudentCode::GenerateRayTracedImage(int width, int height, float* image, vec3& lightPos)
{

    // @@ This code colors in all pixels with a test pattern.  Replace it all with ray tracing code
    for (int i=0;  i<width; i++) {
        for (int j=0;  j<height; j++) {
            vec3 color = vec3(1,1,1); // White

            if (abs(width/2 - i) <10 || abs(height/2 - j) <10)
                color = vec3(0,0,1); // Blue center lines

            if (i<10 || i>width-10 || j<10 || j>height-10)
                color = vec3(0,0,0); // Black border

            float* pixel = image + 3*(j*width + i);
            *pixel++ = color.x;
            *pixel++ = color.y;
            *pixel++ = color.z; } }
    
    // @@ Here is a start on the ray tracing code to replace the above test pattern.
    // int N=100;  // Set small if your ray tracing code is too slow to do full screen
    // vec3 eye = Hdiv(ViewInverse*vec4(0,0,0,1));

    // // i and j are pixel coordinates, 0..750 (or whatever the screen size is).
    // for (int i=width/2-N;  i<=width/2+N; i++)
    //     for (int j=height/2-N;  j<=height/2+N; j++) {
    //         float x = ;
    //         float y = ;
    //         vec3 PixelInNDC = Hdiv(ViewInverse*ProjInverse*
    //                                vec4(2.0*(i+0.5)/width  - 1, // Pixel center x coord
    //                                     2.0*(j+0.5)/height - 1, // Pixel center y coord
    //                                     -1,                     // Front of NDC
    //                                     1));
            
    //         Ray ray(eye, T-eye); // Ray from eye through pixel
    //         // ... Trace the ray and color whatever it hits.
    //         vec3 color = ... whatever ...
    //         float* pixel = image + 3*(j*width + i);
    //         *pixel++ = color.x;
    //         *pixel++ = color.y;
    //         *pixel++ = color.z;
    //     } }

}


// helper function for Ritter Method
Sphere ComputeRitterSphere(const std::vector<vec3>& pts)
{
    // Guess a sphere using the x, y, z axis
    // Find the extreme points (min & max) along each axis: 6 points total.
    int minx = 0, maxx = 0, miny = 0, maxy = 0, minz = 0, maxz = 0;
    for (int i = 0; i < static_cast<int>(pts.size()); i++)
    {
        if (pts[i].x < pts[minx].x) minx = i;
        if (pts[i].x > pts[maxx].x) maxx = i;
        if (pts[i].y < pts[miny].y) miny = i;
        if (pts[i].y > pts[maxy].y) maxy = i;
        if (pts[i].z < pts[minz].z) minz = i;
        if (pts[i].z > pts[maxz].z) maxz = i;
    }

    // use squared distance to find which axis is the furthest 
    float dist2x = dot(pts[maxx] - pts[minx], pts[maxx] - pts[minx]);
    float dist2y = dot(pts[maxy] - pts[miny], pts[maxy] - pts[miny]);
    float dist2z = dot(pts[maxz] - pts[minz], pts[maxz] - pts[minz]);

    // Furtest axis will be our starting diameter.
    int pMin = minx, pMax = maxx;
    if (dist2y > dist2x && dist2y > dist2z) { pMin = miny; pMax = maxy; }
    if (dist2z > dist2x && dist2z > dist2y) { pMin = minz; pMax = maxz; }

    vec3  center = 0.5f * (pts[pMin] + pts[pMax]);
    float radius = 0.5f * length(pts[pMax] - pts[pMin]);

    // Check with every point, if they are not inside of the sphere, then we grow the ball to "eat" them :>
    for (vec3 p : pts) 
    {
        float d = length(p - center);          // how far is this point from the center?

        // if ture means there are points outside sphere, so need to readjust them.
        if (d > radius) 
        {                     
            float newRadius = 0.5f * (radius + d);
            float k = (newRadius - radius) / d;
            center = center + (p - center) * k;  // slide center toward p a little
            radius = newRadius;                  // and grow
        }
    }

    return Sphere(center, radius);   // return smallest tight fitting sphere yippeee

}

// helper function for Larsson Method (EPOS)
Sphere ComputeLarssonSphere(const std::vector<vec3>& pts)
{
    // Dictionary of directions: the 3 axes + diagonals. More dirs = tighter guess.
    static const vec3 dirs[] = {
        vec3(1,0,0), vec3(0,1,0), vec3(0,0,1),                    // X, Y, Z (like Ritter)
        vec3(1,1,1), vec3(1,1,-1), vec3(1,-1,1), vec3(1,-1,-1),   // corner diagonals
        vec3(1,1,0), vec3(1,-1,0), vec3(1,0,1),
        vec3(1,0,-1), vec3(0,1,1), vec3(0,1,-1)                   // edge diagonals
    };
    int numDirs = 13;

    // For each direction: find the two extreme points (min & max projection).
    // Keep whichever pair ends up FARTHEST apart.
    vec3  bestMin = pts[0], bestMax = pts[0];
    float bestDist2 = -1.0f;
    for (int k = 0; k < numDirs; k++)
    {
        vec3 dir = dirs[k];
        float minProj = FLT_MAX, maxProj = -FLT_MAX;
        vec3 minP = pts[0], maxP = pts[0];
        for (vec3 p : pts)
        {
            float proj = dot(dir, p);                 // project point onto this direction
            if (proj < minProj) { minProj = proj; minP = p; }
            if (proj > maxProj) { maxProj = proj; maxP = p; }
        }
        float d2 = dot(maxP - minP, maxP - minP);     // how far apart is THIS pair?
        if (d2 > bestDist2) { bestDist2 = d2; bestMin = minP; bestMax = maxP; }
    }

    vec3  center = 0.5f * (bestMin + bestMax);
    float radius = 0.5f * length(bestMax - bestMin);

    // Grow to include every point (exactly the same as Ritter's grow).
    for (vec3 p : pts)
    {
        float d = length(p - center);
        if (d > radius)
        {
            float newRadius = 0.5f * (radius + d);
            float k = (newRadius - radius) / d;
            center = center + (p - center) * k;
            radius = newRadius;
        }
    }

    return Sphere(center, radius);
}