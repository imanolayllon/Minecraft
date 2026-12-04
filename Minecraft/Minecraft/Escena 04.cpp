#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 30;
float camaraZ = 0;

float radio = 90;
float angulo = 1.45;
float centroY = 14;

//variables de Steve
float velocidadSteve = 2;
float anguloPierna = 0;
float ladoPierna = 1;
float posSteveX = -200;
float posSteveY = 8;
int caminando = 1;
int verSteve = 1;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 600);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.2,0.2,0.2,1 };
	GLfloat luz_difusa[] = { 0.5,0.5,0.5,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 80,220,150,1 };
	int sombra = 128;

	glEnable(GL_LIGHTING);
	glEnable(GL_LIGHT0);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);

	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, luz_ambiente);
	glLightfv(GL_LIGHT0, GL_AMBIENT, luz_ambiente);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, luz_difusa);
	glLightfv(GL_LIGHT0, GL_SPECULAR, luz_especular);

	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

	glMaterialfv(GL_FRONT, GL_SPECULAR, reflejo);
	glMateriali(GL_FRONT, GL_SHININESS, sombra);
	glLightfv(GL_LIGHT0, GL_POSITION, posicionLuz);

	GLfloat light_ambient1[] = { 0.02,0.02,0.02,1 };
	GLfloat light_difusse1[] = { 0.1,0.1,0.1,1 };
	GLfloat light_specular1[] = { 0.1,0.1,0.1,1 };

	float posicionLuz1[] = { -200,20,0,1 };
	float posicionLuz2[] = { 0,20,200,1 };
	float posicionLuz3[] = { 200,20,0,1 };
	float posicionLuz4[] = { 0,20,-200,1 };

	glEnable(GL_LIGHT1);
	glLightfv(GL_LIGHT1, GL_AMBIENT, light_ambient1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, light_difusse1);
	glLightfv(GL_LIGHT1, GL_SPECULAR, light_specular1);
	glLightfv(GL_LIGHT1, GL_POSITION, posicionLuz1);

	glEnable(GL_LIGHT2);
	glLightfv(GL_LIGHT2, GL_AMBIENT, light_ambient1);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, light_difusse1);
	glLightfv(GL_LIGHT2, GL_SPECULAR, light_specular1);
	glLightfv(GL_LIGHT2, GL_POSITION, posicionLuz2);

	glEnable(GL_LIGHT3);
	glLightfv(GL_LIGHT3, GL_AMBIENT, light_ambient1);
	glLightfv(GL_LIGHT3, GL_DIFFUSE, light_difusse1);
	glLightfv(GL_LIGHT3, GL_SPECULAR, light_specular1);
	glLightfv(GL_LIGHT3, GL_POSITION, posicionLuz3);

	glEnable(GL_LIGHT4);
	glLightfv(GL_LIGHT4, GL_AMBIENT, light_ambient1);
	glLightfv(GL_LIGHT4, GL_DIFFUSE, light_difusse1);
	glLightfv(GL_LIGHT4, GL_SPECULAR, light_specular1);
	glLightfv(GL_LIGHT4, GL_POSITION, posicionLuz4);
}

//BLOQUES
void bloque(float x, float y, float z, float ancho, float alto, float fondo) {
	float lado = ancho;
	if (alto < lado) {
		lado = alto;
	}
	if (fondo < lado) {
		lado = fondo;
	}
	glPushMatrix();
	glTranslated(x, y, z);
	glScaled(ancho / lado, alto / lado, fondo / lado);
	glutSolidCube(lado);
	glPopMatrix();
}

void cubo(float x, float y, float z) {
	glPushMatrix();
	glTranslated(x, y, z);
	glutSolidCube(8);
	glPopMatrix();
}

//COLORES
void colorPiel() {
	glColor3ub(200, 150, 110);
}

void colorPelo() {
	glColor3ub(70, 45, 25);
}

void colorCamisa() {
	glColor3ub(0, 170, 170);
}

void colorPantalon() {
	glColor3ub(60, 60, 160);
}

