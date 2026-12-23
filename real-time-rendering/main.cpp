/*!*****************************************************************************
\file   main.cpp
\author Vadim Surov (vsurov@digipen.edu)
\author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   03/24/2026 (MM/DD/YYYY)
\par Course: CSD2151
\par Assignment: Assignment 12 (Portfolio)
\par Brief:  All nine assignments combined into a single demo project and evaluated as a whole.
\            The following elements will be in the focus of evaluation:
\            > Colorful, dynamic, and representable content of what you have done for this module.
\            > Good performance.
\            > Proportional layout with 9 mini demo windows.
\            > Automatic resizing.
\            > Selection by single clicking.
\            > Opening a copy of the window by double clicking.
\            > Appropriate console output including your name, the school name, and the instructor's name. 
\            > The selected window should also output a brief explanation and controls.
*******************************************************************************/
#include <iostream> // input/output
#include "windowmanager.h"
#include "trianglemeshes.h"

#define ANINSTANCE(x, z) { MATERIAL_OBJECT, glm::translate(glm::mat4(1.0f), {x, 0.0f, z}) }

#define INSTANCES(x)\
                            ANINSTANCE(x, -20.0f-5.0f),\
                            ANINSTANCE(x, -18.0f-5.0f),\
                            ANINSTANCE(x, -16.0f-5.0f),\
                            ANINSTANCE(x, -14.0f-5.0f),\
                            ANINSTANCE(x, -12.0f-5.0f),\
                            ANINSTANCE(x, -10.0f-5.0f),\
                            ANINSTANCE(x,  -8.0f-5.0f),\
                            ANINSTANCE(x,  -6.0f-5.0f),\
                            ANINSTANCE(x,  -4.0f-5.0f),\
                            ANINSTANCE(x,  -2.0f-5.0f),\
                            ANINSTANCE(x,   0.0f-5.0f),\
                            ANINSTANCE(x,   2.0f-5.0f),\
                            ANINSTANCE(x,   4.0f-5.0f),\
                            ANINSTANCE(x,   6.0f-5.0f),\
                            ANINSTANCE(x,   8.0f-5.0f),\
                            ANINSTANCE(x,  10.0f-5.0f),\
                            ANINSTANCE(x,  12.0f-5.0f),\
                            ANINSTANCE(x,  14.0f-5.0f),\
                            ANINSTANCE(x,  16.0f-5.0f),\
                            ANINSTANCE(x,  18.0f-5.0f),\
                            ANINSTANCE(x,  20.0f-5.0f)

#define FOG { 1.0f, 1.0f, 1.0f, 1.0f }
const int NOMARGIN = 0;      // To set no margin for a window
const int MARGIN = 2;        // Define margin size for windows 
const int GAP = 10;          // Gap between windows
const int SIZEOFGRID = 9;    // Size of grid(number of row/column)

GLuint texture0 = 0;
GLuint texture1 = 0;
GLuint texture2 = 0;
GLuint texture3 = 0;
GLuint texture4 = 0;

float edgeThreshold = 0.05f;
float Alpha = 1.0f;


namespace RayCasting
{
    // Map dimensions   
    const int MAP_WIDTH = 16;
    const int MAP_HEIGHT = 16;

    int worldMap[MAP_WIDTH][MAP_HEIGHT] = {
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,2,2,2,0,0,3,3,3,0,0,0,1},
        {1,0,0,0,2,0,0,0,0,0,0,3,0,0,0,1},
        {1,0,0,0,2,0,0,0,0,0,0,3,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,5,0,0,0,0,0,0,4,0,0,0,1},
        {1,0,0,0,5,0,0,0,0,0,0,4,0,0,0,1},
        {1,0,0,0,5,5,5,0,0,4,4,4,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
        {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1}
    };

    // Create or resize the buffers when the window size changes
    void resizeBuffers(cg::ManagedWindow* pWindow)
    {
        if (!pWindow || !pWindow->pWindow)
            return;

        // Make the window's OpenGL context current before touching GL objects.
        glfwMakeContextCurrent(pWindow->pWindow);

        // Ensure SSBO exists for ray distances; create if not
        if (pWindow->context.gluintparam[0] == 0) // Distance SSBO
            glGenBuffers(1, &pWindow->context.gluintparam[0]);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, pWindow->context.gluintparam[0]);
        glBufferData(GL_SHADER_STORAGE_BUFFER,
            static_cast<GLsizeiptr>(pWindow->width * sizeof(float)),
            nullptr, GL_DYNAMIC_DRAW);

        // Ensure SSBO exists for ray texture coordinates; create if not
        if (pWindow->context.gluintparam[1] == 0) // Texture coordinates SSBO
            glGenBuffers(1, &pWindow->context.gluintparam[1]);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, pWindow->context.gluintparam[1]);
        glBufferData(GL_SHADER_STORAGE_BUFFER,
            static_cast<GLsizeiptr>(pWindow->width * sizeof(float)),
            nullptr, GL_DYNAMIC_DRAW);

        // Ensure SSBO exists for ray texture ids; create if not
        if (pWindow->context.gluintparam[2] == 0) // Texture ids SSBO
            glGenBuffers(1, &pWindow->context.gluintparam[2]);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, pWindow->context.gluintparam[2]);
        glBufferData(GL_SHADER_STORAGE_BUFFER,
            static_cast<GLsizeiptr>(pWindow->width * sizeof(int)),
            nullptr, GL_DYNAMIC_DRAW);

        // Create SSBO for the map
        if (pWindow->context.gluintparam[3] == 0)  // Map SSBO
            glGenBuffers(1, &pWindow->context.gluintparam[3]);
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, pWindow->context.gluintparam[3]);
        glBufferData(GL_SHADER_STORAGE_BUFFER,
            MAP_WIDTH * MAP_HEIGHT * sizeof(int), worldMap, GL_STATIC_DRAW);

        // Unbind to avoid accidental state leaks
        glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
    }

    // Compute distances using ray casting
    void computeDistances(cg::ManagedWindow* pWindow)
    {
        if (!pWindow || !pWindow->pWindow)
            return;

        if (pWindow->width != pWindow->context.intparam[0])
        {
            resizeBuffers(pWindow);
            pWindow->context.intparam[0] = pWindow->width;
        }

        // Ensure the correct OpenGL context is current. Dispatching compute work requires
        // the program to be created/used on the same current context.
        glfwMakeContextCurrent(pWindow->pWindow);

        // Use the compute program (now guaranteed to be built on the current context)
        pWindow->computeShader.use();
        pWindow->computeShader.setUniform("playerPos", pWindow->context.vec2param[0]);
        pWindow->computeShader.setUniform("playerDir", pWindow->context.vec2param[1]);
        pWindow->computeShader.setUniform("mapWidth", MAP_WIDTH);
        pWindow->computeShader.setUniform("mapHeight", MAP_HEIGHT);
        pWindow->computeShader.setUniform("numRays", pWindow->width);

        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, pWindow->context.gluintparam[0]);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, pWindow->context.gluintparam[1]);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, pWindow->context.gluintparam[2]);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, pWindow->context.gluintparam[3]);

        // Dispatch compute threads (num work groups = window width; shader should use local size accordingly)
        glDispatchCompute(pWindow->width, 1, 1);

        // Ensure writes are visible to subsequent stages
        glMemoryBarrier(GL_SHADER_STORAGE_BARRIER_BIT | GL_VERTEX_ATTRIB_ARRAY_BARRIER_BIT);

        pWindow->computeShader.disuse();
    }
}


