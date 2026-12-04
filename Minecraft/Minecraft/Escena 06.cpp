#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 25;
float camaraZ = 0;

float radio = 120;
float angulo = 2.36;
float centroY = 55;

//variables de Steve
float velocidadSteve = 3;
float anguloEspada = 60;
float ladoEspada = 1;
float anguloPierna = 0;
float ladoPierna = 1;
float posSteveX = 44;
float posSteveY = -42;
float giroSteve = -90;
float giroCirculo = 0;
int persiguiendo = 0;

//variables del dragon
float giroDragon = 0;
float velocidadDragon = 0.5;
float anguloAla = 0;
float ladoAleteo = 1;
float velocidadAleteo = 1.5;

//variables de los cristales
float giroCristal = 0;
float velocidadCristal = 2;

GLUquadric* quad;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 700);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.15,0.15,0.2,1 };
	GLfloat luz_difusa[] = { 0.55,0.55,0.6,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 150,200,200,1 };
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

	GLfloat light_ambient1[] = { 0.05,0.05,0.05,1 };
	GLfloat light_difusse1[] = { 0.12,0.12,0.15,1 };
	GLfloat light_specular1[] = { 0.1,0.1,0.1,1 };

	float posicionLuz1[] = { -200,40,0,1 };
	float posicionLuz2[] = { 0,40,200,1 };
	float posicionLuz3[] = { 200,40,0,1 };
	float posicionLuz4[] = { 0,40,-200,1 };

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

void colorDiamante() {
	glColor3ub(74, 230, 215);
}

void colorBrilloDiamante() {
	glColor3ub(225, 255, 255);
}

void colorPiedraEnd() {
	glColor3ub(222, 222, 165);
}

void colorObsidiana() {
	glColor3ub(40, 28, 62);
}

void colorDragon() {
	glColor3ub(28, 26, 34);
}

