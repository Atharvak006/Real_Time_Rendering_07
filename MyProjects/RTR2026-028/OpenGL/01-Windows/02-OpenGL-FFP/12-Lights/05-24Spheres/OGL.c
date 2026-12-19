//Resource Compiler for win32 SDK name is rc.exe
// .c -> .exe and .rc -> .res
// Header Files
#include<windows.h>

// For File* gpFile (for file I/O)
#include<stdio.h> 

#include<stdlib.h> // For exit()

// OpenGL related Header Files
#include<gl/GL.h>

#include<gl/GLU.h>

// This includes declaration of functions and not their defination.
#include "OGL.h"

// Link With OpenGl library

#pragma comment(lib,"opengl32.lib")

#pragma comment(lib,"GLU32.lib")

// MACROS

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

LRESULT CALLBACK WndProc(HWND,UINT,WPARAM,LPARAM);

// GLOBAL VARIABLE DECLARATIONS

FILE *gpFile = NULL;

HWND ghwnd = NULL;
HDC ghdc = NULL;
HGLRC ghrc = NULL;
BOOL bFullScreen = FALSE;
DWORD dwStyle;
WINDOWPLACEMENT wpPrev;

BOOL bActiveWindow = FALSE;
BOOL bEscapeKeyIsPressed = FALSE;

GLfloat anglePyramid = 0.0f;
GLfloat angleCube = 0.0f;

// GLU sphere
GLUquadric *quadric = NULL;

// Light related variables
// white light
BOOL bLight = FALSE;
GLfloat lightAmbient[] = {0.0,0.0,0.0,1.0};
GLfloat lightDiffuse[] = {1.0,1.0,1.0,1.0};
GLfloat lightSpecular[] = {1.0f,1.0f,1.0f,1.0f};
GLfloat lightPosition[] = {0.0,0.0,0.0f,1.0};

GLfloat lightModelAmbient[] = {0.2,0.2,0.2,1.0};
GLfloat lightModelLocalView[] = {0.0f};

GLfloat angleForXRotation = 0.0f;
GLfloat angleForYRotation = 0.0f;
GLfloat angleForZRotation = 0.0f;
GLint keyPressed = 0;


