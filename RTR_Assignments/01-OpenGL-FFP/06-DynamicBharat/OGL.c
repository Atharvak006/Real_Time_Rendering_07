//Resource Compiler for win32 SDK name is rc.exe
// .c -> .exe and .rc -> .res
// Header Files
#include<windows.h>

// For File* gpFile (for file I/O)
#include<stdio.h> 

#include<stdlib.h> // For exit()

#include<math.h> // For sin(), cos(), atan2()

// OpenGL related Header Files
#include<gl/GL.h>

#include<gl/GLU.h>

// This includes declaration of functions and not their defination.
#include "OGL.h"

#include<MMSystem.h>
#pragma comment(lib,"winmm.lib")

// Link With OpenGl library

#pragma comment(lib,"opengl32.lib")

#pragma comment(lib,"GLU32.lib")

// PNG texture related libraries
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

// MACROS

#define WIN_WIDTH 800
#define WIN_HEIGHT 600

// PLANE RELATED MACROS

// Size of the plane (half width and half height of the jet quad)
#define JET_HALF_W        0.9f
#define JET_HALF_H        0.45f

// Plane movement (x = position along the horizontal line, y = height)
#define PLANE_START_X    -9.0f     
#define PLANE_END_X      12.0f     
#define PLANE_SPEED       0.05f    
#define PLANE_SPACING     1.2f     
#define PLANE_TOP_Y       4.2f     
#define PLANE_IN_X       -6.5f     
#define PLANE_SETTLE_X   -2.0f     
#define PLANE_BREAK_X     3.5f     
#define PLANE_OUT_X       7.0f     

// Tricolor fade in
#define FADE_SPEED  0.02f    // fade added in one frame (0 to 1)

#define PI  3.14159265f

// Catmull-Rom control points for the top plane path.
// The first and last points are repeated to keep the curve at the path ends
GLfloat px[] = {
    PLANE_IN_X,
    PLANE_IN_X,
    PLANE_SETTLE_X,
    PLANE_BREAK_X,
    PLANE_OUT_X,
    PLANE_OUT_X
};

GLfloat py[] = {
    PLANE_TOP_Y,
    PLANE_TOP_Y,
    PLANE_SPACING,
    PLANE_SPACING,
    PLANE_TOP_Y,
    PLANE_TOP_Y
};

int numPoints = 6;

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

GLuint texture_jet;

// Current letter positions
GLfloat letter_B_X  = -8.0f;
GLfloat letter_B_Y  =  0.0f;

GLfloat letter_H_X  = -8.0f;
GLfloat letter_H_Y  =  5.0f;

GLfloat letter_A_X  = -8.0f;
GLfloat letter_A_Y  = -5.0f;

GLfloat letter_R_X  =  8.0f;
GLfloat letter_R_Y  =  5.0f;

GLfloat letter_A2_X =  8.0f;
GLfloat letter_A2_Y = -5.0f;

GLfloat letter_T_X  =  8.0f;
GLfloat letter_T_Y  =  0.0f;


// Final positions
GLfloat posB  = -2.7f;
GLfloat posH  = -1.5f;
GLfloat posA  = -0.25f;
GLfloat posR  =  1.0f;
GLfloat posA2 =  2.25f;
GLfloat posT  =  3.5f;

// Catmull-Rom 
GLfloat letterB_T  = 0.0f;
GLfloat letterH_T  = 0.0f;
GLfloat letterA_T  = 0.0f;
GLfloat letterR_T  = 0.0f;
GLfloat letterA2_T = 0.0f;
GLfloat letterT_T  = 0.0f;

BOOL bLettersColored = FALSE;

// alpha of the tricolour letter that is being drawn (fade in)
GLfloat fLetterAlpha = 1.0f;

// tricolour fade (0 to 1) of every letter : B H A R A T
GLfloat letterFade[6] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

// planes start after all the letters have settled
BOOL bPlanesStarted = FALSE;

// x position of the planes (all three planes fly side by side, so they haveb the same x)
GLfloat planeX = PLANE_START_X;

