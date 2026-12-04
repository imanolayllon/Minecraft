#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 95;
float camaraZ = 0;

float radio = 120;
float angulo = 1.3;
float centroY = 0;

//variables de Steve
float velocidadSteve = 2;
float anguloPierna = 0;
float ladoPierna = 1;
float posSteveX = 44;
float posSteveY = 16;
float posSteveZ = -84;
float giroSteve = 0;
int caminando = 1;
int verSteve = 1;

//variables de los objetos
float giroOjo = 0;
float velocidadOjo = 1;
float giroBichito = 0;
float velocidadBichito = 5;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 500);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.18,0.18,0.18,1 };
	GLfloat luz_difusa[] = { 0.45,0.45,0.45,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 0,90,60,1 };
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

	GLfloat luz_antorcha[] = { 0.4,0.3,0.12,1 };
	float posicionAntorcha[] = { 30,32,-40,1 };

	glEnable(GL_LIGHT1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, luz_antorcha);
	glLightfv(GL_LIGHT1, GL_POSITION, posicionAntorcha);

	GLfloat luz_lava[] = { 0.15,0.06,0.0,1 };
	float posicionLava1[] = { 0,6,40,1 };
	float posicionLava2[] = { 54,8,0,1 };

	glEnable(GL_LIGHT2);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, luz_lava);
	glLightfv(GL_LIGHT2, GL_POSITION, posicionLava1);

	glEnable(GL_LIGHT3);
	glLightfv(GL_LIGHT3, GL_DIFFUSE, luz_lava);
	glLightfv(GL_LIGHT3, GL_POSITION, posicionLava2);

	GLfloat luz_portal[] = { 0.05,0.15,0.12,1 };
	float posicionPortal[] = { 0,25,0,1 };

	glEnable(GL_LIGHT4);
	glLightfv(GL_LIGHT4, GL_DIFFUSE, luz_portal);
	glLightfv(GL_LIGHT4, GL_POSITION, posicionPortal);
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

void colorPiedra() {
	glColor3ub(140, 140, 134);
}

void colorJunta() {
	glColor3ub(85, 85, 80);
}

void colorPiedraEnd() {
	glColor3ub(222, 222, 168);
}

void colorHierro() {
	glColor3ub(190, 190, 190);
}

void colorLadrillo() {
	int tono = rand() % 6;
	if (tono < 1) {
		glColor3ub(110, 125, 85);
	}
	else {
		glColor3ub(126 + tono * 4, 126 + tono * 4, 120 + tono * 4);
	}
}

void colorArenisca() {
	glColor3ub(215, 190, 130);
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
	srand(10);
	for (int i = -8; i < 8; i++) {
		for (int k = -8; k < 8; k++) {
			colorLadrillo();
			cubo(i * 8 + 4, -4, k * 8 + 4);

			colorJunta();
			bloque(i * 8 + 4, 0.05, k * 8 + 4, 8, 0.1, 0.3);
		}
	}
}

