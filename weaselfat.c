#define PROGRAM_TITLE "Assignment 2 - Part B"
#define DISPLAY_INFO "Program"

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <GL/gl.h>
#include <gl/glu.h>
#include <gl/glut.h>

int Window_ID;
int Window_Width = 600;
int Window_Height = 400;


// Cube Position
float X_Off = 0.0f;
float Y_Off = 0.0f;
float Z_Off = 0.0f;
// y rotation
float Y_Rot     = 1.0f;
float Y_Speed   = 0.3f;

// camera position
float lookAtX = 0.0f;
float lookAtY = 0.0f;
float lookAtZ = 5.0f;

float fixedPos = 5.0f;

bool mouseR = false;
bool mouseL = false;
/////////////////////////////////////////////////////////
// Routine which actually does the drawing             //
/////////////////////////////////////////////////////////
void CallBackRenderScene(void) {

    // Need to manipulate the ModelView matrix to move our model around.
    glMatrixMode(GL_MODELVIEW);

    // Reset to 0,0,0; no rotation, no scaling
    glLoadIdentity();

    // Move the object back from the screen.
    gluLookAt(lookAtX, lookAtY, lookAtZ, 0.0f, 0.0f, Z_Off, 0, 1, 0);
    glTranslatef(0.0f, 0.0f, Z_Off);
    // Rotate the calculated amount.
    glRotatef(Y_Rot, 0.0f, 1.0f, 0.0f);

    // Clear the colorand depth buffers.
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // This fixed faces from not being transparent.
    glEnable(GL_DEPTH_TEST);


    glBegin(GL_QUADS);

    // Top
    glNormal3f(0.0f, 1.0f, 0.0f);
    glColor4f(0.6, 0.3, 0.7, 0.7);

    glVertex3f(-1.0f, 1.0f, -1.0f);
    glVertex3f(-1.0f, 1.0f, 1.0f);
    glVertex3f(1.0f, 1.0f, 1.0f);
    glVertex3f(1.0f, 1.0f, -1.0f);

    //Bottom
    glNormal3f(0.0f, -1.0f,1.0f);
    glColor4f(0.9, 0.5, 0.3, .9f);

    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);
 
    //Near
    glNormal3f( 0.0f, 0.0f, 1.0f);
    glColor4f( 0.9f, 0.2f, 0.2f, 0.9f);

    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f); 
    glVertex3f(-1.0f,  1.0f,  1.0f);

    //Far
    glNormal3f(0.0f, 0.0f, 1.0f);
    glColor4f(0.2, 0.9, 0.2, .7f);

    glVertex3f(-1.0f, -1.0f, -1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f, -1.0f, -1.0f);

    //Left
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glColor4f(0.9,0.9,0.2,0.0);
    
    glVertex3f(-1.0f, -1.0f, -1.0f); 
    glVertex3f(-1.0f, -1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f,  1.0f);
    glVertex3f(-1.0f,  1.0f, -1.0f);

    //Right
    glNormal3f(1.0f, 0.0f, 0.0f);
    glColor4f(0.2, 0.2, 0.9, 0.9);

    glVertex3f( 1.0f, -1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f, -1.0f);
    glVertex3f( 1.0f,  1.0f,  1.0f);
    glVertex3f( 1.0f, -1.0f,  1.0f);

    glEnd();

    // Move back to the origin
    glLoadIdentity();

    // We need to change the projection matrix for the text rendering.
    glMatrixMode(GL_PROJECTION);

    // But we like our current view too; so we save it here.
    glPushMatrix();

    // To ease, simply translate up. Note we're working in screen.
    // pixels in this projection.
    glTranslatef(6.0f, Window_Height - 14, 0.0f);


    // Done with this special projection matrix. Throw it away.
    glPopMatrix();
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    // We start with GL_DECAL mode.
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_DECAL);

    // All done drawing. Let's show it.
    glutSwapBuffers();

    if(mouseR == true) {
        lookAtX = 5.0f;
        lookAtY = 5.0f;
        lookAtZ = Z_Off;
    } else if (mouseL == true) {
        lookAtX = 5.0f;
        lookAtY = 5.0f;
        lookAtZ = 5.0f;
    } else {
        lookAtX = 0.0f;
        lookAtY = 0.0f;
        lookAtZ = Z_Off + 5; 
    }

    // Now let's do the motion calculations.
    Y_Rot += Y_Speed;
}

void myControlKey(unsigned char key, int x, int y) {
    switch(key) {
        case 'a':
            Z_Off -= .5f;
            lookAtZ -= .5f;
            break;
        case 'z':
            Z_Off += .5f;
            lookAtZ += .5f;
            break;
        default:
        printf("Nothing pressed");
        break;
    }

}

void mouseControl(int button, int state, int x, int y) {

    //// why does state not keep it's state
    /// seems too lose it after being pressed
    switch (button) {
        case GLUT_RIGHT_BUTTON:
            if(state == GLUT_DOWN) {
                mouseR = true;
            } else if( state== GLUT_UP) {
                mouseR = false;
            }
        break;
        case GLUT_LEFT_BUTTON:
            if(state == GLUT_DOWN) {
                mouseL = true;
            }
            else if(state == GLUT_UP) {
                mouseL = false;
            }
        break;
    }
}


///////////////////////////////////////////////////////////////
// Callback routine executed whenever the window is resized. //
//////////////////////////////////////////////////////////////
void CallBackResizeScene(int Width, int Height) {
    if (Height == 0) {
        Height = 1;
    }

    glViewport(0, 0, Width, Height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    //gluPerspective(45.0f, (GLfloat)Width/(GLfloat)Height, 0.1f, 100.0f);
    glOrtho(-6, +6, -4, +4, -50, 50);

    glMatrixMode(GL_MODELVIEW);

    Window_Width = Width;
    Window_Height = Height;
}

////////////////////////////////////////////////////////
//   Setup your program before passing the control    //
//   to the main OpenGL event loop.                   //
////////////////////////////////////////////////////////
void MyInit(int Width, int Height) {
    glClearColor(0.1f, 0.1f, 0.1f, 0.1f);

    glClearDepth(1.0);
    glDepthFunc(GL_FLAT);

    glShadeModel(GL_SMOOTH);

    CallBackResizeScene(Width, Height);
}


int main(int argc, char **argv) {
    glutInit(&argc, argv);

    // To see OpenGL drawing, take out the GLUT_DOUBLE request.
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

    // The following is for window creation.
    // Set Window size.
    glutInitWindowSize(Window_Width, Window_Height);

    // Create and Open a window with it's title.
    Window_ID = glutCreateWindow(PROGRAM_TITLE);

     // Register and install the callback function to do the drawing. 
    glutDisplayFunc(&CallBackRenderScene);

    // If there's nothing to do, draw.
    glutIdleFunc(&CallBackRenderScene);

    // It's a good idea to know when our window's resized.
    glutReshapeFunc(&CallBackResizeScene);


    //callbacks
    glutMouseFunc(&mouseControl);
    glutKeyboardFunc(&myControlKey);

    MyInit(Window_Width, Window_Height);

    // Above functions represents those you will do to set up your
    // application program.
    // Now pass off control to OpenGL.
    glutMainLoop(); 
    // Never returns.
    return 1; 

}

