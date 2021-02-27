/**
 * @Author: Riley Weasel Fat
 * @Title:  Assignment 2 - Part B
*/ 
#define PROGRAM_TITLE "Assignment 2 - Part B"
#define DISPLAY_INFO "LookAt Program"

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <GL/gl.h>      // OpenGL
#include <GL/glu.h>     // GLU support library
#include <gl/glut.h>    // GLUT support library

int Window_ID;
int Window_Width = 600;
int Window_Height = 400;

//Cube position and rotation variables
float X_Rot = 0.9f;
float Y_Rot = 0.9f;
float X_Speed = 0.0f;
float Y_Speed = 0.3f;
float Z_Off   =-5.0f;
float X_Off   = 0.0f;
float Y_Off   = 0.3f;

static void PrintString(void *font, char *str) {
    int i, len=strlen(str);

    for(i=0; i<len; i++) {
        glutBitmapCharacter(font, *str++);
    }
}

//Cube drawing time
void CallBackRenderScene(void) {
    char buf[80];

    // manipulate the ModelView 
    glMatrixMode(GL_MODELVIEW);

    // reset to 0,0,0; no rotation, no scaling
    glLoadIdentity();

    glTranslatef(X_Off, Y_Off, Z_Off);

    glRotatef(X_Rot, 1.0f, 0.0f, 0.0f);
    glRotatef(Y_Rot, 0.0f, 1.0f, 0.0f);

    // Clear the colorand depth buffers
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // This fixed faces from not bein transparent.
    glEnable(GL_DEPTH_TEST);

    // Drawing time. DOOT DU DOOT DOO
    glBegin(GL_QUADS);

    // Far face.
// Far face. Green,
    glNormal3f(0.0f, 0.0f, 1.0f);
    glColor4f(0.2, 0.9, 0.2, .7f);

    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f( 1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f( 1.0f, -1.0f, -1.0f);

    // Right face.
    glNormal3f(1.0f, 0.0f, 0.0f);
    glColor4f(0.2, 0.2, 0.9, 0.9);

    glTexCoord2f(0.005f, 0.005f); glVertex3f( 1.0f, -1.0f, -1.0f); 
    glTexCoord2f(0.005f, 0.005f);  glVertex3f( 1.0f,  1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f( 1.0f,  1.0f,  1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f( 1.0f, -1.0f,  1.0f);

    // Top face.
    glNormal3f(0.0f, 1.0f, 0.0f);
    glColor4f(0.6, 0.3, 0.7, 0.7);

    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f, 1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f, 1.0f, 1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f(1.0f, 1.0f, 1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f(1.0f, 1.0f, -1.0f);

    // Bottom face.
    glNormal3f(0.0f, -1.0f, 0.0f);
    glColor4f(0.9, 0.5, 0.3, .7);

    glTexCoord2f(0.995f, 0.005f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(2.995f, 2.995f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.995f); glVertex3f(-1.0f, -1.0f, -1.0f);
    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f, -1.0f, 1.0f);

    // Front face; offset.  Multi-colored, 50% opaque.
    glNormal3f( 0.0f, 0.0f, 1.0f);
    glColor4f( 0.9f, 0.2f, 0.2f, 0.9f);
    
    glTexCoord2f( 0.005f, 0.005f); glVertex3f(-1.0f, -1.0f,  1.0f);
    glColor4f( 0.2f, 0.9f, 0.2f, 0.5f);
    glTexCoord2f( 0.995f, 0.005f); glVertex3f( 1.0f, -1.0f,  1.0f);
    glColor4f( 0.2f, 0.2f, 0.9f, 0.5f);
    glTexCoord2f( 0.995f, 0.995f); glVertex3f( 1.0f,  1.0f,  1.0f); 
    glColor4f( 0.1f, 0.1f, 0.1f, 0.5f);
    glTexCoord2f( 0.005f, 0.995f); glVertex3f(-1.0f,  1.0f,  1.0f);


    // Left Face; offset.  Yellow, varying levels of opaque.
    glNormal3f(-1.0f, 0.0f, 0.0f);  
    glColor4f(0.9,0.9,0.2,0.0);
    
    glTexCoord2f(0.005f, 0.005f); glVertex3f(-1.0f, -1.0f, -1.0f); 
    //glColor4f(0.9,0.9,0.2,0.66);
    glTexCoord2f(0.995f, 0.005f); glVertex3f(-1.0f, -1.0f,  1.0f);
    //glColor4f(0.9,0.9,0.2,1.0);
    glTexCoord2f(0.995f, 0.995f); glVertex3f(-1.0f,  1.0f,  1.0f);
    //glColor4f(0.9,0.9,0.2,0.33);
    glTexCoord2f(0.005f, 0.995f); glVertex3f(-1.0f,  1.0f, -1.0f);


    // All polyons have been drawn.
    glEnd();

    // Move back to the origin
    glLoadIdentity();

    // We need to change the projection matrix for the text rendering.
    glMatrixMode(GL_PROJECTION);

    // But we like our current view too; so we save it here.
    glPushMatrix();

    // Display a string.
    // Now we set up a new projection for the text.
    glLoadIdentity();
    glOrtho(0, Window_Width, 0, Window_Width, -1.0, 1.0);
    glColor4f(0.6, 1.0, 0.6, 1.00);
    sprintf(buf, "%s", DISPLAY_INFO);           // Print the string into the buffer.
    glRasterPos2i(2, 2);                        // Set the coordinate.
    PrintString(GLUT_BITMAP_HELVETICA_12, buf); // Display the string.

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

    // Now let's do the motion calculations.
    X_Rot += X_Speed;
    Y_Rot += Y_Speed;

}

void CallBackResizeScene(int Width, int Height) {
    // core dump bad, avoid
    if(Height == 0) {
        Height = 1;
    }

    glViewport(0, 0, Width, Height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (GLfloat)Width/(GLfloat)Height, 0.1f, 100.0f);

    glMatrixMode(GL_MODELVIEW);

    Window_Width = Width;
    Window_Height = Height;
}

// Setup program before passing the control
//  to the main OpenGL event Loop
void MyInit(int Width, int Height) {
    // Colour to clear Colour buffer to.
    glClearColor(0.1f, 0.1f, 0.1f, 0.0f);

    // Depth to clear depth butter to; type of test.
    glClearDepth(1.0);
    glDepthFunc(GL_LESS);

    // Enables smooth color shading; try GL_FLAT for (lack of) fun.
    glShadeModel(GL_SMOOTH);

    // Load up the correct perspective matrix, using a callback directly
    CallBackResizeScene(Width, Height);
}


//Main
int main(int argc, char **argv) {
    glutInit(&argc, argv);

    // To see OpenGL drawing, take ot the GLUT_DOUBLE request.
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);

    // The following is for window creation.
    // Set Window size.
    glutInitWindowSize(Window_Width, Window_Height);

    // Create and Open a window with it's title.
    Window_ID = glutCreateWindow(PROGRAM_TITLE);

    // Register and install the callback function to do the drawing. 
   glutDisplayFunc(&CallBackRenderScene);

   // It's a good idea to know when our window's resized.
   glutReshapeFunc(&CallBackResizeScene);

   MyInit(Window_Width, Window_Height);

   //Pass control to OpenGL
   glutMainLoop();

   return 1;
}