//PAREDES
void paredes() {
	srand(20);
	for (int i = -8; i < 8; i++) {
		for (int j = 0; j < 6; j++) {
			int hueco = 0;
			if (i > 4) {
				hueco++;
			}
			if (i < 6) {
				hueco++;
			}
			if (j > 1) {
				hueco++;
			}
			if (j < 4) {
				hueco++;
			}
			colorLadrillo();
			if (hueco < 4) {
				cubo(i * 8 + 4, j * 8 + 4, -68);
			}
			colorLadrillo();
			cubo(-68, j * 8 + 4, i * 8 + 4);
			colorLadrillo();
			cubo(68, j * 8 + 4, i * 8 + 4);
		}
	}

	colorJunta();
	for (int j = 0; j < 12; j++) {
		int hueco = 0;
		if (j > 2) {
			hueco++;
		}
		if (j < 8) {
			hueco++;
		}
		if (hueco < 2) {
			bloque(0, j * 4 + 4, -63.9, 128, 0.3, 0.3);
		}
		else {
			bloque(-12, j * 4 + 4, -63.9, 104, 0.3, 0.3);
			bloque(56, j * 4 + 4, -63.9, 16, 0.3, 0.3);
		}
		bloque(-63.9, j * 4 + 4, 0, 0.3, 0.3, 128);
		bloque(63.9, j * 4 + 4, 0, 0.3, 0.3, 128);
	}
	for (int j = 0; j < 12; j++) {
		for (int c = 0; c < 16; c++) {
			float a = -64 + c * 8 + (j % 2) * 4;
			int hueco = 0;
			if (j > 3) {
				hueco++;
			}
			if (j < 8) {
				hueco++;
			}
			if (a > 39) {
				hueco++;
			}
			if (a < 49) {
				hueco++;
			}
			if (hueco < 4) {
				bloque(a, j * 4 + 2, -63.9, 0.3, 4, 0.3);
			}
			bloque(-63.9, j * 4 + 2, a, 0.3, 4, 0.3);
			bloque(63.9, j * 4 + 2, a, 0.3, 4, 0.3);
		}
	}

	//pilares
	glColor3ub(120, 120, 115);
	bloque(-60, 24, -60, 8, 48, 8);
	bloque(60, 24, -60, 8, 48, 8);
	bloque(0, 24, -61, 8, 48, 6);
	bloque(-61, 24, 0, 6, 48, 8);

	//pasillo
	colorArenisca();
	for (int p = 0; p < 2; p++) {
		float z = -76 - p * 8;
		cubo(44, 12, z);
		cubo(36, 20, z);
		cubo(36, 28, z);
		cubo(52, 20, z);
		cubo(52, 28, z);
		cubo(44, 36, z);
	}
}

//VENTANAS
void ventanaFondo(float x, float y) {
	glColor3ub(25, 25, 30);
	bloque(x, y, -63.8, 12, 16, 0.4);

	//barrotes
	colorHierro();
	for (int b = 0; b < 5; b++) {
		bloque(x - 5 + b * 2.5, y, -63.4, 0.6, 16, 0.6);
	}
	bloque(x, y - 3, -63.4, 12, 0.6, 0.6);
	bloque(x, y + 3, -63.4, 12, 0.6, 0.6);
}

void ventanaIzquierda(float z, float y) {
	glColor3ub(25, 25, 30);
	bloque(-63.8, y, z, 0.4, 16, 12);

	colorHierro();
	for (int b = 0; b < 5; b++) {
		bloque(-63.4, y, z - 5 + b * 2.5, 0.6, 16, 0.6);
	}
	bloque(-63.4, y - 3, z, 0.6, 0.6, 12);
	bloque(-63.4, y + 3, z, 0.6, 0.6, 12);
}

//LAVA
void lava(float x, float y, float z, int cuadros) {
	srand(5);
	for (int i = 0; i < cuadros; i++) {
		for (int k = 0; k < cuadros; k++) {
			int tono = rand() % 3;
			if (tono < 1) {
				glColor3ub(250, 120, 20);
			}
			else {
				if (tono < 2) {
					glColor3ub(255, 170, 30);
				}
				else {
					glColor3ub(235, 90, 10);
				}
			}
			bloque(x + i * 2 + 1, y, z + k * 2 + 1, 2, 0.3, 2);
		}
	}
}

//PORTAL
void ojoEnder(float x, float y, float z) {
	glColor3ub(25, 70, 60);
	bloque(x, y + 0.6, z, 5, 1.2, 5);
	glColor3ub(100, 210, 150);
	bloque(x, y + 1.35, z, 3.6, 0.3, 3.6);
	glColor3ub(10, 25, 20);
	bloque(x, y + 1.6, z, 1.2, 0.2, 2.8);
}

void marcoPortal(float x, float z) {
	colorPiedraEnd();
	bloque(x, 10.5, z, 8, 5, 8);

	glColor3ub(190, 190, 140);
	bloque(x - 2, 9.5, z + 4, 2, 1, 0.3);
	bloque(x + 1.5, 11.5, z + 4, 1, 1, 0.3);

	glColor3ub(55, 110, 100);
	bloque(x, 13.75, z, 8, 1.5, 8);

	//ojo
	ojoEnder(x, 14.5, z);
}