int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpszCmdLine, int iCmdShow)
{
    // Protype (function declarations)

    int initialize(void);
    void render(void);
    void update(void);
    void Uninitialize(void);

    //Variable Declarations
    WNDCLASSEX wndclass;  // Newly added
    HWND hwnd = NULL;
    MSG msg;
    TCHAR szAppName[] = TEXT("RTR7_ARK");
    BOOL bDone = FALSE;

    // Create Log File
    gpFile = fopen("Log.txt","w");

    if(gpFile == NULL)
    {
        MessageBox(NULL,TEXT("Log Creation Failed"), TEXT("ERROR"), MB_OK);
        exit (0);
    }
    else
    {
        fprintf(gpFile,"Program Started Successfully\n");   
    }

    // Code
    // WNDCLASSEX structure initialization.
    wndclass.cbSize = sizeof(WNDCLASSEX);
    wndclass.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wndclass.cbClsExtra = 0;
    wndclass.cbWndExtra = 0;
    wndclass.lpfnWndProc = WndProc;
    wndclass.hInstance = hInstance;
    wndclass.hbrBackground = (HBRUSH)GetStockObject(WHITE_BRUSH);
    wndclass.hIcon = LoadIcon(hInstance,MAKEINTRESOURCE(MYICON));
    wndclass.hCursor = LoadCursor(NULL,IDC_ARROW);
    wndclass.lpszClassName = szAppName;
    wndclass.lpszMenuName = NULL; 
    wndclass.hIconSm = LoadIcon(hInstance,MAKEINTRESOURCE(MYICON)); 

    // Register Above WNDCLASS
    RegisterClassEx(&wndclass);

    // Centering
    // Count of x Screen(CXSCREEN)
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    // Create The window
    hwnd = CreateWindowEx(WS_EX_APPWINDOW,
                        szAppName,
                        TEXT("ATHARVA RAHUL KSHIRSAGAR"), // Name in the caption bar
                        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_VISIBLE, // Window style ()
                        screenWidth/2 - WIN_WIDTH/2,
                        screenHeight/2 - WIN_HEIGHT/2,
                        WIN_WIDTH,
                        WIN_HEIGHT,
                        NULL,
                        NULL,
                        hInstance,
                        NULL);

    // Set global Window handle

    ghwnd = hwnd;

    int iResult = initialize();

    if(iResult != 0)
    {
        fprintf(gpFile,"ARK: WinMain: Initialize function failed");
        DestroyWindow(hwnd);
        hwnd = NULL;
    }
    else
    {
        fprintf(gpFile,"ARK: WinMain: Initialize function Succeeded");
    }

    // Show Window
    ShowWindow(hwnd,iCmdShow);

    // Update the window to paint its background.
    UpdateWindow(hwnd);

    SetForegroundWindow(hwnd);
    SetFocus(hwnd);

    // Game loop
    while(bDone == FALSE)
    {
        if(PeekMessage(&msg,NULL,0,0,PM_REMOVE))
        {
            if(msg.message == WM_QUIT)
            {
                bDone = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {
            if(bActiveWindow == TRUE)
            {
                if(bEscapeKeyIsPressed == TRUE)
                {
                    bDone = TRUE;
                }
                //render
                render();

                //update
                update();
            }
        }        
    }

    // unintitialize;

    Uninitialize();
    
    return ((int)msg.wParam);

}

LRESULT CALLBACK WndProc(HWND hwnd, UINT iMsg, WPARAM wParam, LPARAM lParam)
{
    // Function declarations
    void resize(int,int);
    void Uninitialize(void);
    void ToggleFullScreen(void);

    // Code
    switch(iMsg)
    {
        case WM_CREATE:
            memset(&wpPrev,0,sizeof(WINDOWPLACEMENT));
            wpPrev.length = sizeof(WINDOWPLACEMENT);
            break;

        case WM_SETFOCUS:
            bActiveWindow = TRUE;
            break;
            
        case WM_KILLFOCUS:
            bActiveWindow = FALSE;
            break;
            
        case WM_SIZE:
            resize(LOWORD(lParam), HIWORD(lParam));
            break;

        case WM_KEYDOWN:
            switch(wParam)
            {
                case VK_ESCAPE:
                    bEscapeKeyIsPressed = TRUE;
                    break;
                
                default:
                    break;
            }
            break;

        case WM_CHAR:
            switch(wParam)
            {
                case 'F':
                case 'f':
                    // Optimised way:
                    // ToggleFullScreen();
                    // bFullScreen = !bFullScreen;

                    // Our Way.
                    if(bFullScreen == FALSE)
                    {
                        ToggleFullScreen();
                        bFullScreen = TRUE;
                    }   
                    else 
                    {
                        ToggleFullScreen();
                        bFullScreen = FALSE;
                    }
                    break;
                case 'L':
                case 'l':
                    if(bLight == FALSE)
                    {
                        bLight = TRUE;
                        glEnable(GL_LIGHTING);
                    }
                    else 
                    {
                        bLight = FALSE;
                        glDisable(GL_LIGHTING);
                    }
                    break;

                case 'X':
                case 'x':
                    // reset
                    angleForXRotation = 0.0f;
                    keyPressed = 1;

                    break;
                    
                case 'Y':
                case 'y':
                    // reset
                    angleForYRotation = 0.0f;
                    keyPressed = 2;

                    break;

                case 'Z':
                case 'z':
                    // reset
                    angleForZRotation = 0.0f;
                    keyPressed = 3;

                    break;
            
                default:
                    break;
            }
            break;

        case WM_CLOSE:
            Uninitialize();
            break;

        case WM_DESTROY:
            PostQuitMessage(100);
            break;

        default:
            break;
    }

    return (DefWindowProc(hwnd,iMsg,wParam,lParam));
}


void ToggleFullScreen(void)
{
    // Variable Declarations
    MONITORINFO mi;

    // code
    if(bFullScreen == FALSE)
    {
        dwStyle = GetWindowLong(ghwnd, GWL_STYLE);

        if(dwStyle & WS_OVERLAPPEDWINDOW)
        {
            memset(&mi,0,sizeof(MONITORINFO));
            mi.cbSize = sizeof(MONITORINFO);

            if(GetWindowPlacement(ghwnd,&wpPrev) && GetMonitorInfo(MonitorFromWindow(ghwnd,MONITORINFOF_PRIMARY), &mi))
            {
                SetWindowLong(ghwnd,GWL_STYLE, dwStyle & ~WS_OVERLAPPEDWINDOW);
                SetWindowPos(ghwnd,HWND_TOP, mi.rcMonitor.left, mi.rcMonitor.top, mi.rcMonitor.right - mi.rcMonitor.left, mi.rcMonitor.bottom - mi.rcMonitor.top, SWP_NOZORDER | SWP_FRAMECHANGED);
            }
        }

        ShowCursor(FALSE);
    }

    else
    {
        SetWindowLong(ghwnd,GWL_STYLE, dwStyle | WS_OVERLAPPEDWINDOW);
        SetWindowPlacement(ghwnd, &wpPrev);
        SetWindowPos(ghwnd, HWND_TOP, 0,0,0,0,SWP_NOMOVE | SWP_NOSIZE | SWP_NOOWNERZORDER | SWP_NOZORDER | SWP_FRAMECHANGED);
        ShowCursor(TRUE);
    }
}

int initialize(void)
{
    //Function declarations;
    void resize(int ,int);

    // variable declarations;
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    // In win32 similar to memset there is another function as:
    //    ZeroMemory(void *, size_t);

    //code
    memset(&pfd,0,sizeof(PIXELFORMATDESCRIPTOR));
    
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1; // Convention
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cRedBits = 8;
    pfd.cGreenBits = 8;
    pfd.cBlueBits = 8;
    pfd.cAlphaBits = 0;
    pfd.cDepthBits = 32;

    ghdc = GetDC(ghwnd);

    if(ghdc == NULL)
    {
        return -1;
    }

    iPixelFormatIndex = ChoosePixelFormat(ghdc,&pfd); // Index is 1 based not 0 based

    if(iPixelFormatIndex == 0)
    {
        return -2;
    }

    if(SetPixelFormat(ghdc,iPixelFormatIndex,&pfd) == FALSE)
    {
        return -3;
    }

    ghrc = wglCreateContext(ghdc);

    if(ghrc == NULL)
    {
        return -4;
    }

    if(wglMakeCurrent(ghdc,ghrc) == FALSE)
    {
        return -5;
    }

    // Enable depth
    glShadeModel(GL_SMOOTH);
    glClearDepth(1.0f);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL); // Less than equal
    // Depth buffer madhe 1 bhar , nantr jevha draw suru hoil tevha tyat test kar...
    glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST);

    glEnable(GL_AUTO_NORMAL);
    glEnable(GL_NORMALIZE);

    // Set Light Properties and enable the light
    glLightfv(GL_LIGHT0,GL_AMBIENT,lightAmbient);
    glLightfv(GL_LIGHT0,GL_DIFFUSE,lightDiffuse);
    glLightfv(GL_LIGHT0,GL_SPECULAR,lightSpecular);
    glLightfv(GL_LIGHT0,GL_POSITION,lightPosition);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,lightModelAmbient);
    glLightModelfv(GL_LIGHT_MODEL_LOCAL_VIEWER,lightModelLocalView);
    glEnable(GL_LIGHT0);

    // Initialize GLU quadric for sphere
    quadric = gluNewQuadric();
    if(quadric == NULL)
    {
        return -6;
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glClearColor(0.25f,0.25f,0.25f,1.0f); // dark grey
    // Warm Up Resize;
    resize(WIN_WIDTH,WIN_HEIGHT);

    return 0;
}

