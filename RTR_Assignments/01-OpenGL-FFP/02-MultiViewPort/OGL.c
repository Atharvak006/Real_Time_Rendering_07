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

GLint viewPort = 0;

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

                case '0':   
                    viewPort = 0;
                    break;

                case '1':   
                    viewPort = 1;
                    break;
                
                case '2':   
                    viewPort = 2;
                    break;
                
                case '3':   
                    viewPort = 3;
                    break;

                case '4':   
                    viewPort = 4;
                    break;

                case '5':   
                    viewPort = 5;
                    break;

                case '6':   
                    viewPort = 6;
                    break;

                case '7':   
                    viewPort = 7;
                    break;

                case '8':   
                    viewPort = 8;
                    break;

                case '9':   
                    viewPort = 9;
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

    glClearColor(0.0f,0.0f,1.0f,1.0f);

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
    
    // Here FOV(Field of view) is considered
    /*
        ie : FOVx and FOVy
        for x and y axis

        Calculation:
            H = tan((FOVy/2) / 180 * pi ) * near;
            W = H * ratio;

            glFrustum(-W,W,-H,H,near,far);

        But this calculation is hard to implement
        therefore Graphic Library of Utilities(GLU) is used.
        and in GLU there is an function called gluPerspective() which is used. 
    */

    // Perspective Projection.

    /*
        opengl follow right hand rule for z axis positive and negative and it 
        counts vertices anti-clock wise
    */
    gluPerspective(45.0f,(GLfloat)Width / (GLfloat)Height, 0.1f, 100.0f);

}

void render(void)
{
    //code                       
    glClear(GL_COLOR_BUFFER_BIT);
    	
    glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

    glTranslatef(0.0f,0.0f,-3.0f);
    glBegin(GL_TRIANGLES);

    // In FFP if no is given , white color is assumed
	glVertex3f(0.0f, 1.0f, 0.0f);
	
	glVertex3f(-1.0f, -1.0f, 0.0f);

	glVertex3f(1.0f, -1.0f, 0.0f);

	glEnd();

    // Do double buffering
    SwapBuffers(ghdc);
}

void update()
{
    if(bFullScreen == FALSE)
    {
        switch(viewPort)
        {
            case 1:
                glViewport(-200, -100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 2:
                glViewport(200, -100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 3:
                glViewport(200, 100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 4:
                glViewport(-200, 100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 5:
                glViewport(0, -100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 6:
                glViewport(0, 100, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;

            case 7:  // Left Half
                glViewport(-200, 0, WIN_WIDTH, WIN_HEIGHT);
                break;

            case 8:  // Right Half
                glViewport(200, 0, WIN_WIDTH, WIN_HEIGHT);
                break;

            case 9:
                glViewport(200, 150, WIN_WIDTH / 2, WIN_HEIGHT / 2);
                break;

            default:
                glViewport(0, 0, (GLsizei)WIN_WIDTH, (GLsizei)WIN_HEIGHT);
                break;
        }
    }
    else
    {
        int width = 1920, height = 1080;

        switch(viewPort)
        {
            case 1:
                glViewport(0, 0, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 2:
                glViewport(width / 2, 0, width / 2, height / 2);
                break;

            case 3:
                glViewport(width / 3, height / 3, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 4:
                glViewport(0, height / 3, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 5:
                glViewport(width / 7, 0, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 6:
                glViewport(width / 7, height / 3, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 7:
                glViewport(width / 3, height / 7, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 8:
                glViewport(0, height / 7, (GLsizei)width / 2, (GLsizei)height / 2);
                break;

            case 9:
                glViewport(width / 4, height / 4, width / 2, height / 2);
                break;

            default:
                glViewport(width / 4, height / 4, (GLsizei)width / 2, (GLsizei)height / 2);
                break;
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