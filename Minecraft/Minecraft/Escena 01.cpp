#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 30;
float camaraZ = 0;

float radio = 85;
float angulo = 1.95;
float centroY = 18;

//variables de Steve
float velocidadSteve = 2;
float anguloPierna = 0;
float ladoPierna = 1;
float velocidadBrazo = 6;
float anguloBrazo = 60;
float ladoBrazo = 1;
float posSteveX = -110;
int accion = 1;

//variables de los arboles
int piezasArbol1 = 11;
int piezasArbol2 = 10;

//variables de los objetos
float giroBloque = 0;
float velocidadBloque = 2;
float posNubes = 0;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 600);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.22,0.16,0.14,1 };
	GLfloat luz_difusa[] = { 0.65,0.42,0.28,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 150,80,-60,1 };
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

	float posicionLuz1[] = { -150,20,0,1 };
	float posicionLuz2[] = { 0,20,150,1 };
	float posicionLuz3[] = { 150,20,0,1 };
	float posicionLuz4[] = { 0,20,-150,1 };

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

void colorTronco() {
	glColor3ub(120, 88, 50);
}

void colorCorteza() {
	glColor3ub(75, 55, 32);
}

void colorTierra() {
	glColor3ub(120, 88, 60);
}

void colorPasto() {
	glColor3ub(95, 150, 70);
}

