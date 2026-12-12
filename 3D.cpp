#include "Engine.h"
struct Vector3
{

    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    Vector3() = default;
    Vector3(float x, float y, float z) : x(x), y(y), z(z){}

    Vector3 operator+(const Vector3& o) const { return { x + o.x, y + o.y , z + o.z}; }
    Vector3 operator-(const Vector3& o) const { return { x - o.x, y - o.y, z - o.z }; }
    Vector3 operator*(float s) const { return { x * s, y * s , z * s}; }
    Vector3& operator+=(const Vector3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    Vector3& operator-=(const Vector3& o) { x -= o.x; y -= o.y; z -= o.z;  return *this; }
};


struct triangle
{
    Vector3 points[3];
};

struct mesh
{
    std::vector<triangle>tris;
};
struct Matrix4x4
{
    float m[4][4];
};


void MultiplyMatrixvector(Vector3 &i, Vector3 &o, Matrix4x4 &m);
void DrawTriangle(Vector3 a, Vector3 b, Vector3 c, SDL_Color color, SDL_Renderer* renderer);
int main()
{
    Window window = Window("CUBO", 640, 480);
    if (!window.IsValid()) return 1;
    TTF_Font* font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24);
    if (!font)
    {
        SDL_Log("Fuente: %s", SDL_GetError());
        return 1;
    }
    Timer timer(60);
    Input input;

    //INITIALIZE
    mesh mCube;
    mCube.tris = {

    // FRENTE (z = 5)
    triangle{ Vector3(-2.5f, -2.5f,  5.0f), Vector3(-2.5f,  2.5f,  5.0f), Vector3( 2.5f,  2.5f,  5.0f) },
    triangle{ Vector3(-2.5f, -2.5f,  5.0f), Vector3( 2.5f,  2.5f,  5.0f), Vector3( 2.5f, -2.5f,  5.0f) },

    // DERECHA (x = 2.5)
    triangle{ Vector3( 2.5f, -2.5f,  5.0f), Vector3( 2.5f,  2.5f,  5.0f), Vector3( 2.5f,  2.5f, 10.0f) },
    triangle{ Vector3( 2.5f, -2.5f,  5.0f), Vector3( 2.5f,  2.5f, 10.0f), Vector3( 2.5f, -2.5f, 10.0f) },

    // ATRÁS (z = 10)
    triangle{ Vector3( 2.5f, -2.5f, 10.0f), Vector3( 2.5f,  2.5f, 10.0f), Vector3(-2.5f,  2.5f, 10.0f) },
    triangle{ Vector3( 2.5f, -2.5f, 10.0f), Vector3(-2.5f,  2.5f, 10.0f), Vector3(-2.5f, -2.5f, 10.0f) },

    // IZQUIERDA (x = -2.5)
    triangle{ Vector3(-2.5f, -2.5f, 10.0f), Vector3(-2.5f,  2.5f, 10.0f), Vector3(-2.5f,  2.5f,  5.0f) },
    triangle{ Vector3(-2.5f, -2.5f, 10.0f), Vector3(-2.5f,  2.5f,  5.0f), Vector3(-2.5f, -2.5f,  5.0f) },

    // ABAJO en pantalla (y = 2.5)
    triangle{ Vector3(-2.5f,  2.5f,  5.0f), Vector3(-2.5f,  2.5f, 10.0f), Vector3( 2.5f,  2.5f, 10.0f) },
    triangle{ Vector3(-2.5f,  2.5f,  5.0f), Vector3( 2.5f,  2.5f, 10.0f), Vector3( 2.5f,  2.5f,  5.0f) },

    // ARRIBA en pantalla (y = -2.5)
    triangle{ Vector3( 2.5f, -2.5f, 10.0f), Vector3(-2.5f, -2.5f, 10.0f), Vector3(-2.5f, -2.5f,  5.0f) },
    triangle{ Vector3( 2.5f, -2.5f, 10.0f), Vector3(-2.5f, -2.5f,  5.0f), Vector3( 2.5f, -2.5f,  5.0f) }
    };
    //PROYECCION
    float near = 0.1f;
    float far = 1000.0f;
    float fov = 90.0f;
    float Aspectratio = 480.0f / 640.0f;
    float FovRadius = 1.0f/tanf(fov*0.5f / 180.0f * 3.14159f);
    Matrix4x4 m4proj{};
    m4proj.m[0][0] = Aspectratio * FovRadius;
    m4proj.m[1][1] = FovRadius;
    m4proj.m[2][2] = far/(far-near);
    m4proj.m[3][2] = (-far * near) / (far-near);
    m4proj.m[2][3] = 1.0f;
    m4proj.m[3][3] = 0.0f;