void colorZapato() {
	glColor3ub(90, 90, 90);
}

void colorArena() {
	glColor3ub(228, 210, 155);
}

void colorArenisca() {
	glColor3ub(215, 190, 130);
}

void colorJunta() {
	glColor3ub(160, 138, 90);
}

void colorCactus() {
	glColor3ub(80, 140, 60);
}

void colorDiamante() {
	glColor3ub(74, 230, 215);
}

void colorBrilloDiamante() {
	glColor3ub(225, 255, 255);
}

//ANTORCHA
void antorcha() {
	//palo
	glColor3ub(120, 85, 45);
	bloque(0, 3, 0, 1.2, 6, 1.2);

	//fuego
	glColor3ub(255, 200, 60);
	bloque(0, 6.8, 0, 1.6, 1.6, 1.6);
	glColor3ub(255, 245, 170);
	glPushMatrix();
	glTranslated(0, 7.6, 0);
	glutSolidSphere(0.7, 12, 12);
	glPopMatrix();
}

//ESPADA
void espada() {
	//mango
	glColor3ub(90, 60, 30);
	bloque(0, -1, 0, 1.2, 4, 1.2);

	//guarda
	glColor3ub(40, 150, 140);
	bloque(0, 1.6, 0, 1.6, 1.2, 5.2);

	//hoja
	colorDiamante();
	bloque(0, 8.2, 0, 1, 12, 2);
	colorBrilloDiamante();
	bloque(0, 8.2, 0.7, 1.1, 12, 0.6);

	//punta
	colorDiamante();
	bloque(0, 14.9, 0, 1, 1.4, 1);
}

//STEVE
void cabezaSteve(float giro, float inclinar) {
	glPushMatrix();
	glTranslated(0, 24, 0);
	glRotated(giro, 0, 1, 0);
	glRotated(inclinar, 1, 0, 0);

	//cabeza
	colorPiel();
	bloque(0, 4, 0, 8, 8, 8);

	//pelo
	colorPelo();
	bloque(0, 7, 0, 8.2, 2, 8.2);
	bloque(0, 4, -3.5, 8.2, 8, 1.2);
	bloque(-3.55, 5.5, 0, 1.1, 1, 8.2);
	bloque(3.55, 5.5, 0, 1.1, 1, 8.2);

	//ojos
	glColor3ub(255, 255, 255);
	bloque(-2.5, 3.5, 4, 1, 1, 0.4);
	bloque(2.5, 3.5, 4, 1, 1, 0.4);
	glColor3ub(70, 60, 160);
	bloque(-1.5, 3.5, 4, 1, 1, 0.4);
	bloque(1.5, 3.5, 4, 1, 1, 0.4);

	//nariz
	glColor3ub(150, 100, 70);
	bloque(0, 2.5, 4, 2, 1, 0.4);

	//boca
	glColor3ub(90, 50, 40);
	bloque(0, 1.5, 4, 4, 1, 0.4);
	bloque(-1.5, 2.5, 4, 1, 1, 0.4);
	bloque(1.5, 2.5, 4, 1, 1, 0.4);

	//casco
	colorDiamante();
	bloque(0, 7.9, 0, 9.2, 2.2, 9.2);
	bloque(0, 4.15, -3.6, 9.2, 5.3, 2);
	bloque(-4.1, 4.9, 1, 1, 3.8, 7.2);
	bloque(4.1, 4.9, 1, 1, 3.8, 7.2);
	colorBrilloDiamante();
	bloque(-1.5, 8, 4.6, 1, 1, 0.3);
	bloque(2.5, 8.3, 4.6, 1, 0.6, 0.3);

	glPopMatrix();
}

