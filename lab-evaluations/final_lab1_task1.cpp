#include <GL/glut.h>

void init(){
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 400, 0, 400);		// now it will work as a matrix pixel by pixel
}

void make_border(int lines, int** arr){

	glLineWidth(10);
	glBegin(GL_LINES); 		
	glColor3f(0,0,0);		

	for (int i = 0; i < lines; i++) {
		glVertex2f(arr[0][i], arr[1][i]);
		glVertex2f(arr[0][(i+1) % lines], arr[1][(i+1) % lines]); 
	}

	glEnd();
}

int** matrix_mult(int arr1[3][3], int** arr2, int lines){
	int ** result = new int*[3];

	for (int i = 0; i < lines; i++) result[i] = new int[lines]{0};

	for (int i = 0; i < 3; i++){
		for (int j = 0; j < lines; j++){
			for (int k = 0; k < 3; k++){
				result[i][j] += arr1[i][k] * arr2[k][j];
			}
		}
	}
	
	return result;
}

void transformation(int lines, int** arr, int tr[3][3]){
	
	int** transformed = matrix_mult(tr,arr,lines);
	make_border(lines, transformed);	
}

void display() {

	int** rectangle = new int*[3]{	
		new int[]{20,40,40,20},
		new int[]{20,20,40,40},
		new int[]{1,1,1,1},
	};

	int translating[3][3] = {
		{1,0,150},
		{0,1,200},
		{0,0,1}
	};

	int scaling[3][3] = {
		{3,0,0},
		{0,5,0},
		{0,0,1}
	};

	char col1[] = {1,0,0};

	glClearColor(1,1,1,1);
	glClear(GL_COLOR_BUFFER_BIT);

	make_border(4,rectangle);		// second top rectangle 
	transformation(4,rectangle,translating);
	transformation(4,rectangle,scaling);
	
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