// height of the tOp plane 
GLfloat planeTop_Y = PLANE_TOP_Y;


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

                    // Our Way       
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
    void loadPNGTexture(GLuint*, const char*);

    // variable declarations;
    PIXELFORMATDESCRIPTOR pfd;
    int iPixelFormatIndex;

    // PlaySound

    PlaySound(TEXT("Song.wav"),NULL,SND_FILENAME | SND_ASYNC | SND_NOSTOP);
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

    glClearColor(0.0f,0.0f,0.0f,1.0f);

    // PNG texture related code

    loadPNGTexture(&texture_jet, "Jet.png");

    // enable texturing
    glEnable(GL_TEXTURE_2D);

    glShadeModel(GL_SMOOTH);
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
 
    gluPerspective(45.0f,(GLfloat)Width / (GLfloat)Height, 0.1f, 100.0f);

}

void DrawB();
void DrawH();
void DrawA();
void DrawR();
void DrawA2();
void DrawT();

// GLfloat posB  = -2.7f;
// GLfloat posH  = -1.5f;
// GLfloat posA  = -0.25f;
// GLfloat posR  = 1.0f;
// GLfloat posA2 = 2.25f;
// GLfloat posT  = 3.5f;

void Saffron(float x, float y, float z)
{
    if(bLettersColored == TRUE){
        glColor4f(1.0f, 0.6f, 0.2f, fLetterAlpha);
    }
    else
    {
       glColor3f(0.55f, 0.55f, 0.55f);
    }

    glVertex3f(x,y,z);
}

void Green(float x, float y, float z)
{
    if(bLettersColored == TRUE)
        glColor4f(0.075f, 0.533f, 0.031f, fLetterAlpha);
    else{
        glColor3f(0.55f, 0.55f, 0.55f);
    }
    glVertex3f(x,y,z);
}

void White(float x, float y, float z)
{
    if(bLettersColored == TRUE){
        glColor4f(1.0f, 1.0f, 1.0f, fLetterAlpha);
    }
    else
        glColor3f(0.55f, 0.55f, 0.55f);

    glVertex3f(x,y,z);
}

void WhiteColor(void)
{
    if(bLettersColored == TRUE){
        glColor4f(1.0f, 1.0f, 1.0f, fLetterAlpha);
    }
    else{
        glColor3f(0.55f, 0.55f, 0.55f);
    }
}

void DrawB()
{
    glPushMatrix();
    glTranslatef(letter_B_X, letter_B_Y, 0.0f);

    // outerLine - Upper
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(0.2,0.0,0.0);
    White(0.4,0.2,0.0);
    Saffron(0.4,0.4,0.0);
    Saffron(0.2,0.6,0.0);
    Saffron(-0.4,0.6,0.0);

    glEnd();

    // outerLine - Lower
    glBegin(GL_POLYGON);

    Green(-0.4,-0.6,0.0);
    Green(-0.2,-0.6,0.0);
    Green(0.2,-0.6,0.0);
    Green(0.4,-0.4,0.0);
    White(0.4,-0.2,0.0);
    White(0.2,0.0,0.0);
    White(-0.4,0.0,0.0);

    glEnd();

    // InnerPart 1
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.4);
    glVertex2f(-0.2,0.2);
    glVertex2f(0.1,0.2);
    glVertex2f(0.2,0.25);
    glVertex2f(0.2,0.35);
    glVertex2f(0.1,0.4);

    glEnd();

    // InnerPart 2
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.2,-0.4);
    glVertex2f(0.1,-0.4);
    glVertex2f(0.2,-0.35);
    glVertex2f(0.2,-0.25);
    glVertex2f(0.1,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawH()
{
    glPushMatrix();
    glTranslatef(letter_H_X, letter_H_Y, 0.0f);

    // LeftPart - Upper
    glBegin(GL_POLYGON);

    Saffron(-0.4,0.6,0.0);
    Saffron(-0.2,0.6,0.0);
    White(-0.2,0.0,0.0);
    White(-0.4,0.0,0.0);

    glEnd();

    // LeftPart - Lower
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(-0.2,0.0,0.0);
    Green(-0.2,-0.6,0.0);
    Green(-0.4,-0.6,0.0);

    glEnd();

    // RightPart - Upper
    glBegin(GL_POLYGON);

    Saffron(0.2,0.6,0.0);
    Saffron(0.4,0.6,0.0);
    White(0.4,0.0,0.0);
    White(0.2,0.0,0.0);

    glEnd();

    // RightPart - Lower
    glBegin(GL_POLYGON);

    White(0.2,0.0,0.0);
    White(0.4,0.0,0.0);
    Green(0.4,-0.6,0.0);
    Green(0.2,-0.6,0.0);

    glEnd();

    // MiddleBar
    WhiteColor();
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.1);
    glVertex2f(0.2,0.1);
    glVertex2f(0.2,-0.1);
    glVertex2f(-0.2,-0.1);

    glEnd();

    glPopMatrix();
}