void brazoSteve(int lado, float adelante, float costado) {
	glPushMatrix();
	glTranslated(6 * lado, 22, 0);
	glRotated(costado * lado, 0, 0, 1);
	glRotated(-adelante, 1, 0, 0);

	//manga
	colorCamisa();
	bloque(0, 0, 0, 4, 4, 4);

	//brazo
	colorPiel();
	bloque(0, -6, 0, 4, 8, 4);

	//hombrera
	colorDiamante();
	bloque(0, -1.25, 0, 5, 7.5, 5);
	colorBrilloDiamante();
	bloque(0, 0.5, 2.6, 2, 1, 0.3);

	//antorcha
	if (lado < 0) {
		glPushMatrix();
		glTranslated(0, -10, 0);
		glRotated(90, 1, 0, 0);
		antorcha();
		glPopMatrix();
	}

	//espada
	if (lado > 0) {
		glPushMatrix();
		glTranslated(0, -9, 0);
		glRotated(90, 1, 0, 0);
		espada();
		glPopMatrix();
	}

	glPopMatrix();
}

void piernaSteve(int lado, float adelante) {
	glPushMatrix();
	glTranslated(2 * lado, 12, 0);
	glRotated(-adelante, 1, 0, 0);

	//pantalon
	colorPantalon();
	bloque(0, -5, 0, 4, 10, 4);

	//zapato
	colorZapato();
	bloque(0, -11, 0, 4.1, 2, 4.1);

	//armadura
	colorDiamante();
	bloque(0, -3.8, 0, 4.8, 8.4, 4.8);
	bloque(0, -10.5, 0, 5, 3.6, 5);
	colorBrilloDiamante();
	bloque(0.5, -3, 2.45, 1, 2, 0.3);

	glPopMatrix();
}

void steve(float brazoDer, float brazoIzq, float piernaDer, float piernaIzq, float giroCabeza, float inclinarCabeza) {
	glPushMatrix();
	glScaled(0.5, 0.5, 0.5);

	//piernas
	piernaSteve(-1, piernaDer);
	piernaSteve(1, piernaIzq);

	//pecho
	colorCamisa();
	bloque(0, 18, 0, 8, 12, 4);

	//peto
	colorDiamante();
	bloque(0, 17.85, 0, 9, 12.7, 5);
	colorBrilloDiamante();
	bloque(-2, 20.5, 2.6, 2, 1, 0.3);
	bloque(1.5, 17, 2.6, 1, 2, 0.3);
	glColor3ub(40, 160, 150);
	bloque(0.5, 13.5, 2.6, 3, 1, 0.3);

	//brazos
	brazoSteve(-1, brazoDer, 20);
	brazoSteve(1, brazoIzq, 35);

	//cabeza
	cabezaSteve(giroCabeza, inclinarCabeza);

	glPopMatrix();
}

//PISO
void piso() {
	for (int i = -28; i < 28; i++) {
		for (int k = -32; k < 24; k++) {
			if ((i + k + 60) % 2 < 1) {
				colorArena();
			}
			else {
				glColor3ub(220, 202, 148);
			}
			cubo(i * 8 + 4, -4, k * 8 + 4);
		}
	}
}

//PIRAMIDE
void piramide(float cx, float cz) {
	for (int n = 0; n < 10; n++) {
		float ancho = 128 - n * 12;
		float y = n * 6 + 3;

		colorArenisca();
		bloque(cx, y, cz, ancho, 6, ancho);

		colorJunta();
		bloque(cx, y, cz + ancho / 2 + 0.1, ancho, 0.3, 0.3);
		bloque(cx - ancho / 2 - 0.1, y, cz, 0.3, 0.3, ancho);
		bloque(cx + ancho / 2 + 0.1, y, cz, 0.3, 0.3, ancho);

		for (int c = 0; c < ancho / 16; c++) {
			float a = -ancho / 2 + (n % 2) * 8 + 4 + c * 16;
			bloque(cx + a, y, cz + ancho / 2 + 0.1, 0.3, 6, 0.3);
			bloque(cx - ancho / 2 - 0.1, y, cz + a, 0.3, 6, 0.3);
			bloque(cx + ancho / 2 + 0.1, y, cz + a, 0.3, 6, 0.3);
		}
	}

	glColor3ub(60, 45, 30);
	bloque(cx, 7, cz + 64, 12, 14, 1);
	glColor3ub(200, 170, 110);
	bloque(cx, 15.5, cz + 64, 16, 3, 2);
}