void centroPortal() {
	glColor3ub(8, 10, 20);
	bloque(0, 12.5, 0, 24, 1, 24);

	//estrellas
	srand(7);
	for (int i = 0; i < 90; i++) {
		int x = rand() % 22 - 11;
		int z = rand() % 22 - 11;
		if (i % 4 < 1) {
			glColor3ub(120, 220, 170);
		}
		else {
			glColor3ub(255, 255, 255);
		}
		glPushMatrix();
		glTranslated(x, 13.1, z);
		glutSolidSphere(0.3, 6, 6);
		glPopMatrix();
	}
}

void portal() {
	//plataforma
	colorPiedra();
	bloque(0, 4, 0, 56, 8, 56);

	//escalon
	bloque(0, 2, 32, 24, 4, 8);

	//marco
	for (int i = -2; i <= 2; i++) {
		for (int k = -2; k <= 2; k++) {
			int lugar = 0;
			if (i < -1) {
				lugar++;
			}
			if (i > 1) {
				lugar++;
			}
			if (k < -1) {
				lugar++;
			}
			if (k > 1) {
				lugar++;
			}
			if (lugar > 0) {
				if (lugar < 2) {
					marcoPortal(i * 8, k * 8);
				}
			}
		}
	}

	//centro
	centroPortal();

	//lava
	lava(-4, 0.15, 36, 4);
}

//REPISA
void repisa() {
	//repisa
	colorPiedra();
	bloque(40, 8, -52, 48, 16, 24);

	//escalera
	glColor3ub(132, 132, 126);
	bloque(44, 6, -38, 24, 12, 4);
	bloque(44, 4, -34, 24, 8, 4);
	bloque(44, 2, -30, 24, 4, 4);

	//lava
	colorPiedra();
	bloque(54, 2, 0, 20, 4, 24);
	lava(46, 4.2, -8, 8);
}

//GENERADOR
void generador() {
	glPushMatrix();
	glTranslated(54, 16, -58);

	//base
	glColor3ub(30, 30, 40);
	bloque(0, 0.25, 0, 8, 0.5, 8);

	glColor3ub(45, 45, 60);
	for (int b = 0; b < 5; b++) {
		bloque(-4 + b * 2, 4, 4, 0.5, 8, 0.5);
		bloque(-4 + b * 2, 4, -4, 0.5, 8, 0.5);
		bloque(4, 4, -4 + b * 2, 0.5, 8, 0.5);
		bloque(-4, 4, -4 + b * 2, 0.5, 8, 0.5);
	}
	bloque(0, 8, 4, 8, 0.5, 0.5);
	bloque(0, 8, -4, 8, 0.5, 0.5);
	bloque(4, 8, 0, 0.5, 0.5, 8);
	bloque(-4, 8, 0, 0.5, 0.5, 8);

	glPushMatrix();
	giroBichito += velocidadBichito;
	if (giroBichito >= 360) {
		giroBichito = 0;
	}
	glTranslated(0, 4, 0);
	glRotated(giroBichito, 0, 1, 0);
	glColor3ub(150, 150, 160);
	bloque(0, 0, 0, 4, 1.2, 1.6);
	glPopMatrix();

	srand(3);
	glColor3ub(255, 160, 40);
	for (int i = 0; i < 8; i++) {
		int x = rand() % 6 - 3;
		int y = rand() % 7 + 1;
		int z = rand() % 6 - 3;
		glPushMatrix();
		glTranslated(x, y, z);
		glutSolidSphere(0.3, 6, 6);
		glPopMatrix();
	}

	glPopMatrix();
}

//OJO
void ojoFlotante() {
	giroOjo += velocidadOjo;
	if (giroOjo >= 360) {
		giroOjo = 0;
	}

	glPushMatrix();
	glRotated(giroOjo, 0, 1, 0);
	glTranslated(14, 27, 0);
	glRotated(giroOjo * 3, 0, 1, 0);

	glColor3ub(40, 110, 90);
	bloque(0, 0, 0, 3, 3, 3);
	glColor3ub(120, 220, 160);
	bloque(0, 0, 1.5, 1.6, 1.6, 0.3);
	glColor3ub(10, 20, 15);
	bloque(0, 0, 1.6, 0.6, 1.6, 0.3);

	glPopMatrix();
}