void DrawA()
{
    glPushMatrix();
    glTranslatef(letter_A_X, letter_A_Y, 0.0f);

    // outerLine - Upper
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(0.4,0.0,0.0);
    Saffron(0.2,0.6,0.0);
    Saffron(-0.2,0.6,0.0);

    glEnd();

    // outerLine - LeftLeg
    glBegin(GL_POLYGON);

    Green(-0.6,-0.6,0.0);
    Green(-0.3,-0.6,0.0);
    White(-0.2,-0.2,0.0);
    White(-0.4,0.0,0.0);

    glEnd();

    // outerLine - MiddleBar
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(-0.2,-0.2,0.0);
    White(0.2,-0.2,0.0);
    White(0.4,0.0,0.0);

    glEnd();

    // outerLine - RightLeg
    glBegin(GL_POLYGON);

    White(0.4,0.0,0.0);
    White(0.2,-0.2,0.0);
    Green(0.3,-0.6,0.0);
    Green(0.6,-0.6,0.0);

    glEnd();

    // InnerPart - Triangle
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(0.0,0.4);
    glVertex2f(-0.1,0.1);
    glVertex2f(0.1,0.1);

    glEnd();

    // InnerPart - Down
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.3,-0.6);
    glVertex2f(0.3,-0.6);
    glVertex2f(0.2,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawR()
{
    glPushMatrix();
    glTranslatef(letter_R_X, letter_R_Y, 0.0f);

    // outerLine - Upper
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(0.2,0.0,0.0);
    White(0.4,0.2,0.0);
    Saffron(0.4,0.4,0.0);
    Saffron(0.2,0.6,0.0);
    Saffron(-0.4,0.6,0.0);

    glEnd();

    // outerLine - MiddleBar
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(0.2,0.0,0.0);
    White(0.05,-0.15,0.0);
    White(-0.2,-0.15,0.0);

    glEnd();

    // outerLine - LeftLeg
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(-0.2,-0.15,0.0);
    Green(-0.2,-0.6,0.0);
    Green(-0.4,-0.6,0.0);

    glEnd();

    // outerLine - RightLeg
    glBegin(GL_POLYGON);

    White(0.2,0.0,0.0);
    Green(0.5,-0.6,0.0);
    Green(0.3,-0.6,0.0);
    White(0.05,-0.15,0.0);

    glEnd();

    // InnerPart
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,0.4);
    glVertex2f(-0.2,0.2);
    glVertex2f(0.1,0.2);
    glVertex2f(0.2,0.25);
    glVertex2f(0.2,0.35);
    glVertex2f(0.1,0.4);

    glEnd();

    glPopMatrix();
}

void DrawA2()
{
    glPushMatrix();
    glTranslatef(letter_A2_X, letter_A2_Y, 0.0f);

    // outerLine - Upper
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(0.4,0.0,0.0);
    Saffron(0.2,0.6,0.0);
    Saffron(-0.2,0.6,0.0);

    glEnd();

    // outerLine - LeftLeg
    glBegin(GL_POLYGON);

    Green(-0.6,-0.6,0.0);
    Green(-0.3,-0.6,0.0);
    White(-0.2,-0.2,0.0);
    White(-0.4,0.0,0.0);

    glEnd();

    // outerLine - MiddleBar
    glBegin(GL_POLYGON);

    White(-0.4,0.0,0.0);
    White(-0.2,-0.2,0.0);
    White(0.2,-0.2,0.0);
    White(0.4,0.0,0.0);

    glEnd();

    // outerLine - RightLeg
    glBegin(GL_POLYGON);

    White(0.4,0.0,0.0);
    White(0.2,-0.2,0.0);
    Green(0.3,-0.6,0.0);
    Green(0.6,-0.6,0.0);

    glEnd();

    // InnerPart - Triangle
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(0.0,0.4);
    glVertex2f(-0.1,0.1);
    glVertex2f(0.1,0.1);

    glEnd();

    // InnerPart - Down
    glColor3f(0,0,0);
    glBegin(GL_POLYGON);

    glVertex2f(-0.2,-0.2);
    glVertex2f(-0.3,-0.6);
    glVertex2f(0.3,-0.6);
    glVertex2f(0.2,-0.2);

    glEnd();

    glPopMatrix();
}