//MESETA
void meseta() {
	for (int k = -10; k <= 5; k++) {
		int borde = -3 - (k + 10) / 3;
		for (int i = -27; i <= borde; i++) {
			if ((i + k + 40) % 2 < 1) {
				colorArena();
			}
			else {
				glColor3ub(222, 204, 150);
			}
			cubo(i * 8 + 4, 4, k * 8 + 4);
		}
	}
}

//CACTUS
void cactus(float x, float z, int altura) {
	for (int j = 0; j < altura; j++) {
		float y = j * 8 + 4;

		colorCactus();
		bloque(x, y, z, 7, 8, 7);

		glColor3ub(50, 100, 40);
		bloque(x - 1.5, y, z + 3.6, 1, 8, 0.3);
		bloque(x + 1.5, y, z + 3.6, 1, 8, 0.3);
		bloque(x - 3.6, y, z, 0.3, 8, 1);
		bloque(x + 3.6, y, z + 0.5, 0.3, 8, 1);

		//espinas
		glColor3ub(30, 30, 20);
		bloque(x - 2.5, y - 1.5, z + 3.9, 0.4, 0.4, 0.8);
		bloque(x + 2.5, y + 1.5, z + 3.9, 0.4, 0.4, 0.8);
		bloque(x - 3.9, y, z - 1.5, 0.8, 0.4, 0.4);
		bloque(x + 3.9, y - 2.5, z + 1.5, 0.8, 0.4, 0.4);
		bloque(x + 3.9, y + 2.5, z - 1.5, 0.8, 0.4, 0.4);
	}

	glColor3ub(110, 170, 80);
	bloque(x, altura * 8 + 0.15, z, 6, 0.3, 6);
}

//ARBUSTO
void ramita(float altura, float giroZ, float giroX, float largo) {
	glPushMatrix();
	glTranslated(0, altura, 0);
	glRotated(giroZ, 0, 0, 1);
	glRotated(giroX, 1, 0, 0);
	bloque(0, largo / 2, 0, 0.5, largo, 0.5);
	glPopMatrix();
}

void arbustoSeco(float x, float z) {
	glPushMatrix();
	glTranslated(x, 0, z);
	glColor3ub(120, 85, 45);

	//tallo
	bloque(0, 2, 0, 0.6, 4, 0.6);

	//ramas
	ramita(2, 40, 0, 3);
	ramita(1.5, -45, 0, 3);
	ramita(2.5, 0, 40, 2.5);
	ramita(3, 0, -35, 2);

	glPopMatrix();
}

//CUEVA
void cueva(int ci, int ck, int r, int h) {
	for (int a = -r; a <= r; a++) {
		for (int b = -r; b <= r; b++) {
			int d = a * a + b * b;
			if (d <= r * r) {
				int alto = 2 + h * (r * r - d) / (r * r);
				float x = (ci + a) * 8 + 4;
				float z = (ck + b) * 8 + 4;

				int tunel = 0;
				if (b > -2) {
					if (b < 1) {
						if (a < 2) {
							tunel = 1;
						}
					}
				}

				for (int j = 0; j < alto; j++) {
					int hueco = 0;
					if (tunel > 0) {
						if (j < 2) {
							hueco = 1;
						}
					}
					if (hueco < 1) {
						if (j < alto - 1) {
							colorArenisca();
						}
						else {
							colorArena();
						}
						cubo(x, j * 8 + 4, z);
					}
				}
			}
		}
	}

	//entrada
	glColor3ub(45, 35, 25);
	bloque((ci - 0.5) * 8, 15.9, ck * 8, 40, 0.2, 16);
	bloque((ci - 0.5) * 8, 8, ck * 8 - 7.9, 40, 16, 0.2);
	bloque((ci - 0.5) * 8, 8, ck * 8 + 7.9, 40, 16, 0.2);

	//fondo
	glColor3ub(15, 12, 10);
	bloque((ci + 2) * 8 - 0.1, 8, ck * 8, 0.2, 16, 16);
}

