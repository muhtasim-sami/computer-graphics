#include <GL/glut.h>
#include <cmath>


void init(){
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 400, 0, 400);		// now it will work as a matrix pixel by pixel
}

float _movex = 0;
float _movey = 0;

void update(int value){ 
	_movex += 1;
	_movey += 1;
	if (_movex >= 300) _movex = -100;
	if (_movey >= 300) _movey = -100;

	glutPostRedisplay();			// it redraws
	glutTimerFunc(30, update, 0);
}			// calback function

void make_quads(int edges, double arr[][3], char col[3]){

	glBegin(GL_QUADS); 		
	glColor3f(col[0],col[1],col[2]);		

	for (int i = 0; i < edges; i++) {
		glVertex2f(arr[i][0], arr[i][1]);
	}

	glEnd();
}

void display() {

	double rectangle[][3] = {
		{100,100,1},
		{150,100,1},
		{150,150,1},
		{100,150,1}
	};

	double translate[3] = {150,200,0};
	
	char col1[] = {1,0,0};
	char col2[] = {0,1,0};

	// glClearColor(1,1,1,1);
	glClearColor(0,0,0,0);
	glClear(GL_COLOR_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);			// it will get projection, if it does not given
							// default is modelview

	// make_quads(4,rectangle,col1);			// rectangle 

	//glPushMatrix();                   		// Save the current coordinate system
		glLoadIdentity();			// resets the matrix,
							// it performs the operation with the initial matrix

        	glTranslatef(_movex,_movey, 0); 		// Move right by 0.4, up by 0.3, Z by 0.0
		make_quads(4,rectangle,col2);		// rectangle 
        //glPopMatrix();                    		// Restore the original coordinate system


	//glEnd();
	//glFlush();
	glutSwapBuffers();				// it generates the frame
							// when the time comes, the prepared display buffer showes, 
							// and the previous buffer gones
}

int main(int argc, char** argv) {
	//init();
	glutInit(&argc, argv);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("OpenGL Transformation");
	init();						// before drawing, turn it into matrix mode
							// now .5, -.5 will not work
	glutDisplayFunc(display);			// runs at ones
	//glutIdleFunc(update);				// as a callback function;
							// call when you are idle
							// the builtin func runs when the program is in idle state
							// idle state ---> when it does not have any work
	glutTimerFunc(30, update, 0);			// wait 30ms then call update and pass 0
							// but call ones only
	glutMainLoop();
	return 0;

}