void colorHueso() {
	glColor3ub(175, 175, 182);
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

	//espada
	if (lado < 0) {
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

//ISLA
void bloqueEnd(int i, int j, int k) {
	float x = i * 8 + 4;
	float y = j * 8 + 4;
	float z = k * 8 + 4;

	colorPiedraEnd();
	cubo(x, y, z);

	int s = (i * 7 + k * 13) % 4;
	if (s < 0) {
		s = -s;
	}
	glColor3ub(195, 195, 140);
	bloque(x - 2 + s, y + 4.05, z - 1, 2, 0.1, 1);
	bloque(x + 1, y + 4.05, z + 2 - s, 1, 0.1, 2);
}

void isla() {
	for (int i = -22; i <= 22; i++) {
		for (int k = -22; k <= 22; k++) {
			int d = i * i + k * k;

			int ruido = (i * 31 + k * 17) % 7;
			if (ruido < 0) {
				ruido = -ruido;
			}

			//escalera
			int nivel = 0;
			if (k > -2) {
				if (k < 0) {
					if (i > 1) {
						if (i < 5) {
							nivel = i - 1;
						}
						else {
							if (i < 6) {
								nivel = 3;
							}
						}
					}
				}
			}

			if (d < 350 + ruido * 12) {
				if (nivel < 1) {
					bloqueEnd(i, -1, k);
				}
			}
			if (d < 200 + ruido * 10) {
				if (nivel < 2) {
					bloqueEnd(i, -2, k);
				}
			}
			if (d < 80 + ruido * 6) {
				if (nivel < 3) {
					bloqueEnd(i, -3, k);
				}
			}
		}
	}

	//portal
	glColor3ub(8, 10, 20);
	bloque(44, -24.5, -4, 8, 1, 8);
	srand(7);
	for (int e = 0; e < 20; e++) {
		int x = rand() % 7 - 3;
		int z = rand() % 7 - 3;
		if (e % 4 < 1) {
			glColor3ub(120, 220, 170);
		}
		else {
			glColor3ub(255, 255, 255);
		}
		glPushMatrix();
		glTranslated(44 + x, -23.9, -4 + z);
		glutSolidSphere(0.3, 6, 6);
		glPopMatrix();
	}

	//escalera
	bloqueEnd(4, -4, -1);
	colorPiedraEnd();
	bloque(34, -22, -4, 4, 4, 8);
	bloque(26, -14, -4, 4, 4, 8);
	bloque(18, -6, -4, 4, 4, 8);

	for (int i = 2; i <= 8; i++) {
		for (int k = 3; k <= 8; k++) {
			bloqueEnd(i, 0, k);
		}
	}

	for (int i = -10; i <= -5; i++) {
		for (int k = 4; k <= 9; k++) {
			bloqueEnd(i, 0, k);
			if (i > -8) {
				if (k > 6) {
					bloqueEnd(i, 1, k);
				}
			}
		}
	}
}

//PILARES
void cristalEnd() {
	glColor3ub(60, 60, 60);
	bloque(0, 2, 0, 8, 4, 8);

	//fuego
	glColor3ub(255, 150, 40);
	bloque(0, 5.25, 0, 4, 2.5, 4);

	//cristal
	glPushMatrix();
	glTranslated(0, 12, 0);
	glRotated(giroCristal, 0, 1, 0);
	glRotated(45, 1, 0, 1);
	glColor3ub(230, 120, 210);
	glutSolidCube(4);
	glColor3ub(200, 200, 230);
	glutWireSphere(5, 8, 8);
	glRotated(45, 1, 0, 0);
	glutWireSphere(6.5, 6, 6);
	glPopMatrix();
}

void pilarObsidiana(float x, float z, float radioPilar, int alto) {
	glPushMatrix();
	glTranslated(x, -8, z);

	colorObsidiana();
	glPushMatrix();
	glRotated(-90, 1, 0, 0);
	gluCylinder(quad, radioPilar, radioPilar, alto, 8, 12);
	glTranslated(0, 0, alto);
	gluDisk(quad, 0, radioPilar, 8, 1);
	glPopMatrix();

	srand(9);
	glColor3ub(95, 60, 140);
	for (int i = 0; i < 120; i++) {
		float a = (rand() % 360) * 3.14159 / 180;
		int y = rand() % alto;
		glPushMatrix();
		glTranslated(radioPilar * cos(a), y, radioPilar * sin(a));
		glutSolidSphere(0.5, 6, 6);
		glPopMatrix();
	}

	//cristal
	glTranslated(0, alto, 0);
	cristalEnd();

	glPopMatrix();
}

//DRAGON
void alaDragon(int lado, float aleteo) {
	glPushMatrix();
	glTranslated(8 * lado, 5, 4);
	glRotated(aleteo * lado, 0, 0, 1);

	colorHueso();
	bloque(20 * lado, 0, 0, 40, 3, 3);

	glColor3ub(45, 40, 55);
	glBegin(GL_POLYGON);
	glVertex3d(0, 0, 0);
	glVertex3d(40 * lado, 0, 0);
	glVertex3d(40 * lado, 0, -30);
	glVertex3d(0, 0, -24);
	glEnd();

	colorHueso();
	bloque(19 * lado, 0.3, -13, 1, 0.6, 26);
	bloque(40 * lado, 0.3, -15, 1, 0.6, 30);

	glTranslated(40 * lado, 0, 0);
	glRotated(aleteo * 0.6 * lado, 0, 0, 1);

	colorHueso();
	bloque(18 * lado, 0, 0, 36, 2, 2);

	glColor3ub(38, 34, 48);
	glBegin(GL_TRIANGLES);
	glVertex3d(0, 0, 0);
	glVertex3d(36 * lado, 0, 0);
	glVertex3d(0, 0, -30);
	glEnd();

	glPopMatrix();
}

void cabezaDragon() {
	//craneo
	colorDragon();
	bloque(0, 0.5, 7, 14, 11, 14);
	bloque(0, -1.5, 19, 10, 5, 10);

	glColor3ub(70, 70, 80);
	bloque(-3.25, 1.1, 21.75, 1.5, 0.3, 1.5);
	bloque(3.25, 1.1, 21.75, 1.5, 0.3, 1.5);

	//cuernos
	colorHueso();
	bloque(-4, 8, 3.5, 2, 4, 3);
	bloque(4, 8, 3.5, 2, 4, 3);

	//mandibula
	glPushMatrix();
	glTranslated(0, -4, 4);
	glRotated(15, 1, 0, 0);
	glColor3ub(22, 20, 28);
	bloque(0, -1.5, 9.5, 9, 3, 19);
	glPopMatrix();

	//ojos
	glColor3ub(220, 60, 255);
	bloque(-7, 2, 10.5, 0.4, 2, 3);
	bloque(7, 2, 10.5, 0.4, 2, 3);
	glColor3ub(230, 120, 255);
	bloque(-3.5, 1.75, 14, 3, 1.5, 0.3);
	bloque(3.5, 1.75, 14, 3, 1.5, 0.3);
}

void dragon() {
	anguloAla += (velocidadAleteo * ladoAleteo);
	if (anguloAla >= 35) {
		ladoAleteo = -1;
	}
	if (anguloAla <= -10) {
		ladoAleteo = 1;
	}

	//cuerpo
	colorDragon();
	bloque(0, 0.5, 0, 16, 13, 32);

	colorHueso();
	for (int p = 0; p < 5; p++) {
		bloque(0, 8.5, -12.5 + p * 6, 2, 3, 3);
	}

	//patas
	colorDragon();
	bloque(-6, -10, 10, 4, 8, 4);
	bloque(6, -10, 10, 4, 8, 4);
	bloque(-6, -10, -12, 4, 8, 4);
	bloque(6, -10, -12, 4, 8, 4);

	//cuello
	glPushMatrix();
	glTranslated(0, 0, 16);
	for (int s = 0; s < 4; s++) {
		glRotated(-6 + 4 * sin(0.6 + s), 1, 0, 0);
		colorDragon();
		bloque(0, 0, 3.5, 8, 8, 7);
		colorHueso();
		bloque(0, 5, 3.5, 2, 2, 3);
		glTranslated(0, 0, 7);
	}
	cabezaDragon();
	glPopMatrix();

	//cola
	glPushMatrix();
	glTranslated(0, 0, -16);
	for (int s = 0; s < 10; s++) {
		glRotated(6 * sin(0.8 - s * 0.6), 0, 1, 0);
		glRotated(2, 1, 0, 0);
		float grosor = 6 - s * 0.3;
		colorDragon();
		bloque(0, 0, -3.5, grosor, grosor, 7);
		colorHueso();
		bloque(0, grosor / 2 + 1, -3.5, 1.6, 2, 3);
		glTranslated(0, 0, -7);
	}
	glPopMatrix();

	//alas
	alaDragon(1, anguloAla);
	alaDragon(-1, anguloAla);
}

//dragon
void dragonVolando() {
	giroDragon += velocidadDragon;
	if (giroDragon >= 360) {
		giroDragon = 0;
	}

	glPushMatrix();
	glTranslated(-60, 103, -50);
	glRotated(giroDragon, 0, 1, 0);
	glTranslated(110, 0, 0);
	glRotated(180, 0, 1, 0);
	glRotated(-15, 0, 0, 1);
	dragon();
	glPopMatrix();
}

//Steve
void stevePersiguiendo() {
	anguloEspada += (velocidadSteve * ladoEspada);
	if (anguloEspada >= 140) {
		ladoEspada = -1;
	}
	if (anguloEspada <= 60) {
		ladoEspada = 1;
	}

	anguloPierna += (velocidadSteve * ladoPierna);
	if (anguloPierna >= 30) {
		ladoPierna = -1;
	}
	if (anguloPierna <= -30) {
		ladoPierna = 1;
	}

	glPushMatrix();
	if (persiguiendo > 0) {
		giroCirculo += velocidadDragon;
		if (giroCirculo >= 360) {
			giroCirculo = 0;
		}
		glTranslated(-18, 0, -4);
		glRotated(giroCirculo, 0, 1, 0);
		glTranslated(22, 0, 0);
		glRotated(180, 0, 1, 0);
	}
	else {
		glTranslated(posSteveX, posSteveY, -4);
		glRotated(giroSteve, 0, 1, 0);
	}
	steve(anguloEspada, -anguloPierna, -anguloPierna, anguloPierna, -30, -20);
	glPopMatrix();
}

void escena() {
	isla();

	//pilares
	giroCristal += velocidadCristal;
	if (giroCristal >= 360) {
		giroCristal = 0;
	}
	pilarObsidiana(-60, -50, 14, 130);
	pilarObsidiana(70, -120, 10, 90);
	pilarObsidiana(-100, -80, 9, 80);
	pilarObsidiana(140, -20, 9, 70);
	pilarObsidiana(20, -130, 8, 75);

	dragonVolando();
	stevePersiguiendo();
}

void dibujar() {
	inicializarLuces();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	camaraX = radio * cos(angulo);
	camaraZ = radio * sin(angulo);
	gluLookAt(camaraX, camaraY, camaraZ, 0, centroY, 0, 0, 1, 0);
	glClearColor(32 / 255.0, 32 / 255.0, 46 / 255.0, 1);

	glPushMatrix();
	escena();
	glPopMatrix();

	glutSwapBuffers();
}

void timerGirar(int t) {
	giroSteve -= 3;
	if (giroSteve > -180) {
		glutTimerFunc(20, timerGirar, 0);
	}
	else {
		persiguiendo = 1;
	}
}

void timerCaminar(int t) {
	posSteveX -= 0.3;
	if (posSteveX > 4) {
		glutTimerFunc(20, timerCaminar, 0);
	}
	else {
		glutTimerFunc(0, timerGirar, 0);
	}
}

void timerSubir(int t) {
	posSteveX -= 0.3;
	posSteveY += 0.3;
	if (posSteveY < 0) {
		glutTimerFunc(20, timerSubir, 0);
	}
	else {
		posSteveY = 0;
		glutTimerFunc(0, timerCaminar, 0);
	}
}

void timerAvanzar(int t) {
	posSteveX -= 0.3;
	if (posSteveX > 40) {
		glutTimerFunc(20, timerAvanzar, 0);
	}
	else {
		glutTimerFunc(0, timerSubir, 0);
	}
}

void timerPortal(int t) {
	posSteveY += 0.3;
	if (posSteveY < -24) {
		glutTimerFunc(20, timerPortal, 0);
	}
	else {
		posSteveY = -24;
		glutTimerFunc(0, timerAvanzar, 0);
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
	glutCreateWindow("Escena 6");

	quad = gluNewQuadric();

	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerPortal, 0);
	glutMainLoop();
	return 0;
}