    Matrix4x4 RotX{};
    Matrix4x4 RotZ{};

    float Theta = 0.0f;

    while(true)
    {
        float dt = timer.Tick();
        Theta += 1.0f * dt;
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                return 0;
            }
        }

        input.Update();
        window.Clear(SDL_Color{0, 0, 0, 255});
        //Rotacion del cubo 
        //X
        RotX.m[0][0] = cosf(Theta);
        RotX.m[0][1] = sinf(Theta);
        RotX.m[1][0] = -sinf(Theta);
        RotX.m[1][1] = cosf(Theta);
        RotX.m[2][2] = 1;
        RotX.m[3][3] = 1;
        //Z
        RotZ.m[0][0] = 1;
        RotZ.m[1][1] = cosf(Theta *0.5f);
        RotZ.m[1][2] = sinf(Theta*0.5f);
        RotZ.m[2][1] = -sinf(Theta*0.5f);
        RotZ.m[2][2] = cosf(Theta *0.5f);
        RotZ.m[3][3] = 1;
        //dibujar triangulos
        for(auto tri: mCube.tris)
        {
            triangle triprojected, triTranslated,triRotatedZX, triRotatedZ;
            for(int i =0; i < 3; i++)
            {
                MultiplyMatrixvector(tri.points[i], triRotatedZ.points[i], RotZ);
                MultiplyMatrixvector(triRotatedZ.points[i], triRotatedZX.points[i], RotX);

            }
            MultiplyMatrixvector(tri.points[0], triprojected.points[0], m4proj);
            MultiplyMatrixvector(tri.points[1], triprojected.points[1], m4proj);
            MultiplyMatrixvector(tri.points[2], triprojected.points[2], m4proj);
			triTranslated = triRotatedZX;
			triTranslated.points[0].z = triRotatedZX.points[0].z + 20.0f;
			triTranslated.points[1].z = triRotatedZX.points[1].z + 20.0f;
			triTranslated.points[2].z = triRotatedZX.points[2].z + 20.0f;

			// Proyrccion de 3D a 2D
			MultiplyMatrixvector(triTranslated.points[0], triprojected.points[0], m4proj);
			MultiplyMatrixvector(triTranslated.points[1], triprojected.points[1], m4proj);
			MultiplyMatrixvector(triTranslated.points[2], triprojected.points[2], m4proj);
            //escalar la proyeccion
            for (auto& p : triprojected.points)
            {
                p.x = (p.x + 1.0f) * 0.5f * 640.0f;
                p.y = (p.y + 1.0f) * 0.5f * 480.0f;
            }

            DrawTriangle( triprojected.points[0],  triprojected.points[1],  triprojected.points[2], Color::White, window.GetRenderer());
        }
        window.Present();
        timer.Wait();
    }

    return 0;
}

void MultiplyMatrixvector(Vector3 &i, Vector3 &o, Matrix4x4 &m)
{
    o.x = i.x * m.m[0][0] + i.y * m.m[1][0] + i.z*m.m[2][0] + m.m[3][0];
    o.y = i.x * m.m[0][1] + i.y * m.m[1][1] + i.z*m.m[2][1] + m.m[3][1];
    o.z = i.x * m.m[0][2] + i.y * m.m[1][2] + i.z*m.m[2][2] + m.m[3][2];
    float w = i.x * m.m[0][3] + i.y * m.m[1][3] + i.z*m.m[2][3] + m.m[3][3];

    if(w != 0.0f)
    {
        o.x /= w;
        o.y /= w;
        o.z /= w;
    }
}

void DrawTriangle(Vector3 a, Vector3 b, Vector3 c, 
                SDL_Color color, SDL_Renderer* renderer)
{
    if (!renderer) return;
    Vector2 pa(a.x, a.y);
    Vector2 pb(b.x, b.y);
    Vector2 pc(c.x, c.y);

    Line(renderer, color, pa, pb).Draw();
    Line(renderer, color, pb, pc).Draw();
    Line(renderer, color, pc, pa).Draw();
}