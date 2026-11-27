#include <GL/glut.h>
#include <cmath>

const double PI = 3.14159265358979323846;

void init(){
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 400, 0, 400);		// now it will work as a matrix pixel by pixel
}

void make_border(int lines, double arr[][3]){

	glLineWidth(10);
	glBegin(GL_LINES); 		
	glColor3f(0,0,0);		

	for (int i = 0; i < lines; i++) {
		glVertex2f(arr[i][0], arr[i][1]);
		glVertex2f(arr[(i+1) % lines][0], arr[(i+1) % lines][1]); 
	}

	glEnd();
}

void transformation(int lines, double arr[][3], double tr[3][3]){
	
	double transformed[lines][3] = {0};
	
	for (int i = 0; i < 3; i++){
		for (int j = 0; j < lines; j++){
			for (int k = 0; k < 3; k++){
				transformed[j][i] += tr[i][k] * arr[j][k];
			}
		}
	}

	make_border(lines, transformed);	
}

void display() {

	double rectangle[][3] = {
		{90,20,1},
		{130,20,1},
		{130,40,1},
		{90,40,1}
	};

	double translate[3][3] = {
		{1,0,150},
		{0,1,200},
		{0,0,1}
	};

	double scale[3][3] = {
		{3,0,0},
		{0,5,0},
		{0,0,1}
	};

	double rad = 60.0 * PI / 180.0;

	double rot[3][3] = {
		{cos(rad), -sin(rad), 0.0},
		{sin(rad),  cos(rad), 0.0},
		{0.0, 0.0, 1.0}
	};

	char col1[] = {1,0,0};

	glClearColor(1,1,1,1);
	glClear(GL_COLOR_BUFFER_BIT);

	make_border(4,rectangle);		// rectangle 
	transformation(4,rectangle,translate);
	transformation(4,rectangle,scale);
	transformation(4,rectangle,rot);
	
	glEnd();
	glFlush();
}

int main(int argc, char** argv) {
	//init();
	glutInit(&argc, argv);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("OpenGL First Lab");
	init();						// before drawing, turn it into matrix mode
							// now .5, -.5 will not work
	glutDisplayFunc(display);
	glutMainLoop();
	return 0;

}