// Entry point of the application
int main(int argc, char** argv)
{
    int retcode = 0; // Return code for the application

    // Create a window manager instance
    auto& windowManager = cg::WindowManager::getInstance();

    try
    {
        // Initialize GLFW
        if (!glfwInit())
            throw std::runtime_error("Failed to initialize GLFW.");

        // Debug context setup for OpenGL if in debug mode
#ifdef _DEBUG
        glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
#endif

        // Configure OpenGL context properties
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

        GLFWwindow* pMainWindow = nullptr; // Pointer to the main window

        // Add the main window with its properties
        pMainWindow = windowManager.addWindow({
            cg::State::SHOW,        // State (SHOW, HIDE)
            nullptr,                // Parent window (nullptr for top-level window)
            DEFAULT,                // Viewport (DEFAULT, {GAP}, {WIDTH, HEIGHT}, 
            //   {GRIDELEMENT, SIZEOFGRID, GAP}, {X, Y, WIDTH, HEIGHT})
            "Shaders Framework",    // Title
            NONE,                   // Background color (NONE, BLACK, GREY, WHITE, RED, GREEN, 
            //   BLUE, {R,G,B,A})
            NONE,                   // Textures ({filename})
            NONE,                   // Compute shader
            {                       // Rendering passes
                {                       // Pass 0
                    { NOMARGIN },           // Viewport
                    NONE,                   // Background color
                    DISABLE,                // Depth test
                    { { QUAD } },           // Objects
                    NONE,                   // Cameras
                    NONE,                   // Lights
                    DEFAULT,                // Rendering target
                    {                       // Vertex and fragment shaders
                        #include "Shaders/Shader.vert.glsl"
                        ,
                        #include "Shaders/Shader.frag.glsl"  
                    }
                }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment Page:" << std::endl;
                    std::cout << "- Assignment 1  (Tabs)" << std::endl;
                    std::cout << "- Assignment 2  (Ray Casting) " << std::endl;
                    std::cout << "- Assignment 3  (Ray Tracing)" << std::endl;
                    std::cout << "- Assignment 4  (Blinn-Phong Shading)" << std::endl;
                    std::cout << "- Assignment 5  (Environment Mapping)" << std::endl;
                    std::cout << "- Assignment 8  (NightSky)" << std::endl;
                    std::cout << "- Assignment 9 (Cartoon)" << std::endl;
                    std::cout << "- Assignment 10 (Portal)" << std::endl;
                    std::cout << "- Assignment 11 (Ogres)" << std::endl;

                    std::cout << std::endl;
                    std::cout << "Shaders Framework (version "
                        << __DATE__ << " " << __TIME__ << ")";
                    std::cout << std::endl << R"(
   This framework provides a solid foundation for exploring the capabilities of
   modern real-time 2D and 3D graphics for developing interactive simulations
   and games. It harnesses the power of the graphics card and advanced shader
   technology to deliver smooth, visually immersive experiences. 
   
   Controls:
   - Resize: Drag the window edges to adjust the application size.
   - Fullscreen: Press Space to toggle between windowed and fullscreen mode.
   - Save Screenshot: Press 'P' to save a screenshot of the active window.
   - Exit: Press Esc to close the application. )";
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                // initial setup for the entire rendering process, Once at startup
                if (pass == -1)
                {
                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("Tab",0); // init TAB for fragment and vertex shader
                }
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
                cg::WindowManager::getInstance().resizeChildren(pWindow->pWindow, width, height);
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                if (key == GLFW_KEY_TAB)
                {
                    static int tab = 0;
                    tab = (tab + 1) % 3; // Make sure its either 0, 1, 2

                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("Tab", tab);

                    //std::cout << tab << std::endl;

                    return false; // No propagate
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            [](cg::ManagedWindow* pWindow, int button, int xpos, int ypos)
            {
                if (button == GLFW_MOUSE_BUTTON_LEFT)
                {
                    // Flip Y coordinate
                    int FlippedY = pWindow->height - ypos;

                    // Button size and its position
                    float tabRadius = 20.0f;
                    float tab0X = pWindow->width / 2.0f - 50.0f;
                    float tab1X = pWindow->width / 2.0f;
                    float tab2X = pWindow->width / 2.0f + 50.0f;
                    float tabY = 40.0f;

                    // Lambda that calculate cursor to the smol lil button
                    auto distance = [](float x1, float y1, float x2, float y2) { return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)); };

                    // init tab to smth not 0, 1, 2
                    int tab = 3;


                    if (distance(static_cast<float>(xpos),static_cast<float>(FlippedY), tab0X, tabY) < tabRadius)
                    {
                        tab = 0;
                    }

                    else if (distance(static_cast<float>(xpos), static_cast<float>(FlippedY), tab1X, tabY) < tabRadius)
                    {
                        tab = 1;
                    }

                    else if (distance(static_cast<float>(xpos), static_cast<float>(FlippedY), tab2X, tabY) < tabRadius)
                    {
                        tab = 2;
                    }

                    // sent infomation to shader frgament if tab is either 0, 1, 2
                    if (tab != 3)
                    {
                        pWindow->passes[0].renderShader.use();
                        pWindow->passes[0].renderShader.setUniform("Tab", tab);
                        //std::cout << tab << std::endl;
                    }

                    //std::cout << "tap " << xpos << ", " << ypos << ", " << tabY, "\n";
                }
            },

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset, double yoffset, int mods)
            {
                // Flip Y coordinate since top is 0. Make 0 be at the bottom
                int FlippedY = pWindow->height - ypos;

                pWindow->passes[0].renderShader.use();
                pWindow->passes[0].renderShader.setUniform("Cursor", glm::vec2(xpos, FlippedY));

                //std::cout << xpos << ", " << ypos << ", " << FlippedY << std::endl;
            }
            });

        // for the tab assignment
        windowManager.addWindow({
            cg::State::SHOW,        // State (SHOW, HIDE)
            pMainWindow,                // Parent window (nullptr for top-level window)
            { 0, SIZEOFGRID, GAP },                // Viewport (DEFAULT, {GAP}, {WIDTH, HEIGHT}, 
            //   {GRIDELEMENT, SIZEOFGRID, GAP}, {X, Y, WIDTH, HEIGHT})
            "Assignment 1 (Tabs)",    // Title
            NONE,                   // Background color (NONE, BLACK, GREY, WHITE, RED, GREEN, 
            //   BLUE, {R,G,B,A})
            NONE,                   // Textures ({filename})
            NONE,                   // Compute shader
            {                       // Rendering passes
                {                       // Pass 0
                    { NOMARGIN },           // Viewport
                    NONE,                   // Background color
                    DISABLE,                // Depth test
                    { { QUAD } },           // Objects
                    NONE,                   // Cameras
                    NONE,                   // Lights
                    DEFAULT,                // Rendering target
                    {                       // Vertex and fragment shaders
                        #include "Shaders/Shader.vert.glsl"
                        ,
                        #include "Shaders/Shader.frag.glsl"  
                    }
                }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 1 (Tabs)" << std::endl;
                    std::cout << "  This demo implements a tabbed interface within a single window using" << std::endl;
                    std::cout << "  custom shaders.Each tab displays different content, and users can" << std::endl;
                    std::cout << "  switch between tabs using mouse clicks or keyboard shortcuts." << std::endl;
                    std::cout << std::endl;
                    std::cout << "Controls:" << std::endl;
                    std::cout << "  - Switch Tab : Cycle thru the tab by pressing the TAB key or by clicking on the circles" << std::endl;
                    std::cout << "  - Resize : Drag the window edges to adjust the application size." << std::endl;
                    std::cout << "  - Fullscreen : Press Space to toggle between windowed and fullscreen mode." << std::endl;
                    std::cout << "  - Save Screenshot : Press 'P' to save a screenshot of the active window." << std::endl;
                    std::cout << "  - Exit : Press Esc to close the application." << std::endl;
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
        },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                // initial setup for the entire rendering process, Once at startup
                if (pass == -1)
                {

                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("Tab",0); // init TAB for fragment and vertex shader
                }
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
                cg::WindowManager::getInstance().resizeChildren(pWindow->pWindow, width, height);
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                if (key == GLFW_KEY_TAB)
                {
                    static int tab = 0;
                    tab = (tab + 1) % 3; // Make sure its either 0, 1, 2

                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("Tab", tab);

                    //std::cout << tab << std::endl;

                    return false; // No propagate
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            [](cg::ManagedWindow* pWindow, int button, int xpos, int ypos)
            {
                if (button == GLFW_MOUSE_BUTTON_LEFT)
                {
                    // Flip Y coordinate
                    int FlippedY = pWindow->height - ypos;

                    // Button size and its position
                    float tabRadius = 20.0f;
                    float tab0X = pWindow->width / 2.0f - 50.0f;
                    float tab1X = pWindow->width / 2.0f;
                    float tab2X = pWindow->width / 2.0f + 50.0f;
                    float tabY = 40.0f;

                    // Lambda that calculate cursor to the smol lil button
                    auto distance = [](float x1, float y1, float x2, float y2) { return sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)); };

                    // init tab to smth not 0, 1, 2
                    int tab = 3;


                    if (distance(static_cast<float>(xpos),static_cast<float>(FlippedY), tab0X, tabY) < tabRadius)
                    {
                        tab = 0;
                    }

                    else if (distance(static_cast<float>(xpos), static_cast<float>(FlippedY), tab1X, tabY) < tabRadius)
                    {
                        tab = 1;
                    }

                    else if (distance(static_cast<float>(xpos), static_cast<float>(FlippedY), tab2X, tabY) < tabRadius)
                    {
                        tab = 2;
                    }

                    // sent infomation to shader frgament if tab is either 0, 1, 2
                    if (tab != 3)
                    {
                        pWindow->passes[0].renderShader.use();
                        pWindow->passes[0].renderShader.setUniform("Tab", tab);
                        //std::cout << tab << std::endl;
                    }

                    //std::cout << "tap " << xpos << ", " << ypos << ", " << tabY, "\n";
                }
            },

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset, double yoffset, int mods)
            {
                // Flip Y coordinate since top is 0. Make 0 be at the bottom
                int FlippedY = pWindow->height - ypos;

                pWindow->passes[0].renderShader.use();
                pWindow->passes[0].renderShader.setUniform("Cursor", glm::vec2(xpos, FlippedY));

                //std::cout << xpos << ", " << ypos << ", " << FlippedY << std::endl;
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // Add the child window for the first tab
        if (!GLEW_ARB_compute_shader)
            std::cout << "   Compute shaders not supported!" << std::endl;
        else
        {

            //first child for ass 2
            windowManager.addWindow({
                cg::State::SHOW,            // State
                pMainWindow,                // Parent window
                { 1, SIZEOFGRID, GAP },   // Viewport
                "Assignment 2 (Ray Casting)",              // Title
                BLACK,                      // Background color
                NONE,                       // Textures
                {                           // Compute shader
                    #include "Shaders/RayCasting.comp.glsl"
                },
                {                           // Rendering passes
                    {                           // Pass 0
                        { MARGIN  },              // Viewport
                        NONE,                       // Background color
                        DISABLE,                    // Depth test
                        { { QUAD } },               // Objects
                        NONE,                       // Cameras
                        NONE,                       // Lights
                        DEFAULT,                    // Rendering target
                        {                           // Vertex and fragment shaders
                            #include "Shaders/PassThrough.vert.glsl"
                            ,
                            #include "Shaders/RayCasting.frag.glsl"
                        },
                    }
                },

                // FocusCallback - called when the window gains or loses focus
                [](cg::ManagedWindow* pWindow, int focused)
                {
                    if (focused)
                    {
                        std::cout << std::endl;
                        std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                        std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                        std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                        std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                        std::cout << std::endl;
                        std::cout << "Assignment 2 (Ray Casting)\n";
                        std::cout << "  This is an implementation of the Ray Casting method. This rendering method" << std::endl;
                        std::cout << "  serves as the foundation for many classic 'first-person shooter' - style games." << std::endl;
                        std::cout << "  The scene is defined as a 2D map, and the player's position is tracked within it." << std::endl;
                        std::cout << "  The GPU is also used to calculate distances to walls during rendering, enabling" << std::endl;
                        std::cout << "  efficient real - time visualization." << std::endl;
                        std::cout << "Controls:\n";
                        std::cout << "  - Keyboard: Use the W, A, S, and D keys to move the camera forward, left, backward, and right, respectively\n";
                        std::cout << "  - Drag the mouse left or right to rotate the camera\n";
                        std::cout << std::endl;
                        std::cout << std::endl;
                    }
                },

                // InitCallback - called for initializing shaders across
                // the entire rendering process or individual passes when required
                [](cg::ManagedWindow* pWindow, int pass)
                {
                    if (pass == -1)
                    {
                        pWindow->context.intparam[0] = 0; // Previous width
                        pWindow->context.vec2param[0] = glm::vec2{ 8.0f, 8.0f };  // Position
                        pWindow->context.vec2param[1] = glm::vec2{ 0.0f, -1.0f }; // Direction
                    }
                    RayCasting::computeDistances(pWindow);
                },

                // SizeCallback - called when the window is resized
                [](cg::ManagedWindow* pWindow, int width, int height)
                {
                    RayCasting::resizeBuffers(pWindow);
                    RayCasting::computeDistances(pWindow);
                },

                // KeyCallback - called when a key is pressed
                [](cg::ManagedWindow* pWindow, int key)
                {
                    switch (key)
                    {
                    case 'W':
                        pWindow->context.vec2param[0] += pWindow->context.vec2param[1] /
                            glm::vec2(5.0f, 5.0f);
                        RayCasting::computeDistances(pWindow);
                        return false; // Do not propagate the event

                    case 'A':
                        pWindow->context.vec2param[0] -=
                            glm::vec2(-pWindow->context.vec2param[1].y,
                            pWindow->context.vec2param[1].x) / glm::vec2(5.0f, 5.0f);
                        RayCasting::computeDistances(pWindow);
                        return false; // Do not propagate the event

                    case 'S':
                        pWindow->context.vec2param[0] -= pWindow->context.vec2param[1] /
                            glm::vec2(5.0f, 5.0f);
                        RayCasting::computeDistances(pWindow);
                        return false; // Do not propagate the event

                    case 'D':
                        pWindow->context.vec2param[0] += glm::vec2(
                            -pWindow->context.vec2param[1].y,
                            pWindow->context.vec2param[1].x) / glm::vec2(5.0f, 5.0f);
                        RayCasting::computeDistances(pWindow);
                        return false; // Do not propagate the event
                    }

                    return true; // Propagate the event by default
                },

                // MousebuttonCallback - called when a mouse button is pressed
                nullptr,

                // ScrollCallback - called when the mouse wheel is scrolled
                nullptr,

                // CursorposCallback - called when the mouse is moved
                [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset,
                        double yoffset, int mods)
                {
                    // rotate direction by +/-5 degrees based on xoffset
                    if (glm::abs(xoffset) > glm::abs(yoffset))
                    {
                        if (glm::abs(xoffset) > 1.0)
                        {
                            const float angleDeg = (xoffset < 0.0) ? -5.0f : 5.0f;
                            const float angle = glm::radians(angleDeg);
                            const float c = glm::cos(angle);
                            const float s = glm::sin(angle);
                            glm::mat2 rot = glm::mat2(c, -s, s, c);
                            pWindow->context.vec2param[1] = glm::normalize(rot *
                                pWindow->context.vec2param[1]);
                            RayCasting::computeDistances(pWindow);
                        }
                    }
                },

                // MouseclickCallback - called when a mouse button is single-clicked
                nullptr,

                // MousedoubleclickCallback - called when a mouse button is double-clicked
                [](cg::ManagedWindow* pWindow, int xpos, int ypos)
                {
                    cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
                });
        }
          
        // 2nd child window for ray tracing
        windowManager.addWindow({
            cg::State::SHOW,            // State
            pMainWindow,                // Parent window
            { 2, SIZEOFGRID, GAP },     // Viewport
            "Assignment 3 (Ray Tracing)",              // Title
            BLACK,                      // Background color
            NONE,                       // Textures 
            NONE,                       // Compute shader
            {                           // Rendering passes
                {                           // Pass 0
                    { MARGIN  },              // Viewport
                    NONE,                       // Background color
                    DISABLE,                    // Depth test
                    { { QUAD } },               // Objects
                    NONE,                       // Cameras
                    NONE,                       // Lights
                    DEFAULT,                    // Rendering target
                    {                           // Vertex and fragment shaders
                        #include "Shaders/PassThrough2.vert.glsl"
                        ,
                        #include "Shaders/RayTracing.frag.glsl"
                    },
                }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 3 (Ray Tracing)\n";
                    std::cout << "  This Demo shows how we use ray tracing to apply realistic lighting to spheres.\n";
                    std::cout << "Features: \n";
                    std::cout << "  - Sphere at the center(earth), in the middle of the NDC and doesnt move.\n";
                    std::cout << "  - Sphere that emits light that goes around the earth(sun).\n";
                    std::cout << "  - Sphere that orbits around the earth(moon). \n";
                    std::cout << "  - Sun and Moon orbit the earth at different distances and constant speeds, as well as rotate is time-based  \n";
                    std::cout << "  - Dynamic shading where the earth and moon surface lighting is based on the position of the sun(using Lambert's Cosine Law)  \n";
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                if (pass == -1)
                {
                    pWindow->context.intparam[0] = 1;
                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("iFrame", pWindow->context.intparam[0]);
                }
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {},

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                switch (key)
                {
                case '1':
                    pWindow->context.intparam[0] = 1;
                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("iFrame", pWindow->context.intparam[0]);

                    std::cout << "Lighting Mode 1: Basic diffuse + ambient\n";
                    return false; // Do not propagate the event

                case '2':
                    pWindow->context.intparam[0] = 2;
                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("iFrame", pWindow->context.intparam[0]);

                    std::cout << "Lighting Mode 2: Diffuse with distance attenuation\n";
                    return false; // Do not propagate the event
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            nullptr,

            // ScrollCallback - called when the mouse wheel is scrolled
            nullptr,

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset,
                    double yoffset, int mods)
            {
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
            });

        //third child for Shading and lighting
        windowManager.addWindow({
            cg::State::SHOW,            // State
            pMainWindow,                // Parent window
            { 3, SIZEOFGRID, GAP },     // Viewport, or {X,Y,WIDTH,HEIGHT}. 
            //               X,Y specify the lower left corner of the viewport rectangle, in pixels.
            //               WIDTH, HEIGHT specify the width and height of the viewport.
            "Assignment 4 (Blinn-Phong Shading)",     // Title
            BLACK,                      // Background color
            NONE,                       // Textures
            NONE,                       // Compute shader
            {                           // Rendering passes
                {                           // Pass 0
                    { MARGIN  },              // Viewport
                    BLACK,                      // Background color
                    ENABLE,                     // Depth test
                    DEMOOBJECTS,                // Objects
                    { DEFAULT },                // Cameras, if we put none, it would just be at {0,0,0}.
                    // Default sets default camera parameters: 
                    // Camera(
                    // glm::vec3 position = { 0.0f, 3.0f, 3.0f },
                    // float fieldOfView = 45.0f,
                    // float near = 0.5f,
                    // float far = 100.0f);
                    // Custom: { Camera({0,5,5}, 60.0f, 0.1f, 200.0f) }

            { DEFAULT },  // Lights, just like camera, default gives us
            // Light(
            // glm::vec3 position = { 0.0f, 5.0f, 0.0f },
            // std::initializer_list<glm::vec3> L =
            // {
            //     { 0.4f, 0.4f, 0.4f },  // L or La
            //     { 1.0f, 1.0f, 1.0f },  // Ld
            //     { 1.0f, 1.0f, 1.0f }   // Ls
            // })
            // Custom: { Light({10,10,10}, {{0.2,0.2,0.2}, {1,1,1}, {1,1,1}}) }

            DEFAULT,                    // Rendering target
            {                           // Vertex and fragment shaders
                // "Shaders/FlatDiffuse.vert.glsl"
                //#include "Shaders/InterpolatedDiffuse.vert.glsl" // {{ 0.0f, 3.0f, -2.5f }}
                //#include "Shaders/Gouraud.vert.glsl"
                #include "Shaders/ViewSpaceTransform.vert.glsl" // must make light and cam default
                ,
                //#include "Shaders/FlatDiffuse.frag.glsl" // for flat
                //#include "Shaders/PassThrough.frag.glsl" // for inter and gouraud
                #include "Shaders/PhongShading.frag.glsl"  // for view
            },
            }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 4 (Blinn-Phong Shading) \n";
                    std::cout << "  This demo showcases the Blinn - Phong shading technique, which produces smooth," << std::endl;
                    std::cout << "  realistic surfaces by interpolating vertex normals per pixel and applying" << std::endl;
                    std::cout << "  a lighting model that combines ambient, diffuse, and specular components." << std::endl;
                    std::cout << "  This approach creates sharp, well - defined highlights, in contrast to" << std::endl;
                    std::cout << "  the softer, blurred highlights seen with Gouraud shading." << std::endl;
                    std::cout << std::endl;
                    std::cout << "Features: " << std::endl;
                    std::cout << "  - Real-time Blinn-Phong illumination with Ambient (0.1) + Diffuse + Specular\n" << std::endl;
                    std::cout << "  - Camera CONTROLS:" << std::endl;
                    std::cout << "    > Drag Mouse        : Orbit around scene" << std::endl;
                    std::cout << "    > Scroll Wheel      : Zoom in/out\n" << std::endl;
                    std::cout << "  - Adjustable Light Source:" << std::endl;
                    std::cout << "    > SHIFT + Drag      : Orbit light around scene" << std::endl;
                    std::cout << "    > SHIFT + Scroll    : Move light closer/farther\n" << std::endl;
                    std::cout << "  - Object transformations" << std::endl;
                    std::cout << "    > Donut and Cube rotates around an arbitrary defined axis" << std::endl;
                    std::cout << "    > Teacup rotates around the y axis " << std::endl;
                    std::cout << "    > Sphere smoothly scales up and down " << std::endl;
                    std::cout << "    > All objects are positioned at an equal distance from the world space origin\n" << std::endl;
                    std::cout << "  - Light Color(Optional Features) :" << std::endl;
                    std::cout << "    > R key             : Red light" << std::endl;
                    std::cout << "    > G key             : Green light" << std::endl;
                    std::cout << "    > B key             : Blue light" << std::endl;
                    std::cout << "    > W key             : White light (default)" << std::endl;
                    std::cout << "    > UP arrow key      : Increase light intensity  " << std::endl;
                    std::cout << "    > DOWN arrow key    : Decrease light intensity  " << std::endl;
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                // -1 is only for init startup
                if (pass == -1)
                {
                    //pWindow->passes[0].renderShader.use();
                    //pWindow->passes[0].renderShader.setUniform("Tab", 0);
                    //pWindow->passes[0].renderShader.setUniform("Tab", key - '0');  // how to pass a number into shaders?

                    // All objects are positioned at an equal distance from the world‑space origin
                    // 1 = Torus, 2 = cube, 3 = sphere, 4 = teapot
                    pWindow->passes[0].objects[1].instances[0].modeltransform = glm::translate(glm::mat4(1.0f), { -3.0f, 1.0f, 0.0f });
                    pWindow->passes[0].objects[2].instances[0].modeltransform = glm::translate(glm::mat4(1.0f), { 3.0f, 1.0f, 0.0f });
                    pWindow->passes[0].objects[3].instances[0].modeltransform = glm::translate(glm::mat4(1.0f), { 0.0f, 1.0f, -3.0f });
                    pWindow->passes[0].objects[4].instances[0].modeltransform = glm::translate(glm::mat4(1.0f), { 0.0f, 1.0f, 3.0f });

                    // make sure they all can be seen
                    pWindow->passes[0].objects[1].instances[0].isVisible = true;
                    pWindow->passes[0].objects[2].instances[0].isVisible = true;
                    pWindow->passes[0].objects[3].instances[0].isVisible = true;
                    pWindow->passes[0].objects[4].instances[0].isVisible = true;
                }

                // 0 is for update every frame :D
                else if (pass == 0)
                {
                    float time = static_cast<float>(glfwGetTime()); // delta time :]
                    auto& objects = pWindow->passes[0].objects;

                    objects[1].instances[0].modeltransform = glm::rotate(glm::translate(glm::mat4(1.0f), { 3.0f, 1.0f, 0.0f }), time,
                                                             glm::normalize(glm::vec3(1.0f, 1.0f, 1.0f)));  // Arbitrary axis

                    //Cube
                    objects[2].instances[0].modeltransform = glm::rotate(glm::translate(glm::mat4(1.0f), { -3.0f, 1.0f, 0.0f }), time,
                                                             glm::normalize(glm::vec3(1.0f, 1.0f, 1.0f)));  // Arbitrary axis


                    // Sphere: Smoothly scales up and down
                    float s = static_cast<float>(0.51 + 0.5 * sin(time * 2.5)); // prevent sphere from going inside out (0.01 to 1.01), 2.5 is for the speed 
                    objects[3].instances[0].modeltransform = glm::scale(glm::translate(glm::mat4(1.0f), { 0.0f, 1.0f, 3.0f }),
                                                             glm::vec3(s));

                    // Teapot: Rotate around Y axis
                    objects[4].instances[0].modeltransform = glm::rotate(glm::translate(glm::mat4(1.0f), { 0.0f, 1.0f, -3.0f }), time,
                                                             glm::vec3(0.0f, 1.0f, 0.0f));  // World-frame Y-axis

                }

            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                auto& light = pWindow->passes[0].lights[0];
                //auto& objects = pWindow->passes[0].objects;

                switch (key)
                {
                case GLFW_KEY_R: //Red light
                    light.L[1] = glm::vec3(1.0f, 0.0f, 0.0f); // for Ld
                    light.L[2] = glm::vec3(1.0f, 0.0f, 0.0f); // for Ls
                    return false;

                case GLFW_KEY_G: // Green Light
                    light.L[1] = glm::vec3(0.0f, 1.0f, 0.0f); // for Ld
                    light.L[2] = glm::vec3(0.0f, 1.0f, 0.0f); // for Ls
                    return false;

                case GLFW_KEY_B: // Blue light
                    light.L[1] = glm::vec3(0.0f, 0.0f, 1.0f); // for Ld
                    light.L[2] = glm::vec3(0.0f, 0.0f, 1.0f); // for Ls
                    return false;

                case GLFW_KEY_W: // normal white light
                    light.L[1] = glm::vec3(1.0f, 1.0f, 1.0f); // for Ld
                    light.L[2] = glm::vec3(1.0f, 1.0f, 1.0f); // for Ls
                    return false;


                case GLFW_KEY_UP: // light intensity increase
                    light.L[1] += 0.2; // for Ld
                    light.L[2] += 0.2; // for Ls
                    return false;

                case GLFW_KEY_DOWN: // light intensity decrease
                    light.L[1] -= 0.2; // for Ld
                    light.L[2] -= 0.2; // for Ls
                    return false;
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            nullptr,

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {
                if (mods == GLFW_MOD_SHIFT)
                {
                    pWindow->passes[0].lights[0].onScroll(xoffset, yoffset, 0);
                }
                else
                {
                    pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                }
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset,
                    double yoffset, int mods)
            {
                if (mods == GLFW_MOD_SHIFT)
                {
                    pWindow->passes[0].lights[0].onCursor(xoffset, yoffset, 0);
                }
                else
                {
                    pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                }
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // fourth child for ass 5
        windowManager.addWindow({
            cg::State::SHOW,            // State
            pMainWindow,                // Parent window
            { 4, SIZEOFGRID, GAP },     // Viewport, or {X,Y,WIDTH,HEIGHT}. 
            //               X,Y specify the lower left corner of the viewport rectangle, in pixels.
            //               WIDTH, HEIGHT specify the width and height of the viewport.
            "Assignment 5 (Environment Mapping)",     // Title
            BLACK,                      // Background color
            NONE,
            //{                           // Textures
            //    {
            //        "Pisa/pisa_posx.hdr", "Pisa/pisa_negx.hdr",
            //        "Pisa/pisa_posy.hdr", "Pisa/pisa_negy.hdr",
            //        "Pisa/pisa_posz.hdr", "Pisa/pisa_negz.hdr"
            //    }
            //},                       
                                            //Plane demo: NONE
                                            // Skybox, Reflection  demo: 
                                            // {{
                                            //  "Pisa/pisa_posx.hdr", "Pisa/pisa_negx.hdr",
                                            //  "Pisa/pisa_posy.hdr", "Pisa/pisa_negy.hdr",
                                            //  "Pisa/pisa_posz.hdr", "Pisa/pisa_negz.hdr"
                                            // }}

            NONE,                       // Compute shader
            {                           // Rendering passes
                {                           // Pass 0, SKY BOX
                    { MARGIN  },              // Viewport
                    NONE,                      // Background color
                    // Plane and reflection: BLACK
                    // Reflection and last: NONE

                    ENABLE,                     // Depth test
                    { { SKYBOX } },                // Objects
                    // Plane demo: PLANE
                    // Skybox demo: SKYBOX
                    // Reflection demo: DEMOOBJECTS_ENVIRONMENTMAPPING

                    { { { 3.0f, 2.0f, 0.0f } } },               // Cameras
                    // Plane demo: DEFAULT
                    // Skybox demo: { { -4.0f, -1.0f, 0.0f }, 50.0f }
                    // Reflection demo:  { { 3.0f, 2.0f, 0.0f } }

                    NONE,                      // Lights, just like camera, default gives us
                    // Light(
                    // glm::vec3 position = { 0.0f, 5.0f, 0.0f },
                    // std::initializer_list<glm::vec3> L =
                    // {
                    //     { 0.4f, 0.4f, 0.4f },  // L or La
                    //     { 1.0f, 1.0f, 1.0f },  // Ld
                    //     { 1.0f, 1.0f, 1.0f }   // Ls
                    // })
                    // Custom: { Light({10,10,10}, {{0.2,0.2,0.2}, {1,1,1}, {1,1,1}}) }

                    DEFAULT,                    // Rendering target
                    {                           // Vertex and fragment shaders
                        //#include "Shaders/ViewSpaceTransform.vert.glsl"
                        #include "Shaders/Skybox.vert.glsl"
                        //#include "Shaders/ReflectionAndRefraction.vert.glsl"
                        ,
                        //#include "Shaders/Plane.frag.glsl"
                        #include "Shaders/Skybox.frag.glsl"
                        //#include "Shaders/ReflectionAndRefraction.frag.glsl"
                    },
                    },
                    {                               // Pass 1, Ballllllll
                        { MARGIN },                 // Viewport
                        NONE,                       // Background color
                        ENABLE,                     // Depth test
                        DEMOOBJECTS_ENVIRONMENTMAPPING,    // Objects
                        { {{ 3.0f, 2.0f, 0.0f }} }, // Cameras
                        NONE,                       // Lights
                        DEFAULT,                    // Rendering target
                        {                           // Vertex and fragment shaders
                            #include "Shaders/ReflectionAndRefraction.vert.glsl"
                            ,
                            #include "Shaders/ReflectionAndRefraction.frag.glsl"
                        }
                    }
                    },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 5 (Environment Mapping)\n";
                    std::cout << "Features: " << std::endl;
                    std::cout << " - PROCEDURAL SKYBOX:\n";
                    std::cout << "   > Custom vec2uv() mapping on 4 side faces.\n";
                    std::cout << "   > Procedural Checkerboard (Starts Black at 0,0).\n\n";
                    std::cout << " - ENVIRONMENT EFFECTS:\n";
                    std::cout << "   > Combined Reflection & Refraction.\n";
                    std::cout << "   > Linear blending based on Material Factor.\n\n";
                    std::cout << " - CONTROLS (Change Reflection & Refraction):\n";
                    std::cout << "   > TAB Key         : Cycle Objects (Sphere -> Donut -> Cube)\n";
                    std::cout << "   > CTRL + Scroll   : Adjust Reflection Factor (0.0 - 1.0)\n";
                    std::cout << "   > ALT + Scroll    : Adjust Refraction Ratio (0.1 - 1.0)\n\n";
                    std::cout << " - CAMERA (Orbit Controls):\n";
                    std::cout << "   > Left Click Drag : Orbit around the object\n";
                    std::cout << "   > Scroll Wheel     : Zoom In/Out\n";
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                    if (pass == -1)  // Initial setup
                    {
                        //task 4. 
                        pWindow->context.floatparam[0] = 1.0f;          // reflectionFactor, start at 1 
                        pWindow->context.floatparam[1] = 0.75f;         // air(0.0) to glass(1.52)

                        // for all obj in pass 1, sphere, donut and cobe
                        for (auto& object : pWindow->passes[1].objects)
                        {
                            object.instances[0].material.params["material.reflectionFactor"] = { pWindow->context.floatparam[0] };
                            object.instances[0].material.params["material.eta"] = { pWindow->context.floatparam[1] };
                        }
                    }

                    if (pass == 1)
                    {
                        //send to shader
                        pWindow->passes[1].renderShader.use();
                        pWindow->passes[1].renderShader.setUniform("material.reflectionFactor", pWindow->context.floatparam[0]);
                        pWindow->passes[1].renderShader.setUniform("material.eta", pWindow->context.floatparam[1]);
                    }
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                pWindow->passes[0].renderShader.use();

                // 2. Check for keys 1 through 4
                if (key >= GLFW_KEY_1 && key <= GLFW_KEY_4)
                {
                    // Convert the key code (e.g., GLFW_KEY_2) into the integer 2
                    int method = key - GLFW_KEY_0;

                    // 3. Update the "RenderOption" uniform in your Phong shader
                    pWindow->passes[0].renderShader.setUniform("RenderOption", method);

                    std::cout << "Switched to Rendering Method: " << method << std::endl;
                }

                //press tab to change object
                if (key == GLFW_KEY_TAB)
                {
                    // make them all invisible first
                    for (auto& object : pWindow->passes[1].objects)
                    {
                        for (auto& instance : object.instances)
                        {
                            instance.isVisible = false;
                        }
                    }

                    // Cycle to next object, 0 to 2| sphere, torus, cube
                    static int tab = 0;
                    tab = (tab + 1) % 3;

                    // Only the current object is shown
                    if (tab < pWindow->passes[1].objects.size())
                    {
                        pWindow->passes[1].objects[tab].instances[0].isVisible = true;
                    }
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            nullptr,

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {
                // hold ctrl and scroll as u please
                if (mods == GLFW_MOD_CONTROL)
                {
                    //increase/decrease reflection 
                    pWindow->context.floatparam[0] += (yoffset > 0.0 ? 0.05f : -0.05f);
                    pWindow->context.floatparam[0] = glm::clamp(pWindow->context.floatparam[0], 0.0f, 1.0f); // clamp to 0-1

                    // update all obj in pass 1, sphere, donut and cobe
                    for (auto& object : pWindow->passes[1].objects)
                    {
                        object.instances[0].material.params["material.reflectionFactor"] = { pWindow->context.floatparam[0] };
                    }

                    //std::cout << "Reflection Factor: " << pWindow->context.floatparam[0] << std::endl;
                }
                else if (mods == GLFW_MOD_ALT)
                {
                    //increase/decrease refraction
                    pWindow->context.floatparam[1] += (yoffset > 0.0 ? 0.01f : -0.01f);
                    pWindow->context.floatparam[1] = glm::clamp(pWindow->context.floatparam[1], 0.1f, 1.0f);

                    // update all obj in pass 1, sphere, donut and cobe
                    for (auto& object : pWindow->passes[1].objects)
                    {
                        object.instances[0].material.params["material.eta"] = { pWindow->context.floatparam[1] };
                    }

                    //std::cout << "Refraction Ratio (eta): " << pWindow->context.floatparam[1] << std::endl;
                }
                else
                {
                    //task 5, zoom in 
                    pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                    pWindow->passes[1].cameras[0].onScroll(xoffset, yoffset);
                }
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset,
                    double yoffset, int mods)
            {
                // task 5, rotate around 
                pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                pWindow->passes[1].cameras[0].onCursor(xoffset, yoffset);
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // fifth child for ass 8 
        windowManager.addWindow({
            cg::State::SHOW,            // State
            pMainWindow,                // Parent window
            { 5, SIZEOFGRID, GAP },     // Viewport, or {X,Y,WIDTH,HEIGHT}. 
            //               X,Y specify the lower left corner of the viewport rectangle, in pixels.
            //               WIDTH, HEIGHT specify the width and height of the viewport.
            "Assignment 8 (NightSky)",   // Title
            BLACK,                      // Background color
            {                           // Textures
                {
                    "nightsky/night_negx.png", "nightsky/night_posx.png",
                    "nightsky/night_posy.png", "nightsky/night_negy.png",
                    "nightsky/night_posz.png", "nightsky/night_negz.png"
                }
            },

            NONE,                       // Compute shader
            {                           // Rendering passes
                {                       // Pass 0, SKY BOX
                    { MARGIN },         // Viewport
                    NONE,               // Background color

                    ENABLE,             // Depth test
                    {{SKYBOX}},         // Objects
                    {
                        {{ 4.0f, 0.5f, 3.0f }}
                        // { cg::CameraType::WALKING, { 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, 75.0f }
                        // 2nd param is the camera position, 3rd parameter is the view target, and last is field of view.
                    },                              // Cameras
                    NONE,                           // Lights
                    DEFAULT,                        // Rendering target
                    {                               // Vertex and fragment shaders
                    #include "Shaders/Skybox.vert.glsl"
                    ,
                    #include "Shaders/NightSkyBox.frag.glsl"
                    },
                },

                {                               // Pass 1, Ballllllll
                    { MARGIN },                 // Viewport
                    NONE,                       // Background color
                    ENABLE,                     // Depth test
                    {                           // Objects
                        {
                            PLANE,
                            MATERIAL_CHECKERBOARD,
                            glm::translate(glm::scale(glm::mat4(1.0f), {3.0f, 1.0f, 3.0f}), {0.0f, -1.0f, 0.0f})
                        },
                        {
                            SPHERE,
                            MATERIAL_PBR_PHONG,
                            glm::translate(glm::mat4(1.0f), {3.0f, 0.0f, 0.0f})
                        },
                        {
                            CUBE,
                            MATERIAL_DISCARD,
                            glm::translate(glm::mat4(1.0f), {-3.0f, 0.0f, 0.0f})
                        },
                        {
                            TEAPOT,
                            MATERIAL_CARTOON,
                            glm::translate(glm::mat4(1.0f), {0.0f, -0.5f, 0.0f})
                        }
                    },                              // Objects
                    { { {6.0f, 0.0f, 4.0f} } },     // Cameras
                    { { {4.0f, 3.0f, 4.0f} } },     // Lights
                    DEFAULT,                        // Rendering target
                    {                               // Vertex and fragment shaders
                        #include "Shaders/ViewSpaceTransform.vert.glsl"
                        ,
                        #include "Shaders/Miscellaneous.frag.glsl"
                    }
                }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
            if (focused)
            {
                std::cout << std::endl;
                std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                std::cout << std::endl;
                std::cout << "Assignment 8 (NightSky)\n";
                std::cout << "Features: \n";
                std::cout << "  - Skybox, plane with the checkerboard texture, movements:\n";
                std::cout << "    > The skybox must rotate with the camera but not translate with camera movement.\n";
                std::cout << "    > Enable orbiting and walking the camera around or between objects using the mouse.\n";
                std::cout << "    Switch control types with W(walking) and O(orbiting).\n";
                std::cout << "  - Fog effect: \n";
                std::cout << "    > Use this effect to hide the horizon line that separates the sky from the ground plane.\n";
                std::cout << "  - Physical Based Rendering(PBR):\n";
                std::cout << "    > Sphere uses Physically Based Rendering (GGX + Smith + Schlick)\n";
                std::cout << "  - Cartoon:\n";
                std::cout << "    > Teapot uses quantized Blinn-Phong shading (4 bands)\n";
                std::cout << "  - Discard:\n";
                std::cout << "    > Cube has circular holes punched through using discard keyword\n";
                std::cout << "  - Camera control:\n";
                std::cout << "    > Left Click + Drag : Orbit camera around objects\n";
                std::cout << "    > Shift + Scroll    : Adjust light distance\n";
                std::cout << "    > Scroll Wheel      : Zoom in / out\n";
                std::cout << "    > W Key             : Switch to Walking camera mode\n";
                std::cout << "    > O Key             : Switch to Orbiting camera mode\n";
                std::cout << std::endl;
                std::cout << std::endl;
            }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                if (pass == -1)  // Initial setup
                {
                    pWindow->context.floatparam[0] = 2.0f;    // fog.minDist
                    pWindow->context.floatparam[1] = 40.0f;   // fog.maxDist
                    pWindow->context.vec4param[0] = glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);     // fog.color(black for ass 8, white for DAYTIME)
                }

                if (pass == 1) // for the objects
                {
                    pWindow->passes[1].renderShader.use();
                    pWindow->passes[1].renderShader.setUniform("fog.minDist", pWindow->context.floatparam[0]);
                    pWindow->passes[1].renderShader.setUniform("fog.maxDist", pWindow->context.floatparam[1]);
                    pWindow->passes[1].renderShader.setUniform("fog.color", pWindow->context.vec4param[0]);

                    // Spotlight parameters
                    pWindow->passes[1].renderShader.setUniform("light[0].Direction", glm::vec3(0.0f, -1.0f, 0.0f));
                    pWindow->passes[1].renderShader.setUniform("light[0].Exponent", 1.0f);
                    pWindow->passes[1].renderShader.setUniform("light[0].Cutoff", 0.45f);
                }

            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                switch (key)
                {
                case 'W': // Walking
                    pWindow->passes[0].cameras[0].setType(cg::CameraType::WALKING);
                    pWindow->passes[1].cameras[0].setType(cg::CameraType::WALKING);

                    return false;
                case 'O': // Orbit
                    pWindow->passes[0].cameras[0].setType(cg::CameraType::ORBITING);
                    pWindow->passes[1].cameras[0].setType(cg::CameraType::ORBITING);
                    return false;
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            nullptr,

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {
                if (mods == GLFW_MOD_SHIFT)
                {
                    // Shift + scroll = adjust light distance
                    pWindow->passes[1].lights[0].onScroll(xoffset, yoffset);
                }
                else
                {
                    // Normal scroll = camera zoom
                    pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                    pWindow->passes[1].cameras[0].onScroll(xoffset, yoffset);
                }
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset,
                    double yoffset, int mods)
            {
                    if (mods == GLFW_MOD_SHIFT)
                    {
                        // Shift + drag = orbit light
                        pWindow->passes[1].lights[0].onCursor(xoffset, yoffset);
                    }
                    else
                    {
                        // Normal drag = orbit camera
                        pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                        pWindow->passes[1].cameras[0].onCursor(xoffset, yoffset);
                    }
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // sixth child for ass 9
        windowManager.addWindow({
               cg::State::SHOW,          // State (SHOW, HIDE)
               pMainWindow,                  // Parent window (nullptr for top-level window)
               { 6, SIZEOFGRID, GAP }, // Viewport (DEFAULT, {GAP}, {WIDTH, HEIGHT}, 
               //{GRIDELEMENT, SIZEOFGRID, GAP}, {X, Y, WIDTH, HEIGHT})
            "Assignment 9 (Cartoon)",      // Title
            WHITE,                    // Background color (NONE, BLACK, GREY, WHITE, RED, GREEN, 
            //   BLUE, {R,G,B,A})
            {
                { texture0, GL_TEXTURE0 },
                { texture1, GL_TEXTURE1 },
                { texture2, GL_TEXTURE2 },
                { texture3, GL_TEXTURE3 },
                { texture4, GL_TEXTURE4 }
            },                        // Textures ({filename})
            NONE,                     // Compute shader
            {                         // Rendering passes

                {   //First pass: Blinn-Phong shading
                    { MARGIN },           // Viewport
                    WHITE,                // Background color
                    ENABLE,               // Depth test
                    {
                        {
                            PLANE,
                            MATERIAL_PLANE,
                            glm::translate(glm::mat4(1.0f), { 0.0f, -2.0f, 0.0f }),
                            VISIBLE
                        },
                        {
                            TEAPOT,
                            MATERIAL_OBJECT,
                            NOTRANSFORM,
                            VISIBLE
                        }
                    },                    // Objects
                    { DEFAULT },          // Cameras
                    { DEFAULT },          // Lights
                    {                     // Rendering target
                        cg::FBO::Type::Texture,
                        GL_TEXTURE0,
                        &texture0
                    },
                    {                      // Vertex and fragment shaders
                        #include "Shaders/ViewSpaceTransform.vert.glsl"
                        ,
                        #include "Shaders/BlinnPhong.frag.glsl"
                    }
                },

                {   // 2nd pass: Gaussian blur filter(vertical)    
                    { MARGIN },                     // Viewport
                    NONE,                           // Background color
                    DISABLE,                        // Depth test
                    { { QUAD } },                   // Objects
                    NONE,                           // Cameras
                    NONE,                           // Lights
                    {                               // Rendering target
                        cg::FBO::Type::Texture,
                        GL_TEXTURE1,
                        &texture1
                    },                        // Rendering target
                    {                               // Vertex and fragment shaders
                        #include "Shaders/PassThrough.vert.glsl"
                        ,
                        //#include "Shaders/MiscBasicFilters.frag.glsl" // for the insta filters XD
                        //#include "Shaders/EdgeFilters.frag.glsl"      // for the edge filter 
                        #include "Shaders/BlurFilter.1.frag.glsl"
                    }
                },

                {   // 3rd pass: Gaussian blur filter(horizontal)  
                    { MARGIN },                     // Viewport
                    NONE,                           // Background color
                    DISABLE,                        // Depth test
                    { { QUAD } },                   // Objects
                    NONE,                           // Cameras
                    NONE,                           // Lights
                    {                               // Rendering target
                        cg::FBO::Type::Texture,
                        GL_TEXTURE2,
                        &texture2
                    },
                    {                               // Vertex and fragment shaders
                        #include "Shaders/PassThrough.vert.glsl"
                        ,
                        #include "Shaders/BlurFilter.2.frag.glsl"
                    }
                },

                {   // 4th pass: Sobel edge detection
                    { MARGIN },                     // Viewport
                    NONE,                           // Background color
                    DISABLE,                        // Depth test
                    { { QUAD } },                   // Objects
                    NONE,                           // Cameras
                    NONE,                           // Lights
                    {                               // Rendering target
                        cg::FBO::Type::Texture,
                        GL_TEXTURE3,
                        &texture3
                    },
                    {
                        #include "Shaders/PassThrough.vert.glsl"
                        ,
                        #include "Shaders/EdgeFilters.frag.glsl"
                    },
                },

                {   // 5th Pass: Simplified cartoon shading mode
                    { MARGIN },                     // Viewport
                    WHITE,                          // Background color
                    ENABLE,                         // Depth test
                    {
                        {
                            PLANE,
                            MATERIAL_PLANE,
                            glm::translate(glm::mat4(1.0f), { 0.0f, -2.0f, 0.0f }),
                            VISIBLE
                        },
                        {
                            TEAPOT,
                            MATERIAL_OBJECT,
                            NOTRANSFORM,
                            VISIBLE
                        }
                    },                    // Objects,                    // Objects
                    { DEFAULT },                    // Cameras
                    { DEFAULT },                    // Lights
                    {                               // Rendering target
                        cg::FBO::Type::Texture,
                        GL_TEXTURE4,
                        &texture4
                    },
                    {
                        #include "Shaders/ViewSpaceTransform.vert.glsl"
                        ,
                        #include "Shaders/BlinnPhongCartoon.frag.glsl"
                    }
                },

                {   // 6th Pass: Blend all tgt
                    { MARGIN },
                    NONE,
                    DISABLE,
                    { { QUAD } },
                    NONE,
                    NONE,
                    DEFAULT,
                    {
                        #include "Shaders/PassThrough.vert.glsl"
                        ,
                        #include "Shaders/FinalBlend.frag.glsl"
                    }
                }

            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl; std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 9 (Filters)\n";
                    std::cout << "  This demo  implements a multi-pass cartoon-style rendering pipeline using Framebuffer Objects(FBO)." << std::endl;
                    std::cout << "  It renders a 3D scene using Blinn Phong shading to capture lighting information, then it applies a two  " << std::endl;
                    std::cout << "  pass separable Gaussian blur to reduce noise(averages each pixel with its neighbours), it then" << std::endl;
                    std::cout << "  runs Sobel edge detection to identify object boundaries and rerenders the scene with cartoon " << std::endl;
                    std::cout << "  shading(new cam and light too), and composites shading(new cam and light too), and composites" << std::endl;
                    std::cout << "  the edge outlines with the cartoon shading in a final pass. \n" << std::endl;

                    std::cout << "Features:" << std::endl;
                    std::cout << "  Pass 1: Blinn - Phong shading rendered to texture for edge analysis" << std::endl;
                    std::cout << "  Pass 2 : Vertical Gaussian blur applied to reduce noise" << std::endl;
                    std::cout << "  Pass 3 : Horizontal Gaussian blur applied to reduce noise" << std::endl;
                    std::cout << "  Pass 4 : Sobel edge detection generates black outlines from blurred texture" << std::endl;
                    std::cout << "  Pass 5 : Cartoon shading quantizes lighting into flat colour bands" << std::endl;
                    std::cout << "  Pass 6 : Final composite blends edge outlines with cartoon shading" << std::endl;

                    std::cout << "Controls: " << std::endl;
                    std::cout << "  - Orbit Object: Drag with the left mouse button; scroll to zoom." << std::endl;
                    std::cout << "  - Orbit Light : Hold Shift and drag; scroll to adjust distance." << std::endl;
                    std::cout << "  - Blur Filter: Press 1 to enable and 2 to disable." << std::endl;
                    std::cout << "  - Edge Filter: Press 3 to enable and 4 to disable." << std::endl;
                    std::cout << "  - Edge Threshold: Hold Alt and scroll to adjust." << std::endl;
                    std::cout << "  - Alpha Factor: Hold Control and scroll to adjust. " << std::endl;
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                switch (key)
                {
                case '1':
                    pWindow->passes[1].renderShader.use();
                    pWindow->passes[2].renderShader.use();
                    pWindow->passes[1].renderShader.setUniform("BlurEnabled", true);
                    pWindow->passes[2].renderShader.setUniform("BlurEnabled", true);
                    pWindow->passes[5].renderShader.use();
                    pWindow->passes[5].renderShader.setUniform("BlurEnabled", true);
                    std::cout << "Blur Enabled\n";
                    break;
                case '2':
                    pWindow->passes[1].renderShader.use();
                    pWindow->passes[2].renderShader.use();
                    pWindow->passes[2].renderShader.setUniform("BlurEnabled", false);
                    pWindow->passes[1].renderShader.setUniform("BlurEnabled", false);
                    pWindow->passes[5].renderShader.use();
                    pWindow->passes[5].renderShader.setUniform("BlurEnabled", false);
                    std::cout << "Blur Disabled\n";
                    break;
                case '3':
                    pWindow->passes[3].renderShader.use();
                    pWindow->passes[3].renderShader.setUniform("EdgeEnabled", true);
                    pWindow->passes[5].renderShader.use();
                    pWindow->passes[5].renderShader.setUniform("EdgeEnabled", true);
                    std::cout << "Edge Enabled\n";
                    break;
                case '4':
                    pWindow->passes[3].renderShader.use();
                    pWindow->passes[3].renderShader.setUniform("EdgeEnabled", false);
                    pWindow->passes[5].renderShader.use();
                    pWindow->passes[5].renderShader.setUniform("EdgeEnabled", false);
                    std::cout << "Edge Disabled\n";
                    break;
                default:
                    break;
                }

                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            [](cg::ManagedWindow* pWindow, int button, int xpos, int ypos)
            {
            },

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {


                if (mods == GLFW_MOD_CONTROL)
                {
                    Alpha += (yoffset > 0.0 ? 0.05f : -0.05f);
                    Alpha = glm::clamp(Alpha, 0.0f, 1.0f);
                    pWindow->passes[5].renderShader.use();
                    pWindow->passes[5].renderShader.setUniform("Alpha", Alpha);
                    std::cout << "Alpha Values: " << Alpha << std::endl;
                }

                else
                    if (mods == GLFW_MOD_ALT)
                {
                    edgeThreshold += (yoffset > 0.0 ? 0.05f : -0.05f);
                    edgeThreshold = glm::clamp(edgeThreshold, 0.0f, 1.0f);
                    pWindow->passes[3].renderShader.use();
                    pWindow->passes[3].renderShader.setUniform("EdgeThreshold", edgeThreshold);
                    std::cout << "EdgeThreshold Values: " << edgeThreshold << std::endl;
                }

                else if (mods == GLFW_MOD_SHIFT)
                {
                        // Shift + scroll = adjust light distance
                        pWindow->passes[0].lights[0].onScroll(xoffset, yoffset);
                        pWindow->passes[4].lights[0].onScroll(xoffset, yoffset);
                    }

                    else
                    {
                        pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                        pWindow->passes[4].cameras[0].onScroll(xoffset, yoffset);
                    }
                },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset, double yoffset, int mods)
            {
                if (mods == GLFW_MOD_SHIFT)
                {
                    // Lighting
                    pWindow->passes[0].lights[0].onCursor(xoffset, yoffset);
                    pWindow->passes[4].lights[0].onCursor(xoffset, yoffset);
                }
                else
                {
                    // Cam
                    pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                    pWindow->passes[4].cameras[0].onCursor(xoffset, yoffset);
                }
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // seventh child for ass 10
        windowManager.addWindow({
            cg::State::SHOW,        // State (SHOW, HIDE)
            pMainWindow,            // Parent window (nullptr for top-level window)
            { 7, SIZEOFGRID, GAP }, // Viewport (DEFAULT, {GAP}, {WIDTH, HEIGHT}, 
            //   {GRIDELEMENT, SIZEOFGRID, GAP}, {X, Y, WIDTH, HEIGHT})
            "Assignment 10 (Portal)",// Title
            BLACK,                  // Background color (NONE, BLACK, GREY, WHITE, RED, GREEN, 
            //   BLUE, {R,G,B,A})
            {                       // Textures ({filename}) 

               {
                    "Pisa/pisa_posx.hdr", "Pisa/pisa_negx.hdr",
                    "Pisa/pisa_posy.hdr", "Pisa/pisa_negy.hdr",
                    "Pisa/pisa_posz.hdr", "Pisa/pisa_negz.hdr"
               },
               {
                    texture0, GL_TEXTURE1
               }

            },
            NONE,                           // Compute shader
            {                               // Rendering passes
                {   // Pass 0
                    { MARGIN },             // Viewport
                    NONE,                   // Background color
                    DISABLE,                // Depth test
                    {{ QUAD }},
                    NONE,                   // Cameras
                    NONE,                   // Lights
                    { cg::FBO::Type::Texture, GL_TEXTURE1, &texture0 },                // Rendering target
                    {                       // Vertex and fragment shaders
                        #include "Shaders/PassThrough.vert.glsl"
                        ,
                        #include "Shaders/Portal.frag.glsl"
                    }
                },
                {   // Pass 1
                    { MARGIN },             // Viewport
                    NONE,                   // Background color
                    ENABLE,                 // Depth test
                    {{ SKYBOX }},           // Object    
                    {

                        { cg::CameraType::WALKING, { 0.0f, 1.0f, 1.0f }, { 0.0f, 1.0f, 0.0f }, 75.0f }
                        // 2nd param is the camera position, 3rd parameter is the view target, and last is field of view.
                    },                      // Cameras
                    NONE,                   // Lights
                    DEFAULT,                // Rendering target
                    {                       // Vertex and fragment shaders
                        #include "Shaders/SkyboxPortal.vert.glsl"
                        ,
                        #include "Shaders/SkyboxPortal.frag.glsl"
                    }
                }
            },

            // FocusCallback - called when the window gains or loses focus
            [](cg::ManagedWindow* pWindow, int focused)
            {
                if (focused)
                {
                    std::cout << std::endl; std::cout << std::endl;
                    std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                    std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                    std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                    std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                    std::cout << std::endl;
                    std::cout << "Assignment 10 (Portal)" << std::endl;
                    std::cout << "  This demo showcases the integration of cube mapping and projected texture" << std::endl;
                    std::cout << "  techniques with dynamic texture rendering. Cube mapping is used to render" << std::endl;
                    std::cout << "  the skybox, while projected textures visualize a gate (portal) to another" << std::endl;
                    std::cout << "  dimension or location in the world." << std::endl;
                    std::cout << "Controls:" << std::endl;
                    std::cout << "  - Rotating And Moving Camera: Drag with the left mouse button and scroll" << std::endl;
                    std::cout << "    the mouse wheel." << std::endl;
                    std::cout << "  - Open Portal: Click the left mouse button at the desired location to" << std::endl;
                    std::cout << "    place the new portal." << std::endl;
                    std::cout << std::endl;
                    std::cout << std::endl;
                }
            },

            // InitCallback - called for initializing shaders across
            // the entire rendering process or individual passes when required
            [](cg::ManagedWindow* pWindow, int pass)
            {
                if (pass == 0)
                {
                    // pass time for the portalllll
                    pWindow->passes[0].renderShader.use();
                    pWindow->passes[0].renderShader.setUniform("iTime", (float)glfwGetTime());
                    pWindow->passes[0].renderShader.setUniform("iResolution", glm::vec2(pWindow->passes[0].width, pWindow->passes[0].height));
                }
            },

            // SizeCallback - called when the window is resized
            [](cg::ManagedWindow* pWindow, int width, int height)
            {
            },

            // KeyCallback - called when a key is pressed
            [](cg::ManagedWindow* pWindow, int key)
            {
                return true; // Propagate the event by default
            },

            // MousebuttonCallback - called when a mouse button is pressed
            [](cg::ManagedWindow* pWindow, int button, int xpos, int ypos)
            {
                // gibe u mouse pos when u left click
                if (button == GLFW_MOUSE_BUTTON_LEFT)
                {
                    // Read depth buffer under mouse
                    float depth = 1.0f;

                    // Read the depth value from the depth buffer at the mouse position
                    glReadPixels(xpos, pWindow->height - ypos, 1, 1, GL_DEPTH_COMPONENT, GL_FLOAT, &depth);

                    // Reverse the entire camera and projection math to get the 3D world 
                    // position from the 2D mouse position and depth value. 
                    glm::vec3 worldPos = glm::unProject(
                        glm::vec3(xpos, pWindow->height - ypos, depth),
                        pWindow->passes[1].cameras[0].getLookAt(),
                        pWindow->passes[1].cameras[0].getPerspective(static_cast<float>(pWindow->passes[1].width)
                                                                     / pWindow->passes[1].height),
                        glm::vec4(0, 0, pWindow->width, pWindow->height)
                    );

                    std::cout << worldPos.x << ", " << worldPos.y << ", " << worldPos.z << "...\n";

                    // Gets the camera world position 
                    glm::mat4 view = pWindow->passes[1].cameras[0].getLookAt(); // grabs the cam pos and its direction
                    glm::vec3 camPos = glm::vec3(glm::inverse(view)[3]);        // where the camera is in world space


                    // 1. Where u are at(cam)
                    // 2. The direction it is looking at
                    glm::mat4 projView = glm::lookAt(camPos , worldPos, glm::vec3(0.0f, 1.0f, 0.0f));

                    // perspective matrix: it defines the projector's field of view, 30 DEGREE here
                    glm::mat4 projProj = glm::perspective(glm::radians(30.0f), 1.0f, 0.2f, 1000.0f);

                    // Scale and translate matrix that converts coordinates from the range -1 to 1, to  0 to 1.
                    glm::mat4 bias = glm::scale(glm::translate(glm::mat4(1.0f), glm::vec3(0.5f)), glm::vec3(0.5f));

                    //  Multiplying bias * projProj * projView gives one matrix which is can take any world position and tell you
                    // if the projector beam hits this point, and if so, where on the texture image does it land?
                    pWindow->passes[1].renderShader.use();
                    pWindow->passes[1].renderShader.setUniform("ProjectorMatrix", bias * projProj * projView);

                }
            },

            // ScrollCallback - called when the mouse wheel is scrolled
            [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
            {

                //pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                pWindow->passes[1].cameras[0].onScroll(xoffset, yoffset);
            },

            // CursorposCallback - called when the mouse is moved
            [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset, double yoffset, int mods)
            {
                //pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                pWindow->passes[1].cameras[0].onCursor(xoffset, yoffset);
            },

            // MouseclickCallback - called when a mouse button is single-clicked
            nullptr,

            // MousedoubleclickCallback - called when a mouse button is double-clicked
            [](cg::ManagedWindow* pWindow, int xpos, int ypos)
            {
                cg::WindowManager::getInstance().copyWindow(*pWindow);
            }
        });

        // eight child for ass 11
        windowManager.addWindow({
                cg::State::SHOW,                // State (SHOW, HIDE)
                pMainWindow,                    // Parent window (nullptr for top-level window)
                { 8, SIZEOFGRID, GAP },         // Viewport (DEFAULT, {GAP}, {WIDTH, HEIGHT}, 
                                                // {GRIDELEMENT, SIZEOFGRID, GAP}, {X, Y, WIDTH, HEIGHT})
                "Assignment 11 (Ogres)",        // Title
                BLACK,                          // Background color (NONE, BLACK, GREY, WHITE, RED, GREEN, BLUE, {R,G,B,A})
                {                               // Textures
                    { { "Ogre/ogre_diffuse.png" },   GL_TEXTURE3 },
                    { { "Ogre/ogre_normalmap.png" }, GL_TEXTURE4 }
                }                            // Textures ({filename})               
                ,
                NONE,                           // Compute shader
                {                               // Rendering passes
                    {   // Pass 0
                        { MARGIN },             // Viewport
                        BLACK,                  // Background color
                        ENABLE,                 // Depth test
                        {                       // Object for that we are gonna instance 
                            {
                            "Ogre/bs_ears.obj",
                                {
                                    INSTANCES(-15.0f),
                                    INSTANCES(-12.0f),
                                    INSTANCES(-9.0f),
                                    INSTANCES(-6.0f),
                                    INSTANCES(-3.0f),
                                    INSTANCES(0.0f),
                                    INSTANCES(3.0f),
                                    INSTANCES(6.0f),
                                    INSTANCES(9.0f),
                                    INSTANCES(12.0f),
                                    INSTANCES(15.0f),
                                }
                            }
                        },
                        //{                      // Objects
                        //    {
                        //        "Ogre/bs_ears.obj",
                        //        MATERIAL_OBJECT,
                        //        glm::scale(glm::mat4(1.0f), glm::vec3(3.0f, 3.0f, 3.0f))
                        //    }
                        //},
                        { {{ 0.0f, 20.0f, 60.0f }} },
                        //{ {{ 0.0f, 5.0f, 5.0f }} },                   // Cameras
                        {DEFAULT},
                        //NONE,                   // Lights
                        { cg::FBO::Type::Deferred },  // Rendering target, this is for deferred shading
                        //DEFAULT,
                        {   // Vertex and fragment shaders
                            
                            //#include "Shaders/ViewSpaceTransform.vert.glsl"
                            #include "Shaders/NormalMap.vert.glsl"
                            //#include "Shaders/GeometryPass.vert.glsl"
                            ,
                            //#include "Shaders/DeferredShading.0.frag.glsl"
                            //#include "Shaders/NormalMap.frag.glsl"
                            #include "Shaders/GeometryPass.frag.glsl"
                        }
                    },
                    {   // Pass 1
                        { MARGIN },             // Viewport
                        NONE,                   // Background color
                        DISABLE,                // Depth test
                        {                       // Object
                            {
                                QUAD,
                                MATERIAL_OBJECT
                            }
                        },               
                        NONE,                   // Cameras, cos 2nd pass is just for lighting
                        {DEFAULT},              // Lights
                        DEFAULT,                // Rendering target
                        {                       // Vertex and fragment shaders
                            #include "Shaders/PassThrough.vert.glsl"
                            ,
                            #include "Shaders/LightingPass.frag.glsl"
                        }
                    }
                },

                // FocusCallback - called when the window gains or loses focus
                [](cg::ManagedWindow* pWindow, int focused)
                {
                    if (focused)
                    {
                        std::cout << std::endl;
                        std::cout << "Instructor: Vadim Surov (vsurov@digipen.edu)" << std::endl;
                        std::cout << "Student   : Rachael Chia Wei Xuan (c.weixuanrachael@digipen.edu)" << std::endl;
                        std::cout << "School    : DigiPen Institute of Technology" << std::endl;
                        std::cout << "Course    : CSD2151 Real Time Graphics Rendering" << std::endl;
                        std::cout << std::endl;
                        std::cout << "Assignment 11 (Ogre)" << std::endl;
                        std::cout << "Controls:\n";
                        std::cout << "  > Orbit Object: Drag with the left mouse button; scroll to zoom.\n";
                        std::cout << "  > Orbit Light: Hold Shift and drag; scroll to adjust distance.\n";
                        std::cout << "  > Rendering Options: Press 1-3 to change the rendering mode.\n";
                        std::cout << "  Option 1: Blinn-Phong shading using g-buffer\n";
                        std::cout << "  Option 2: G-buffer light directions\n";
                        std::cout << "  Option 3: G-buffer view directions\n";
                        std::cout << std::endl;
                        std::cout << std::endl;
                    }
                },

                // InitCallback - called for initializing shaders across
                // the entire rendering process or individual passes when required
                [](cg::ManagedWindow* pWindow, int pass)
                {

                },

                // SizeCallback - called when the window is resized
                [](cg::ManagedWindow* pWindow, int width, int height)
                {
                },

                // KeyCallback - called when a key is pressed
                [](cg::ManagedWindow* pWindow, int key)
                {
                    // for renderjng method
                    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_6)
                    {
                        int keys = key - GLFW_KEY_0;

                        pWindow->passes[1].renderShader.use();
                        pWindow->passes[1].renderShader.setUniform("Option", keys);
                    }

                    return true; // Propagate the event by default
                },

                // MousebuttonCallback - called when a mouse button is pressed
                [](cg::ManagedWindow* pWindow, int button, int xpos, int ypos)
                {
                    
                },

                // ScrollCallback - called when the mouse wheel is scrolled
                [](cg::ManagedWindow* pWindow, double xoffset, double yoffset, int mods)
                {
                    if (mods == GLFW_MOD_SHIFT)
                    {
                        // Shift + scroll = adjust light distance
                        pWindow->passes[0].lights[0].onScroll(xoffset, yoffset);
                        pWindow->passes[1].lights[0].onScroll(xoffset, yoffset);
                    }

                    else
                    {
                        // Cam
                        pWindow->passes[0].cameras[0].onScroll(xoffset, yoffset);
                    }
                },

                // CursorposCallback - called when the mouse is moved
                [](cg::ManagedWindow* pWindow, int xpos, int ypos, double xoffset, double yoffset, int mods)
                {
                    if (mods == GLFW_MOD_SHIFT)
                    {
                        // Lighting
                        pWindow->passes[0].lights[0].onCursor(xoffset, yoffset);
                        pWindow->passes[1].lights[0].onCursor(xoffset, yoffset);
                    }
                    else
                    {
                        // Cam
                        pWindow->passes[0].cameras[0].onCursor(xoffset, yoffset);
                    }
                },

                // MouseclickCallback - called when a mouse button is single-clicked
                nullptr,

                // MousedoubleclickCallback - called when a mouse button is double-clicked
                [](cg::ManagedWindow* pWindow, int xpos, int ypos)
                {
                    cg::WindowManager::getInstance().copyWindow(*pWindow);
                }
         });







        // Show all windows with SHOW state
        windowManager.show();

        // Set focus to the main window if available
        if (pMainWindow)
            glfwFocusWindow(pMainWindow);

        // Start the rendering loop
        windowManager.render();
    }
    catch (const std::exception& e)
    {
        std::cerr << e.what() << std::endl;
        retcode = -1;
    }

    // Explicit cleanup before GLFW termination
    windowManager.cleanup();

    // Clean up and terminate GLFW
    glfwTerminate();

    return retcode;
}