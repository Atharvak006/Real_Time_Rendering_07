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
    void printGLInfo();
    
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

    //glClearColor(0.0f,0.0f,1.0f,1.0f);
    glClearColor(0.0f,0.0f,0.0f,1.0f);

    printGLInfo();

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

void printGLInfo(void)
{
    //code
    fprintf(gpFile,"OpenGL Vendor: %s\n",glGetString(GL_VENDOR));
    fprintf(gpFile,"OpenGL Renderer: %s\n",glGetString(GL_RENDERER));
    fprintf(gpFile,"OpenGL Version: %s\n",glGetString(GL_VERSION));

}


void render(void)
{
    //code                       
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f,0.0f,-5.0f);
    

    // ============================================================
    // DOT MATRIX
    // ============================================================

    glPushMatrix();
    glTranslatef(-1.7f, 0.8f, 0.0f);

    glPointSize(5.0f);

    glBegin(GL_POINTS);
    glColor3f(1.0f, 1.0f, 1.0f);

    GLfloat startx = -0.45f;
    GLfloat starty = 0.45f;
    GLfloat gap = 0.3f;

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            GLfloat x = startx + col * gap;
            GLfloat y = starty - row * gap;

            glVertex3f(x, y, 0.0f);
        }
    }

    glEnd();
    glPopMatrix();


    // ============================================================
    // TRIANGLE MATRIX
    // ============================================================

    glPushMatrix();

    glTranslatef(0.0f, 0.8f, 0.0f);

    GLfloat tstartX = -0.45f;
    GLfloat tstartY = 0.45f;
    GLfloat tgap = 0.3f;

    glColor3f(1.0f, 1.0f, 1.0f);

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            GLfloat x = tstartX + col * tgap;
            GLfloat y = tstartY - row * tgap;

            glBegin(GL_LINE_LOOP);

            glVertex3f(x, y - tgap, 0.0f);
            glVertex3f(x, y, 0.0f);
            glVertex3f(x + tgap, y, 0.0f);

            glEnd();
        }
    }

    glPopMatrix();


    // ============================================================
    // SQUARE MATRIX
    // ============================================================

    glPushMatrix();

    glTranslatef(1.7f, 0.8f, 0.0f);

    GLfloat sstartX = -0.45f;
    GLfloat sstartY = 0.45f;
    GLfloat sgap = 0.3f;

    glColor3f(1.0f, 1.0f, 1.0f);

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            GLfloat x = sstartX + col * sgap;
            GLfloat y = sstartY - row * sgap;

            glBegin(GL_LINE_LOOP);

            glVertex3f(x, y - sgap, 0.0f);
            glVertex3f(x, y, 0.0f);
            glVertex3f(x + sgap, y, 0.0f);
            glVertex3f(x + sgap, y - sgap, 0.0f);

            glEnd();
        }
    }

    glPopMatrix();


    // ============================================================
    // COLORED SQUARE MATRIX WITH WHITE BORDER
    // ============================================================

    glPushMatrix();

    glTranslatef(1.7f, -0.8f, 0.0f);

    GLfloat cstartX = -0.45f;
    GLfloat cstartY = 0.45f;
    GLfloat cgap = 0.3f;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            GLfloat x = cstartX + col * cgap;
            GLfloat y = cstartY - row * cgap;

            if (col == 0)
                glColor3f(1.0f, 0.0f, 0.0f);
            else if (col == 1)
                glColor3f(0.0f, 1.0f, 0.0f);
            else if (col == 2)
                glColor3f(0.0f, 0.0f, 1.0f);

            // Draw colored square
            glBegin(GL_POLYGON);

            glVertex3f(x, y - cgap, 0.0f);
            glVertex3f(x, y, 0.0f);
            glVertex3f(x + cgap, y, 0.0f);
            glVertex3f(x + cgap, y - cgap, 0.0f);

            glEnd();

            // Draw white border
            glColor3f(1.0f, 1.0f, 1.0f);

            glBegin(GL_LINE_LOOP);

            glVertex3f(x, y - cgap, 0.0f);
            glVertex3f(x, y, 0.0f);
            glVertex3f(x + cgap, y, 0.0f);
            glVertex3f(x + cgap, y - cgap, 0.0f);

            glEnd();
        }
    }

    glPopMatrix();


    // ============================================================
    // RADIAL LINE PATTERN
    // ============================================================

    glPushMatrix();

    glTranslatef(0.0f, -0.8f, 0.0f);

    GLfloat estartX = -0.5f;
    GLfloat estartY = 0.5f;
    GLfloat esize = 1.0f;

    // Draw square boundary
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_LINE_LOOP);

    glVertex3f(estartX, estartY, 0.0f);
    glVertex3f(estartX + esize, estartY, 0.0f);
    glVertex3f(estartX + esize, estartY - esize, 0.0f);
    glVertex3f(estartX, estartY - esize, 0.0f);

    glEnd();

    // Draw radial lines from top-left corner
    int numDivisions = 6;

    for (int i = 1; i <= numDivisions; i++)
    {
        GLfloat t = (GLfloat)(i) / numDivisions;

        GLfloat targetX, targetY;

        if (i <= numDivisions / 2)
        {
            targetX = estartX + t * esize * 2;
            targetY = estartY - esize;
        }
        else
        {
            targetX = estartX + esize;
            targetY = estartY - (t - 0.5f) * esize * 2;
        }

        glBegin(GL_LINES);

        glVertex3f(estartX, estartY, 0.0f);
        glVertex3f(targetX, targetY, 0.0f);

        glEnd();
    }

    glPopMatrix();


    // ============================================================
    // LAST PATTERN
    // ============================================================

    glPushMatrix();

    glTranslatef(-1.7f, -0.8f, 0.0f);

    GLfloat lastStartX = -0.45f;
    GLfloat lastStartY = 0.45f;
    GLfloat lastGap = 0.3f;

    glColor3f(1.0f, 1.0f, 1.0f);

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            GLfloat x = lastStartX + col * lastGap;
            GLfloat y = lastStartY - row * lastGap;

            glBegin(GL_LINE_LOOP);

            glVertex3f(x, y - lastGap, 0.0f);
            glVertex3f(x, y, 0.0f);
            glVertex3f(x + lastGap, y, 0.0f);

            glEnd();

            glBegin(GL_LINES);

            glVertex3f(x + lastGap, y, 0.0f);
            glVertex3f(x + lastGap, y - lastGap, 0.0f);

            glVertex3f(x, y - lastGap, 0.0f);
            glVertex3f(x + lastGap, y - lastGap, 0.0f);

            glEnd();
        }
    }

    glPopMatrix();


    // Do double buffering
    SwapBuffers(ghdc);
}


void update(void)
{
    //code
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