//SOL
void sol() {
	glColor3ub(255, 235, 120);
	bloque(80, 220, -380, 44, 44, 4);
	glColor3ub(255, 255, 210);
	bloque(80, 220, -377, 28, 28, 2);
}

//Steve
void steveCaminando() {
	if (caminando > 0) {
		anguloPierna += (velocidadSteve * ladoPierna);
		if (anguloPierna >= 30) {
			ladoPierna = -1;
		}
		if (anguloPierna <= -30) {
			ladoPierna = 1;
		}
	}
	else {
		anguloPierna = 0;
	}

	if (verSteve > 0) {
		glPushMatrix();
		glTranslated(posSteveX, posSteveY, 16);
		glRotated(90, 0, 1, 0);
		steve(70 + anguloPierna, -anguloPierna, -anguloPierna, anguloPierna, 5, 0);
		glPopMatrix();
	}
}

void escena() {
	sol();
	piso();
	piramide(-30, -150);
	piramide(130, -150);
	piramide(150, 120);
	meseta();

	//cactus
	cactus(-16, -36, 3);
	cactus(-106, 74, 2);
	cactus(34, -66, 3);
	cactus(74, -26, 3);
	cactus(64, -106, 2);
	cactus(60, 70, 2);
	cactus(-150, -150, 3);
	cactus(40, 110, 2);
	cactus(190, -20, 3);
	cactus(-180, 90, 2);
	cactus(140, -40, 2);
	cactus(-60, 150, 3);

	arbustoSeco(-120, 50);
	arbustoSeco(10, 45);
	arbustoSeco(55, -50);
	arbustoSeco(90, -10);
	arbustoSeco(-60, 60);
	arbustoSeco(170, 30);
	arbustoSeco(-170, 130);
	arbustoSeco(60, 150);
	arbustoSeco(-200, -100);

	colorArenisca();
	cubo(-124, 4, 68);

	cueva(10, 2, 4, 3);

	steveCaminando();
}

void dibujar() {
	inicializarLuces();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	camaraX = radio * cos(angulo);
	camaraZ = radio * sin(angulo);
	gluLookAt(camaraX, camaraY, camaraZ, 0, centroY, 0, 0, 1, 0);
	glClearColor(200 / 255.0, 222 / 255.0, 245 / 255.0, 1);

	glPushMatrix();
	escena();
	glPopMatrix();

	glutSwapBuffers();
}

void timerCueva(int t) {
	posSteveX += 0.4;
	if (posSteveX < 94) {
		glutTimerFunc(20, timerCueva, 0);
	}
	else {
		caminando = 0;
		verSteve = 0;
	}
}

void timerBajar(int t) {
	posSteveX += 0.4;
	posSteveY -= 0.4;
	if (posSteveY > 0) {
		glutTimerFunc(20, timerBajar, 0);
	}
	else {
		posSteveY = 0;
		glutTimerFunc(0, timerCueva, 0);
	}
}

void timerSteve(int t) {
	posSteveX += 0.4;
	if (posSteveX < -48) {
		glutTimerFunc(20, timerSteve, 0);
	}
	else {
		glutTimerFunc(0, timerBajar, 0);
	}
}

void timer(int t) {
	glutPostRedisplay();
	glutTimerFunc(20, timer, 0);
}

void teclado(int tecla, int x, int y) {
	switch (tecla) {
	case 101:
		camaraY += 1;
		break;
	case 103:
		camaraY -= 1;
		break;
	case 100:
		angulo += 0.05;
		break;
	case 102:
		angulo -= 0.05;
		break;
	case 105:
		if (radio > 8) {
			radio -= 2;
		}
		break;
	case 104:
		radio += 2;
		break;
	case 106:
		centroY += 2;
		break;
	case 107:
		centroY -= 2;
		break;
	}
}

int main(int argc, char* argv[]) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGBA | GLUT_DEPTH | GLUT_DOUBLE);
	glutInitWindowSize(1000, 700);
	glutInitWindowPosition(50, 50);
	glutCreateWindow("Escena 4");
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerSteve, 0);
	glutMainLoop();
	return 0;
}