void resize(int Width, int Height)
{
    //code
    if (Height <= 0)
        Height = 1;

    glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glViewport(0, 0, (GLsizei)Width, (GLsizei)Height);
    
    // orthographic prjection

    if(Width <= Height)
    {
        glOrtho(0.0f,15.5f,0.0f*(GLfloat)Height/(GLfloat)Width,15.5f * (GLfloat)Height/(GLfloat)Width, -10.0f, 10.0f);
    }
    else
    {
        glOrtho(0.0f * (GLfloat)Width/(GLfloat)Height, 15.5f * (GLfloat)Width/(GLfloat)Height, 0.0f,15.5f, -10.0f,10.0f);
    }
}

void render(void)
{
    void drawSpheres(void);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if(keyPressed == 1)
    {
        // X axis rotation
        glRotatef(angleForXRotation,1.0f,0.0f,0.0f);
        lightPosition[1] = angleForXRotation;
    }
    else if(keyPressed == 2)
    {
        // Y rotation
        glRotatef(angleForYRotation,0.0,1.0f,0.0f);
        lightPosition[2] = angleForYRotation;
    }
    else if(keyPressed == 3)
    {
        // z rotation
        glRotatef(angleForZRotation,0.0f,0.0f,1.0f);
        lightPosition[0] = angleForZRotation;
    }
    
    glLightfv(GL_LIGHT0,GL_POSITION,lightPosition);

    // above transformation where for light and below for sphere, hence again loadidentity.
    
    glLoadIdentity();

    // draw 24 spheres

    drawSpheres();

    // gluLookAt(0.0, 0.0, 5.0,
    //           0.0, 0.0, 0.0,
    //           0.0, 1.0, 0.0);

    SwapBuffers(ghdc);
}