//Steve
void steveAntorcha() {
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
		glTranslated(posSteveX, posSteveY, posSteveZ);
		glRotated(giroSteve, 0, 1, 0);
		steve(70 + anguloPierna, -anguloPierna, -anguloPierna, anguloPierna, 0, 10);
		glPopMatrix();
	}
}

void escena() {
	piso();
	paredes();

	ventanaFondo(-38, 28);
	ventanaFondo(-18, 28);
	ventanaIzquierda(-34, 28);
	ventanaIzquierda(22, 28);

	portal();
	repisa();
	generador();
	ojoFlotante();

	//antorcha
	glPushMatrix();
	glTranslated(-62, 26, 30);
	glRotated(-30, 0, 0, 1);
	antorcha();
	glPopMatrix();

	steveAntorcha();
}

void dibujar() {
	inicializarLuces();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	camaraX = radio * cos(angulo);
	camaraZ = radio * sin(angulo);
	gluLookAt(camaraX, camaraY, camaraZ, 0, centroY, 0, 0, 1, 0);
	glClearColor(20 / 255.0, 18 / 255.0, 28 / 255.0, 1);

	glPushMatrix();
	escena();
	glPopMatrix();

	glutSwapBuffers();
}

void timerHundir(int t) {
	posSteveY -= 0.2;
	if (posSteveY > -4) {
		glutTimerFunc(20, timerHundir, 0);
	}
	else {
		verSteve = 0;
	}
}

void timerPortal(int t) {
	posSteveZ += 0.4;
	if (posSteveZ > -12) {
		posSteveY = 13;
	}
	if (posSteveZ < -4) {
		glutTimerFunc(20, timerPortal, 0);
	}
	else {
		caminando = 0;
		glutTimerFunc(300, timerHundir, 0);
	}
}

void timerSaltar2(int t) {
	posSteveY += 0.4;
	posSteveZ += 0.4;
	if (posSteveY < 16) {
		glutTimerFunc(20, timerSaltar2, 0);
	}
	else {
		posSteveY = 16;
		glutTimerFunc(0, timerPortal, 0);
	}
}

void timerGirar2(int t) {
	giroSteve += 3;
	if (giroSteve < 0) {
		glutTimerFunc(20, timerGirar2, 0);
	}
	else {
		glutTimerFunc(0, timerSaltar2, 0);
	}
}

void timerCaminar2(int t) {
	posSteveX -= 0.4;
	if (posSteveX > 0) {
		glutTimerFunc(20, timerCaminar2, 0);
	}
	else {
		glutTimerFunc(0, timerGirar2, 0);
	}
}

void timerSaltar1(int t) {
	posSteveY += 0.4;
	posSteveX -= 0.3;
	if (posSteveY < 8) {
		glutTimerFunc(20, timerSaltar1, 0);
	}
	else {
		posSteveY = 8;
		glutTimerFunc(0, timerCaminar2, 0);
	}
}

void timerCaminar1(int t) {
	posSteveX -= 0.4;
	if (posSteveX > 32) {
		glutTimerFunc(20, timerCaminar1, 0);
	}
	else {
		glutTimerFunc(0, timerSaltar1, 0);
	}
}

void timerGirar1(int t) {
	giroSteve -= 3;
	if (giroSteve > -90) {
		glutTimerFunc(20, timerGirar1, 0);
	}
	else {
		glutTimerFunc(0, timerCaminar1, 0);
	}
}

void timerBajar(int t) {
	posSteveY -= 0.2;
	posSteveZ += 0.2;
	if (posSteveY > 0) {
		glutTimerFunc(20, timerBajar, 0);
	}
	else {
		posSteveY = 0;
		glutTimerFunc(0, timerGirar1, 0);
	}
}

void timerEntrar(int t) {
	posSteveZ += 0.4;
	if (posSteveZ < -42) {
		glutTimerFunc(20, timerEntrar, 0);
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
	glutCreateWindow("Escena 5");
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerEntrar, 0);
	glutMainLoop();
	return 0;
}