//HACHA
void hacha() {
	//mango
	glColor3ub(125, 88, 50);
	bloque(0, 4, 0, 1, 14, 1);

	//hoja
	glColor3ub(190, 190, 195);
	bloque(0, 9, 2, 1.2, 4, 3);
	glColor3ub(230, 230, 235);
	bloque(0, 9, 3.7, 1.3, 5, 1);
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

	//hacha
	if (lado < 0) {
		glPushMatrix();
		glTranslated(0, -9, 0);
		glRotated(90, 1, 0, 0);
		hacha();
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

	//brazos
	brazoSteve(-1, brazoDer, 3);
	brazoSteve(1, brazoIzq, 3);

	//cabeza
	cabezaSteve(giroCabeza, inclinarCabeza);

	glPopMatrix();
}

//PISO
void piso() {
	for (int i = -24; i < 24; i++) {
		for (int k = -28; k < 24; k++) {
			if ((i + k + 60) % 2 < 1) {
				glColor3ub(105, 170, 65);
			}
			else {
				glColor3ub(95, 160, 58);
			}
			cubo(i * 8 + 4, -4, k * 8 + 4);
		}
	}
}

void bloquePasto(float x, float y, float z) {
	colorTierra();
	cubo(x, y, z);
	colorPasto();
	bloque(x, y + 3.8, z, 8.2, 0.6, 8.2);
	bloque(x - 2, y + 2.8, z + 4, 2, 1.5, 0.4);
	bloque(x + 2, y + 3, z + 4, 1, 1, 0.4);
}

//CERROS
void cerro(int ci, int ck, int r, int h) {
	for (int a = -r; a <= r; a++) {
		for (int b = -r; b <= r; b++) {
			int d = a * a + b * b;
			if (d <= r * r) {
				int alto = 1 + h * (r * r - d) / (r * r);
				float x = (ci + a) * 8 + 4;
				float z = (ck + b) * 8 + 4;

				for (int j = 0; j < alto; j++) {
					float y = j * 8 + 4;
					if (j < alto - 2) {
						glColor3ub(110, 110, 105);
						cubo(x, y, z);
					}
					else {
						if (j < alto - 1) {
							colorTierra();
							cubo(x, y, z);
						}
						else {
							bloquePasto(x, y, z);
						}
					}
				}
			}
		}
	}
}

void cerros() {
	cerro(-13, -15, 5, 5);
	cerro(12, -16, 4, 3);
	cerro(-4, -17, 3, 2);
}

//CIELO
void sol() {
	glColor3ub(255, 120, 40);
	bloque(120, 45, -350, 48, 48, 4);
	glColor3ub(255, 190, 90);
	bloque(120, 45, -347, 30, 30, 2);
}

void nube(float x, float y, float z) {
	glColor3ub(250, 185, 170);
	bloque(x, y, z, 48, 6, 24);
	bloque(x - 8, y, z + 18, 24, 6, 16);
	bloque(x - 30, y, z + 4, 16, 6, 12);
}

//ROBLE
void troncoRoble(float x, float base, float z, int altura) {
	for (int j = 0; j < altura; j++) {
		float y = base + j * 8 + 4;

		colorTronco();
		cubo(x, y, z);

		colorCorteza();
		bloque(x - 1 + j % 3, y + 1, z + 4, 3, 1, 0.5);
		bloque(x + 4, y - 2 + j % 2 * 2, z + 1, 0.5, 1, 3);
		bloque(x - 4, y + 2, z - 1 + j % 2, 0.5, 1, 2);
		bloque(x + 1, y - 3, z - 4, 2, 1, 0.5);
	}
}

void hojasRoble(float x, float y, float z, int capas) {
	for (int a = -2; a <= 2; a++) {
		for (int b = -2; b <= 2; b++) {
			if ((a + b + 10) % 2 < 1) {
				glColor3ub(50, 95, 38);
			}
			else {
				glColor3ub(44, 86, 34);
			}
			if (capas > 0) {
				if (a * a + b * b > 0) {
					cubo(x + a * 8, y, z + b * 8);
				}
			}
			if (capas > 1) {
				cubo(x + a * 8, y + 8, z + b * 8);
			}
		}
	}

	if (capas > 2) {
		glColor3ub(58, 105, 42);
		for (int a = -1; a <= 1; a++) {
			for (int b = -1; b <= 1; b++) {
				cubo(x + a * 8, y + 16, z + b * 8);
			}
		}
	}
}

void roble(float x, float y, float z, int altura) {
	troncoRoble(x, y, z, altura);
	hojasRoble(x, y + altura * 8 - 4, z, 3);
}

//grietas
void grietas(float x, float y, float z) {
	glColor3ub(30, 30, 30);
	bloque(x, y + 1, z - 1, 0.5, 3, 0.5);
	bloque(x, y + 2, z + 1, 0.5, 0.5, 3);
	bloque(x, y - 1, z + 2, 0.5, 2, 0.5);
	bloque(x, y - 2, z - 2, 0.5, 0.5, 2.5);
	bloque(x, y + 3, z + 2.5, 0.5, 1.5, 0.5);
	bloque(x, y - 2.5, z, 0.5, 1.5, 0.5);
}

//arbol
void robleCortado(float x, float z, int altura, int piezas) {
	int tronco = piezas;
	if (tronco > altura) {
		tronco = altura;
	}
	troncoRoble(x, 0, z, tronco);
	hojasRoble(x, altura * 8 - 4, z, piezas - altura);

	if (tronco > 1) {
		grietas(x - 4, 12, z);
	}
}

void bloqueSoltado(float x, float z, float giro, float tamano) {
	glPushMatrix();
	glTranslated(x, tamano / 2 + 1, z);
	glRotated(giro, 0, 1, 0);

	colorTronco();
	bloque(0, 0, 0, tamano, tamano, tamano);

	colorCorteza();
	bloque(0, 0.5, tamano / 2, tamano / 3, tamano / 8, 0.4);
	bloque(tamano / 2, -1, 0, 0.4, tamano / 8, tamano / 4);

	glPopMatrix();
}

//nubes
void nubes() {
	posNubes += 0.2;
	if (posNubes >= 300) {
		posNubes = -150;
	}

	nube(-200 + posNubes, 110, -200);
	nube(-60 + posNubes, 120, -260);
	nube(80 + posNubes, 105, -150);
}

//Steve
void steveTalando() {
	if (accion > 1) {
		anguloBrazo += (velocidadBrazo * ladoBrazo);
		if (anguloBrazo >= 150) {
			ladoBrazo = -1;
		}
		if (anguloBrazo <= 60) {
			ladoBrazo = 1;
		}
		anguloPierna = 0;
	}
	else {
		if (accion > 0) {
			anguloPierna += (velocidadSteve * ladoPierna);
			if (anguloPierna >= 30) {
				ladoPierna = -1;
			}
			if (anguloPierna <= -30) {
				ladoPierna = 1;
			}
			anguloBrazo = anguloPierna;
		}
		else {
			anguloPierna = 0;
			anguloBrazo = 0;
		}
	}

	glPushMatrix();
	glTranslated(posSteveX, 0, 0);
	glRotated(90, 0, 1, 0);
	steve(anguloBrazo, -anguloPierna, -anguloPierna, anguloPierna, 0, -5);
	glPopMatrix();
}

void escena() {
	piso();
	cerros();
	sol();
	nubes();

	//arboles
	robleCortado(12, 0, 8, piezasArbol1);
	robleCortado(52, 0, 7, piezasArbol2);

	//arboles
	roble(-60, 0, -56, 9);
	roble(-20, 0, -80, 8);
	roble(-100, 0, -32, 7);
	roble(76, 0, -92, 10);
	roble(108, 0, -40, 8);
	roble(20, 0, -132, 9);

	roble(-150, 0, 40, 7);
	roble(150, 0, 60, 8);
	roble(-160, 0, -180, 8);
	roble(160, 0, -170, 7);
	roble(60, 0, -190, 9);

	//arboles
	roble(-100, 48, -116, 4);
	roble(100, 32, -124, 4);

	//bloques
	giroBloque += velocidadBloque;
	if (giroBloque >= 360) {
		giroBloque = 0;
	}
	if (piezasArbol1 < 11) {
		bloqueSoltado(14, 14, giroBloque, 5);
	}
	if (piezasArbol2 < 10) {
		bloqueSoltado(54, 14, giroBloque, 5);
	}

	steveTalando();
}

void dibujar() {
	inicializarLuces();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	camaraX = radio * cos(angulo);
	camaraZ = radio * sin(angulo);
	gluLookAt(camaraX, camaraY, camaraZ, 0, centroY, 0, 0, 1, 0);
	glClearColor(245 / 255.0, 160 / 255.0, 110 / 255.0, 1);

	glPushMatrix();
	escena();
	glPopMatrix();

	glutSwapBuffers();
}

void timerIrCasa(int t) {
	posSteveX += 0.5;
	if (posSteveX < 180) {
		glutTimerFunc(20, timerIrCasa, 0);
	}
	else {
		accion = 0;
	}
}

void timerTalar2(int t) {
	piezasArbol2 -= 1;
	if (piezasArbol2 > 0) {
		glutTimerFunc(600, timerTalar2, 0);
	}
	else {
		accion = 1;
		glutTimerFunc(0, timerIrCasa, 0);
	}
}

void timerCaminar(int t) {
	posSteveX += 0.5;
	if (posSteveX < 36) {
		glutTimerFunc(20, timerCaminar, 0);
	}
	else {
		accion = 2;
		glutTimerFunc(600, timerTalar2, 0);
	}
}

void timerTalar1(int t) {
	piezasArbol1 -= 1;
	if (piezasArbol1 > 0) {
		glutTimerFunc(600, timerTalar1, 0);
	}
	else {
		accion = 1;
		glutTimerFunc(0, timerCaminar, 0);
	}
}

void timerEntrar(int t) {
	posSteveX += 0.5;
	if (posSteveX < -4) {
		glutTimerFunc(20, timerEntrar, 0);
	}
	else {
		accion = 2;
		glutTimerFunc(600, timerTalar1, 0);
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
	glutCreateWindow("Escena 1");
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerEntrar, 0);
	glutMainLoop();
	return 0;
}