void drawSpheres()
{
    // code
    // material related variables
    GLfloat materialAmbient[4];
    GLfloat materialDiffuse[4];
    GLfloat materialSpecular[4];
    GLfloat materialShinyness;

    // ***** 1st sphere on 1st column, emerald *****
    // ambient material
    materialAmbient[0] = 0.0215; // r
    materialAmbient[1] = 0.1745; // g
    materialAmbient[2] = 0.0215; // b
    materialAmbient[3] = 1.0f;   // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.07568; // r
    materialDiffuse[1] = 0.61424; // g
    materialDiffuse[2] = 0.07568; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.633;    // r
    materialSpecular[1] = 0.727811; // g
    materialSpecular[2] = 0.633;    // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    //for translate x increase -> 6 y increase by -> 2.5
    // y -> decrease for  ie 11.5
    // ***** 2nd sphere on 1st column, jade *****
    // ambient material
    materialAmbient[0] = 0.135;  // r
    materialAmbient[1] = 0.2225; // g
    materialAmbient[2] = 0.1575; // b
    materialAmbient[3] = 1.0f;   // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.54; // r
    materialDiffuse[1] = 0.89; // g
    materialDiffuse[2] = 0.63; // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.316228; // r
    materialSpecular[1] = 0.316228; // g
    materialSpecular[2] = 0.316228; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 3rd sphere on 1st column, obsidian
    // ambient material
    materialAmbient[0] = 0.05375; // r
    materialAmbient[1] = 0.05;    // g
    materialAmbient[2] = 0.06625; // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.18275; // r
    materialDiffuse[1] = 0.17;    // g
    materialDiffuse[2] = 0.22525; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.332741; // r
    materialSpecular[1] = 0.328634; // g
    materialSpecular[2] = 0.346435; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.3 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 4th sphere on 1st column, pearl
    // ambient material
    materialAmbient[0] = 0.25;    // r
    materialAmbient[1] = 0.20725; // g
    materialAmbient[2] = 0.20725; // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 1.0;   // r
    materialDiffuse[1] = 0.829; // g
    materialDiffuse[2] = 0.829; // b
    materialDiffuse[3] = 1.0f;  // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.296648; // r
    materialSpecular[1] = 0.296648; // g
    materialSpecular[2] = 0.296648; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.088 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 5th sphere on 1st column, ruby
    // ambient material
    materialAmbient[0] = 0.1745;  // r
    materialAmbient[1] = 0.01175; // g
    materialAmbient[2] = 0.01175; // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.61424; // r
    materialDiffuse[1] = 0.04136; // g
    materialDiffuse[2] = 0.04136; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.727811; // r
    materialSpecular[1] = 0.626959; // g
    materialSpecular[2] = 0.626959; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 6th sphere on 1st column, turquoise
    // ambient material
    materialAmbient[0] = 0.1;     // r
    materialAmbient[1] = 0.18725; // g
    materialAmbient[2] = 0.1745;  // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.396;   // r
    materialDiffuse[1] = 0.74151; // g
    materialDiffuse[2] = 0.74151; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.297254; // r
    materialSpecular[1] = 0.30829;  // g
    materialSpecular[2] = 0.306678; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(1.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 1st sphere on 2nd column, brass
    // ambient material
    materialAmbient[0] = 0.329412; // r
    materialAmbient[1] = 0.223529; // g
    materialAmbient[2] = 0.027451; // b
    materialAmbient[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.780392; // r
    materialDiffuse[1] = 0.568627; // g
    materialDiffuse[2] = 0.113725; // b
    materialDiffuse[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.992157; // r
    materialSpecular[1] = 0.941176; // g
    materialSpecular[2] = 0.807843; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.21794872 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 2nd sphere on 2nd column, bronze
    // ambient material
    materialAmbient[0] = 0.2125; // r
    materialAmbient[1] = 0.1275; // g
    materialAmbient[2] = 0.054;  // b
    materialAmbient[3] = 1.0f;   // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.714;   // r
    materialDiffuse[1] = 0.4284;  // g
    materialDiffuse[2] = 0.18144; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.393548; // r
    materialSpecular[1] = 0.271906; // g
    materialSpecular[2] = 0.166721; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.2 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 3rd sphere on 2nd column, chrome
    // ambient material
    materialAmbient[0] = 0.25; // r
    materialAmbient[1] = 0.25; // g
    materialAmbient[2] = 0.25; // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.4;  // r
    materialDiffuse[1] = 0.4;  // g
    materialDiffuse[2] = 0.4;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.774597; // r
    materialSpecular[1] = 0.774597; // g
    materialSpecular[2] = 0.774597; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.6 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 4th sphere on 2nd column, copper
    // ambient material
    materialAmbient[0] = 0.19125; // r
    materialAmbient[1] = 0.0735;  // g
    materialAmbient[2] = 0.0225;  // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.7038;  // r
    materialDiffuse[1] = 0.27048; // g
    materialDiffuse[2] = 0.0828;  // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.256777; // r
    materialSpecular[1] = 0.137622; // g
    materialSpecular[2] = 0.086014; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.1 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 5th sphere on 2nd column, gold
    // ambient material
    materialAmbient[0] = 0.24725; // r
    materialAmbient[1] = 0.1995;  // g
    materialAmbient[2] = 0.1995;  // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.75164; // r
    materialDiffuse[1] = 0.60648; // g
    materialDiffuse[2] = 0.22648; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.628281; // r
    materialSpecular[1] = 0.555802; // g
    materialSpecular[2] = 0.366065; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.4 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 6th sphere on 2nd column, silver
    // ambient material
    materialAmbient[0] = 0.19225; // r
    materialAmbient[1] = 0.19225; // g
    materialAmbient[2] = 0.19225; // b
    materialAmbient[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.50754; // r
    materialDiffuse[1] = 0.50754; // g
    materialDiffuse[2] = 0.50754; // b
    materialDiffuse[3] = 1.0f;    // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.508273; // r
    materialSpecular[1] = 0.508273; // g
    materialSpecular[2] = 0.508273; // b
    materialSpecular[3] = 1.0f;     // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.4 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(7.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 1st sphere on 3rd column, black
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.01; // r
    materialDiffuse[1] = 0.01; // g
    materialDiffuse[2] = 0.01; // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.50; // r
    materialSpecular[1] = 0.50; // g
    materialSpecular[2] = 0.50; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 2nd sphere on 3rd column, cyan
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.1;  // g
    materialAmbient[2] = 0.06; // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.0;        // r
    materialDiffuse[1] = 0.50980392; // g
    materialDiffuse[2] = 0.50980392; // b
    materialDiffuse[3] = 1.0f;       // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.50196078; // r
    materialSpecular[1] = 0.50196078; // g
    materialSpecular[2] = 0.50196078; // b
    materialSpecular[3] = 1.0f;       // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 3rd sphere on 3rd column, green
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.1;  // r
    materialDiffuse[1] = 0.35; // g
    materialDiffuse[2] = 0.1;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.45; // r
    materialSpecular[1] = 0.55; // g
    materialSpecular[2] = 0.45; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 4th sphere on 3rd column, red
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.5;  // r
    materialDiffuse[1] = 0.0;  // g
    materialDiffuse[2] = 0.0;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.7;  // r
    materialSpecular[1] = 0.6;  // g
    materialSpecular[2] = 0.6;  // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 5th sphere on 3rd column, white
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.55; // r
    materialDiffuse[1] = 0.55; // g
    materialDiffuse[2] = 0.55; // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.70; // r
    materialSpecular[1] = 0.70; // g
    materialSpecular[2] = 0.70; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 6th sphere on 3rd column, yellow plastic
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.5;  // r
    materialDiffuse[1] = 0.5;  // g
    materialDiffuse[2] = 0.0;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.60; // r
    materialSpecular[1] = 0.60; // g
    materialSpecular[2] = 0.50; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.25 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(13.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 1st sphere on 4th column, black
    // ambient material
    materialAmbient[0] = 0.02; // r
    materialAmbient[1] = 0.02; // g
    materialAmbient[2] = 0.02; // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.01; // r
    materialDiffuse[1] = 0.01; // g
    materialDiffuse[2] = 0.01; // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.4;  // r
    materialSpecular[1] = 0.4;  // g
    materialSpecular[2] = 0.4;  // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 14.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 2nd sphere on 4th column, cyan
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.05; // g
    materialAmbient[2] = 0.05; // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.4;  // r
    materialDiffuse[1] = 0.5;  // g
    materialDiffuse[2] = 0.5;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.04; // r
    materialSpecular[1] = 0.7;  // g
    materialSpecular[2] = 0.7;  // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 11.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 3rd sphere on 4th column, green
    // ambient material
    materialAmbient[0] = 0.0;  // r
    materialAmbient[1] = 0.05; // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.4;  // r
    materialDiffuse[1] = 0.5;  // g
    materialDiffuse[2] = 0.4;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.04; // r
    materialSpecular[1] = 0.7;  // g
    materialSpecular[2] = 0.04; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 9.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 4th sphere on 4th column, red
    // ambient material
    materialAmbient[0] = 0.05; // r
    materialAmbient[1] = 0.0;  // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.5;  // r
    materialDiffuse[1] = 0.4;  // g
    materialDiffuse[2] = 0.4;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.7;  // r
    materialSpecular[1] = 0.04; // g
    materialSpecular[2] = 0.04; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 6.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 5th sphere on 4th column, white
    // ambient material
    materialAmbient[0] = 0.05; // r
    materialAmbient[1] = 0.05; // g
    materialAmbient[2] = 0.05; // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.5;  // r
    materialDiffuse[1] = 0.5;  // g
    materialDiffuse[2] = 0.5;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.7;  // r
    materialSpecular[1] = 0.7;  // g
    materialSpecular[2] = 0.7;  // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 4.0f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

    // 6th sphere on 4th column, yellow rubber
    // ambient material
    materialAmbient[0] = 0.05; // r
    materialAmbient[1] = 0.05; // g
    materialAmbient[2] = 0.0;  // b
    materialAmbient[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_AMBIENT, materialAmbient);

    // diffuse material
    materialDiffuse[0] = 0.5;  // r
    materialDiffuse[1] = 0.5;  // g
    materialDiffuse[2] = 0.4;  // b
    materialDiffuse[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_DIFFUSE, materialDiffuse);

    // specular material
    materialSpecular[0] = 0.7;  // r
    materialSpecular[1] = 0.7;  // g
    materialSpecular[2] = 0.04; // b
    materialSpecular[3] = 1.0f; // a
    glMaterialfv(GL_FRONT, GL_SPECULAR, materialSpecular);

    // shininess
    materialShinyness = 0.078125 * 128;
    glMaterialf(GL_FRONT, GL_SHININESS, materialShinyness);

    // geometry
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glTranslatef(19.5f, 1.5f, 0.0f);
    gluSphere(quadric, 1.0f, 30, 30);

}

void update(void)
{
    //code
    if(keyPressed == 1)
    {
        angleForXRotation = angleForXRotation + 1.0f;
    }
    else if(keyPressed == 2)
    {
        angleForYRotation = angleForYRotation + 1.0f;
    }
    else if(keyPressed == 3)
    {
        angleForZRotation = angleForZRotation + 1.0f;
    }
    
    // in orthographic projection side effect is there is hickup while doing angleRotation = 0.0f, hence no need of resetting it


}

void Uninitialize(void)
{
    //code

    // If exitingfrom full screen first restore;

    if(bFullScreen == TRUE)
    {
        ToggleFullScreen();
        bFullScreen = FALSE;
    }

    // Delete GLU quadric
    if(quadric)
    {
        gluDeleteQuadric(quadric);
        quadric = NULL;
    }

    // first check the current context and if it then unmake it

    if(wglGetCurrentContext() == ghrc)
    {
        wglMakeCurrent(NULL,NULL);
    }

    // Now destroy the rendering context
    if(ghrc)
    {
        wglDeleteContext(ghrc);
        ghrc = NULL;
    }

    // Destroy/Release the device context

    if(ghdc)
    {
        ReleaseDC(ghwnd,ghdc);
        ghwnd = NULL;
    }
    
    //Destroy Window

    if(ghwnd)
    {
        DestroyWindow(ghwnd);
        ghwnd = NULL;
    }

    // Close Log File
    if(gpFile)
    {
        fprintf(gpFile,"Program Terminated Successfully\n");
        fclose(gpFile);
        gpFile = NULL;
    } 
}