void DrawT()
{
    glPushMatrix();
    glTranslatef(letter_T_X, letter_T_Y, 0.0f);

    // TopPart - HorizontalBar
    glBegin(GL_POLYGON);

    Saffron(-0.4,0.6,0.0);
    Saffron(0.4,0.6,0.0);
    Saffron(0.4,0.4,0.0);
    Saffron(-0.4,0.4,0.0);

    glEnd();

    // MiddlePart - VerticalStem Upper
    glBegin(GL_POLYGON);

    Saffron(-0.1,0.4,0.0);
    Saffron(0.1,0.4,0.0);
    White(0.1,0.0,0.0);
    White(-0.1,0.0,0.0);

    glEnd();

    // MiddlePart - VerticalStem Lower
    glBegin(GL_POLYGON);

    White(-0.1,0.0,0.0);
    White(0.1,0.0,0.0);
    Green(0.1,-0.6,0.0);
    Green(-0.1,-0.6,0.0);

    glEnd();

    glPopMatrix();
}

void loadPNGTexture(GLuint* texture, const char* file)
{
    // variable declarations
    int width;
    int height;
    int nrChannels;

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glGenTextures(1, texture);
    glBindTexture(GL_TEXTURE_2D, *texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    // load data
    unsigned char* data = stbi_load(file, &width, &height, &nrChannels, 0);

    BOOL BResult = FALSE;

    if(data)
    {
        BResult = TRUE;

        fprintf(gpFile, "Width = %d, Height = %d, Channels = %d\n", width, height, nrChannels);
        fflush(gpFile);

        // Create the texture
        if(nrChannels == 4)
        {
            fprintf(gpFile, "Image is RGBA type...\n");

            gluBuild2DMipmaps(GL_TEXTURE_2D, 4, width, height,
                              GL_RGBA, GL_UNSIGNED_BYTE, data);

            glBindTexture(GL_TEXTURE_2D, 0);
        }
        else if(nrChannels == 3)
        {
            fprintf(gpFile, "Image is RGB type...\n");

            gluBuild2DMipmaps(GL_TEXTURE_2D, 3, width, height,
                              GL_RGB, GL_UNSIGNED_BYTE, data);

            glBindTexture(GL_TEXTURE_2D, 0);
        }

        fprintf(gpFile, "Successfully loaded the PNG Texture...\n");
    }
    else
    {
        fprintf(gpFile, "Failed to load the PNG Texture...\n");
    }

    stbi_image_free(data);
}

GLfloat catmullRom(GLfloat p0, GLfloat p1, GLfloat p2, GLfloat p3, GLfloat t)
{
    GLfloat t2 = t * t;
    GLfloat t3 = t2 * t;

    GLfloat answer = 0.5f * (
        (2.0f * p1)
        + (-p0 + p2) * t
        + (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * t2
        + (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * t3
        );

    return answer;
}

// id : 0 = Top plane, 1 = Middle plane, 2 = Bottom plane
void DrawPlane(int id)
{
    // Function declarations
    void texture_png_jet(float, float, GLuint);

    // variable declarations
    GLfloat y = 0.0f;

    //code

    // All three planes fly side by side (same x) : Top plane above, Middle plane in the center, Bottom plane below
    // (planeTop_Y is calculated in update())
    if(id == 0){
        y = planeTop_Y;
    }
    else if(id == 2){
        y = -planeTop_Y;
    }

    // the planes have already flown out of the screen
    if(planeX > PLANE_END_X){
        return;
    }

    glPushMatrix();

    glTranslatef(planeX, y, 0.0f);

    // Jet texture 
    glEnable(GL_TEXTURE_2D);

    glPushMatrix();
    texture_png_jet(JET_HALF_W, JET_HALF_H, texture_jet);
    glPopMatrix();

    glDisable(GL_TEXTURE_2D);

    glPopMatrix();
}

void render(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f,0.0f,-8.0f);

    // Letters : adhi grey, tricolor fade hoto (in bkending) as teh planes pass over them
    glDisable(GL_TEXTURE_2D);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // grey letters
    bLettersColored = FALSE;

    DrawB();
    DrawH();
    DrawA();
    DrawR();
    DrawA2();
    DrawT();

    bLettersColored = TRUE;

    if(letterFade[0] > 0.0f)
    {
        fLetterAlpha = letterFade[0];
        DrawB();
    }

    if(letterFade[1] > 0.0f)
    {
        fLetterAlpha = letterFade[1];
        DrawH();
    }

    if(letterFade[2] > 0.0f)
    {
        fLetterAlpha = letterFade[2];
        DrawA();
    }

    if(letterFade[3] > 0.0f)
    {
        fLetterAlpha = letterFade[3];
        DrawR();
    }

    if(letterFade[4] > 0.0f)
    {
        fLetterAlpha = letterFade[4];
        DrawA2();
    }

    if(letterFade[5] > 0.0f)
    {
        fLetterAlpha = letterFade[5];
        DrawT();
    }

    //Planes : bottom, top and then middle
    if(bPlanesStarted == TRUE)
    {
        DrawPlane(2);
        DrawPlane(0);
        DrawPlane(1);
    }

    SwapBuffers(ghdc);
}
void update(void)
{
    GLfloat speed = 0.02f;
    GLfloat t;
    GLfloat startX, startY, endX, endY;
    GLfloat p0, p1, p2, p3;
    GLfloat letterPos[6];
    int i;
    int i0, i1, i2, i3;
    int segments = 1000;

    // B - Left to Right mhanje from -ve to +ve side
    if(letterB_T < 1.0f)
    {
        letterB_T = letterB_T + (speed / 5.3f);

        if(letterB_T >= 1.0f)
        {
            letterB_T = 1.0f;
            letter_B_X = posB;
            letter_B_Y = 0.0f;
        }
        else
        {
            t = letterB_T;

            startX = -8.0f;
            startY = 0.0f;
            endX = posB;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_B_X = catmullRom(p0, p1, p2, p3, t);

            p0 = startY - (endY - startY);
            p1 = startY;
            p2 = endY;
            p3 = endY + (endY - startY);
            letter_B_Y = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // H starts only after B reaches its final position
    else if(letterH_T < 1.0f)
    {
        letterH_T = letterH_T + (speed / 6.5f);

        if(letterH_T >= 1.0f)
        {
            letterH_T = 1.0f;
            letter_H_X = posH;
            letter_H_Y = 0.0f;
        }
        else
        {
            t = letterH_T;

            startX = -8.0f;
            startY = 5.0f;
            endX = posH;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_H_X = catmullRom(p0, p1, p2, p3, t);

            p0 = startY - (endY - startY);
            p1 = startY;
            p2 = endY;
            p3 = endY + (endY - startY);
            letter_H_Y = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // First A starts only after H reaches its final position
    else if(letterA_T < 1.0f)
    {
        letterA_T = letterA_T + (speed / 7.75f);

        if(letterA_T >= 1.0f)
        {
            letterA_T = 1.0f;
            letter_A_X = posA;
            letter_A_Y = 0.0f;
        }
        else
        {
            t = letterA_T;

            startX = -8.0f;
            startY = -5.0f;
            endX = posA;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_A_X = catmullRom(p0, p1, p2, p3, t);

            p0 = startY - (endY - startY);
            p1 = startY;
            p2 = endY;
            p3 = endY + (endY - startY);
            letter_A_Y = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // R starts only after the first A reaches its gfinal position
    else if(letterR_T < 1.0f)
    {
        letterR_T = letterR_T + (speed / 7.0f);

        if(letterR_T >= 1.0f)
        {
            letterR_T = 1.0f;
            letter_R_X = posR;
            letter_R_Y = 0.0f;
        }
        else
        {
            t = letterR_T;

            startX = 8.0f;
            startY = 5.0f;
            endX = posR;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_R_X = catmullRom(p0, p1, p2, p3, t);

            p0 = startY - (endY - startY);
            p1 = startY;
            p2 = endY;
            p3 = endY + (endY - startY);
            letter_R_Y = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // Second A starts only after R reaches its final position
    else if(letterA2_T < 1.0f)
    {
        letterA2_T = letterA2_T + (speed / 5.75f);

        if(letterA2_T >= 1.0f)
        {
            letterA2_T = 1.0f;
            letter_A2_X = posA2;
            letter_A2_Y = 0.0f;
        }
        else
        {
            t = letterA2_T;

            startX = 8.0f;
            startY = -5.0f;
            endX = posA2;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_A2_X = catmullRom(p0, p1, p2, p3, t);

            p0 = startY - (endY - startY);
            p1 = startY;
            p2 = endY;
            p3 = endY + (endY - startY);
            letter_A2_Y = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // T starts only after the second A reaches its final position.
    else if(letterT_T < 1.0f)
    {
        letterT_T = letterT_T + (speed / 4.5f);

        if(letterT_T >= 1.0f)
        {
            letterT_T = 1.0f;
            letter_T_X = posT;
        }
        else
        {
            t = letterT_T;

            startX = 8.0f;
            startY = 0.0f;
            endX = posT;
            endY = 0.0f;

            p0 = startX - (endX - startX);
            p1 = startX;
            p2 = endX;
            p3 = endX + (endX - startX);
            letter_T_X = catmullRom(p0, p1, p2, p3, t);
        }
    }

    // Start the planes after all letters have aRrived
    if(letterB_T == 1.0f && letterH_T == 1.0f &&
       letterA_T == 1.0f && letterR_T == 1.0f &&
       letterA2_T == 1.0f && letterT_T == 1.0f)
    {
        bPlanesStarted = TRUE;
    }

    // Planes
    if(bPlanesStarted == TRUE)
    {
        // All three planes move together (side by side).\
        // move karat raha jo pariyant screen chya baher jat nai
        if(planeX < PLANE_END_X)
            planeX = planeX + PLANE_SPEED;

        // Height of the top plane : Catmull-Rom curve through the control points px[] and py[]
        if(planeX <= px[0] || planeX >= px[numPoints - 1])
        {
            planeTop_Y = PLANE_TOP_Y;
        }
        else
        {
        
            i1 = 0;

            while(planeX > px[i1 + 1])
                i1 = i1 + 1;

            i0 = i1 - 1;
            i2 = i1 + 1;
            i3 = i1 + 2;

            if(i0 < 0)
                i0 = 0;

            if(i3 > numPoints - 1)
                i3 = numPoints - 1;

            for(int j = 0; j <= segments; j++)
            {
                float t;
                float x;
                float y;

                t = (float)j / (float)segments;

                x = catmullRom(px[i0], px[i1], px[i2], px[i3], t);
                y = catmullRom(py[i0], py[i1], py[i2], py[i3], t);

                if(x >= planeX)
                {
                    planeTop_Y = y;
                    break;
                }
            }
        }

        // Tricolour fade in : mhanje plane tya letter var na pass zhalya nantar color change hoil
        letterPos[0] = posB;
        letterPos[1] = posH;
        letterPos[2] = posA;
        letterPos[3] = posR;
        letterPos[4] = posA2;
        letterPos[5] = posT;

        for(i = 0; i < 6; i++)
        {
            if(planeX >= letterPos[i])
            {
                letterFade[i] = letterFade[i] + FADE_SPEED;

                if(letterFade[i] > 1.0f){
                    letterFade[i] = 1.0f;
                }
            }
        }
    }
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

    // delete PNG texture

    if(texture_jet)
    {
        glDeleteTextures(1, &texture_jet);
        texture_jet = 0;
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

                                // width      height
void texture_png_jet(float hSize, float vSize, GLuint image)
{
    // code

    // enable the blending so the transparent part of the PNG is not drawn
    glEnable(GL_BLEND);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glScalef(hSize, vSize, 1.0f);

    // full opacity (the reference used 0.5 here, which makes the image half transparent)
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBindTexture(GL_TEXTURE_2D, image);

    // Draw the jet as a texture on a quad
    // (stb_image gives the top row first, so the top vertices use t = 0 to keep the image upright)
    glBegin(GL_QUADS);

    glTexCoord2f(1.0f, 0.0f);
    glVertex3f( 1.0f,  1.0f,  0.0f);

    glTexCoord2f(0.0f, 0.0f);
    glVertex3f(-1.0f,  1.0f,  0.0f);

    glTexCoord2f(0.0f, 1.0f);
    glVertex3f(-1.0f, -1.0f,  0.0f);

    glTexCoord2f(1.0f, 1.0f);
    glVertex3f( 1.0f, -1.0f,  0.0f);

    glEnd();

    // Unbind the texture
    glBindTexture(GL_TEXTURE_2D, 0);

    // disable blending
    glDisable(GL_BLEND);
}