/*!*****************************************************************************
\file RayTracing.frag.glsl
\author Vadim Surov (vsurov@digipen.edu)
\co-author Rachael Chia (c.weixuanrachael@digipen.edu)
\date   01/25/2026
\par Course: Course code (CSD2151)
\par Assignment: Assignment 3 (Ray Tracing)
\brief Fragment shader implementing ray tracing for three spheres (Earth, Sun, 
       Moon) with orbital motion. Uses ray-sphere intersection via quadratic 
       formula to determine visibility, applies Lambert's Cosine Law for diffuse 
       lighting on Earth and Moon, and renders the Sun as self-illuminated.
*******************************************************************************/

R"(
    #version 330 core

    uniform vec2 iResolution;
    uniform float iTime;
    uniform int iFrame;

    layout(location=0) out vec4 FragColor;

    struct Light
    {
        vec3 position;
    };

    struct Ray
    {
        vec3 origin;
        vec3 direction;
    };

    struct Sphere
    {
        vec3 center;
        float radius;
        vec3 color;
        int type;
    };

    struct HitInfo
    {
        bool hit;
        float t;
        vec3 point;
        vec3 normal;
        vec3 color;
        int type;
    };

    // Calculate whic hsphere is infront of the other. Then only draw the one that is closer to the cam.
    HitInfo intersectSphere(Ray ray, Sphere sphere)
    {
        // init so that it didnt hit
        HitInfo info;
        info.hit = false;
        info.t = 1e10;
        info.type = sphere.type;
        
        // vector of ray laser to the sphere center   
        vec3 oc = ray.origin - sphere.center;

        // dumb math quadartic equation
        float a = dot(ray.direction, ray.direction);
        float b = 2.0f * dot(oc, ray.direction);
        float c = dot(oc, oc) - sphere.radius * sphere.radius;
        float discriminant = b * b - 4.0f * a * c;
        
        // check if the ray from the cam/pixel hits the sphere
        if (discriminant >= 0.0f)
        {
            // full quadratic equation for distance of cam to pos of ray hitting sphere
            float t = (-b - sqrt(discriminant)) / (2.0f * a);
            
            // is it infront of the camera?
            if (t > 0.001f)
            {
                info.hit = true;                                            // it hits
                info.t = t;                                                 // the distance of the sphere to cam 
                info.point = ray.origin + t * ray.direction;                // the EXACT point where ray hit the sphere
                info.normal = normalize(info.point - sphere.center);        // also get the direction 
                info.color = sphere.color;                                  // duhhhhhhhhhhhhh
            }
        }
        
        return info;    
    }


    vec3 rayTracing(Ray ray, Sphere sphere, Light light)
    {
        vec3 finalColor = vec3(0.0f);
        
        // Create the 3 balls :D       pos      |   radius    |        color      |type
        Sphere earth = Sphere(vec3(0.0f, 0.0f, 0.0f), 1.0f, vec3(0.2f, 0.8f, 0.8f), 0);
        

        float sunAngle = iTime * 0.75f;
        float sunOrbitRadius = 4.0f;
        Sphere sun = Sphere(vec3(
                                  cos(sunAngle) * sunOrbitRadius ,
                                  sin(sunAngle) * sunOrbitRadius * cos(0.5),
                                  sin(sunAngle) * sunOrbitRadius),
                                  0.5f, vec3(1.0f, 0.95f, 0.7f), 1);
                                //| radius  |       color       |type

        
        float moonAngle = iTime * 1.5f;
        float moonOrbitRadius = 2.0f;
        Sphere moon = Sphere(vec3(
                                    cos(moonAngle) * moonOrbitRadius,
                                    sin(moonAngle) * moonOrbitRadius * cos(0.8),
                                    cos(moonAngle) * moonOrbitRadius * sin(0.8)),
                                    0.20f, vec3(0.6f, 0.6f, 0.6f), 2);
                                  //| radius  |       color       |type

        // Update light position to sun's position
        light.position = sun.center;
        
        // Init 
        HitInfo closestHit;
        closestHit.hit = false;
        closestHit.t = 10000;
        
        // check everyones distance
        HitInfo earthHit = intersectSphere(ray, earth);
        HitInfo sunHit = intersectSphere(ray, sun);
        HitInfo moonHit = intersectSphere(ray, moon);
        
        // check each sphere if it hits the ray that came out from the cam, and if its the closest, then draw that only 
        if (earthHit.hit && earthHit.t < closestHit.t)
        {
            closestHit = earthHit;
        }
        
        if (sunHit.hit && sunHit.t < closestHit.t)
        {
            closestHit = sunHit;
        }
        
        if (moonHit.hit && moonHit.t < closestHit.t)
        {
            closestHit = moonHit;
        }
        
        // if our ray hits a sphere (updated in hte intersectSphere function)
        if (closestHit.hit)
        {
            // we hit the sun, no shading needed
            if (closestHit.type == 1)
            {
                finalColor = closestHit.color;
            }

            //either earht or DA MOONNN WE WILL STEAL DA MOOONNN
            else
            {
                // lambert cosine Law from T1Y3 for Earth and Moon
                vec3 lightDir = normalize(light.position - closestHit.point);
                float diffuse = max(dot(closestHit.normal, lightDir), 0.0f);

                float ambient = 0.1f;
                float shade = max(diffuse, ambient);
                finalColor = closestHit.color * shade;
            }
        }
        
        return finalColor;
    }

    void main()
    {
        // Convert pixel to NDC coord, -2.0f is the FOV?
        vec2 uv = (gl_FragCoord.xy - 0.5f * iResolution.xy) / iResolution.y;
        vec3 direction = normalize(vec3(uv, -1.5f)); 

        // Just init and sent away to rayTracing function, Ray is the camera(8.0 is the z coord)
        Ray ray = Ray(vec3(0.0f, 0.0f, 8.0f), direction); 
        Sphere sphere = Sphere(vec3(0.0f, 0.0f, 0.0f), 1.0f, vec3(1.0f), 0);
        Light light = Light(vec3(0.0f, 0.0f, 0.0f));

        // Everything will be done in rayTracying function(light,creating sphere, all that thingy)
        FragColor = vec4(rayTracing(ray, sphere, light), 1.0f);
    }
)"