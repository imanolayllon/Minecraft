#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 28;
float camaraZ = 0;

float radio = 65;
float angulo = 0.8;
float centroY = 10;

//variables de Steve
float velocidadSteve = 2;
float anguloPierna = 0;
float ladoPierna = 1;
float anguloBrazo = 0;
float posSteveX = -4;
float posSteveZ = -40;
float giroSteve = 0;
int caminando = 1;
int conHacha = 1;
int conAntorcha = 0;

//variables del cofre
float anguloTapa = 0;

//variables de la puerta
float anguloPuerta = 90;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 900);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.2,0.2,0.2,1 };
	GLfloat luz_difusa[] = { 0.55,0.55,0.55,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 10,50,30,1 };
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

	GLfloat luz_antorcha[] = { 0.3,0.22,0.1,1 };
	float posicionAntorcha[] = { 6,24,-18,1 };

	glEnable(GL_LIGHT1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, luz_antorcha);
	glLightfv(GL_LIGHT1, GL_POSITION, posicionAntorcha);

	GLfloat light_ambient1[] = { 0.02,0.02,0.02,1 };
	GLfloat light_difusse1[] = { 0.1,0.1,0.1,1 };
	GLfloat light_specular1[] = { 0.1,0.1,0.1,1 };

	float posicionLuz2[] = { 0,20,60,1 };
	float posicionLuz3[] = { 60,20,0,1 };
	float posicionLuz4[] = { -40,20,40,1 };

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

void colorMadera() {
	glColor3ub(140, 100, 55);
}

void colorTablon() {
	glColor3ub(190, 155, 95);
}

void colorTablonOscuro() {
	glColor3ub(125, 95, 55);
}

void colorTronco() {
	glColor3ub(120, 88, 50);
}

void colorCorteza() {
	glColor3ub(75, 55, 32);
}

void colorMaderaOscura() {
	glColor3ub(105, 72, 38);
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
		if (conHacha > 0) {
			glPushMatrix();
			glTranslated(0, -9, 0);
			glRotated(90, 1, 0, 0);
			hacha();
			glPopMatrix();
		}

		//antorcha
		if (conAntorcha > 0) {
			glPushMatrix();
			glTranslated(0, -10, 0);
			glRotated(90, 1, 0, 0);
			antorcha();
			glPopMatrix();
		}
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
	brazoSteve(-1, brazoDer, 4);
	brazoSteve(1, brazoIzq, 4);

	//cabeza
	cabezaSteve(giroCabeza, inclinarCabeza);

	glPopMatrix();
}

//PISO
void piso() {
	for (int i = -3; i < 3; i++) {
		for (int k = -3; k < 3; k++) {
			int tono = (i * 7 + k * 3 + 60) % 3;
			if (tono < 1) {
				glColor3ub(170, 125, 75);
			}
			else {
				if (tono < 2) {
					glColor3ub(160, 117, 68);
				}
				else {
					glColor3ub(178, 132, 80);
				}
			}
			cubo(i * 8 + 4, -4, k * 8 + 4);
		}
	}

	glColor3ub(110, 78, 42);
	for (int t = 0; t <= 12; t++) {
		bloque(0, 0.05, -24 + t * 4, 48, 0.1, 0.3);
	}
}

//PAREDES
void paredFondo(float z) {
	colorTablon();
	bloque(-16, 16, -28, 16, 32, 8);
	bloque(12, 16, -28, 24, 32, 8);
	bloque(-4, 24, -28, 8, 16, 8);

	colorTablonOscuro();
	for (int h = 0; h <= 16; h++) {
		if (h < 8) {
			bloque(-16, h * 2, z, 16, 0.3, 0.3);
			bloque(12, h * 2, z, 24, 0.3, 0.3);
		}
		else {
			bloque(0, h * 2, z, 48, 0.3, 0.3);
		}
	}

	for (int fila = 0; fila < 16; fila++) {
		for (int c = 0; c < 6; c++) {
			float xUnion = -24 + c * 8 + (fila % 2) * 4;
			int hueco = 0;
			if (fila < 8) {
				hueco++;
			}
			if (xUnion > -9) {
				hueco++;
			}
			if (xUnion < 1) {
				hueco++;
			}
			if (hueco < 3) {
				bloque(xUnion, 1 + fila * 2, z, 0.3, 2, 0.3);
			}
		}
	}
}

void paredIzquierda(float x) {
	colorTablon();
	bloque(-28, 16, 0, 8, 32, 48);

	colorTablonOscuro();
	for (int h = 0; h <= 16; h++) {
		bloque(x, h * 2, 0, 0.3, 0.3, 48);
	}

	for (int fila = 0; fila < 16; fila++) {
		for (int c = 0; c < 6; c++) {
			float zUnion = -24 + c * 8 + (fila % 2) * 4;
			bloque(x, 1 + fila * 2, zUnion, 0.3, 2, 0.3);
		}
	}
}

void columnaTronco(float x, float z) {
	colorTronco();
	bloque(x, 16, z, 8, 32, 8);

	colorCorteza();
	for (int v = 0; v < 3; v++) {
		bloque(x - 2.5 + v * 2.5, 16, z + 4, 0.4, 28, 0.4);
		bloque(x - 2.5 + v * 2.5, 16, z - 4, 0.4, 28, 0.4);
		bloque(x + 4, 16, z - 2.5 + v * 2.5, 0.4, 28, 0.4);
		bloque(x - 4, 16, z - 2.5 + v * 2.5, 0.4, 28, 0.4);
	}
}

void paredes() {
	paredFondo(-23.9);
	paredFondo(-32.1);
	paredIzquierda(-23.9);
	paredIzquierda(-32.1);
	columnaTronco(-28, -28);

	colorMaderaOscura();
	bloque(-16, 1, -23.5, 16, 2, 1);
	bloque(12, 1, -23.5, 24, 2, 1);
	bloque(-23.5, 1, 0, 1, 2, 48);

	//pasillo
	glColor3ub(170, 125, 75);
	cubo(-4, -4, -28);
	cubo(-4, -4, -36);
	cubo(-4, -4, -44);
}

//PUERTA
void puerta() {
	glPushMatrix();
	glTranslated(-8, 0, -24.4);
	glRotated(-anguloPuerta, 0, 1, 0);

	//puerta
	glColor3ub(160, 120, 70);
	bloque(4, 8, 0, 8, 16, 0.8);

	glColor3ub(30, 30, 40);
	bloque(2.2, 13, 0.5, 2.6, 5, 0.3);
	bloque(5.8, 13, 0.5, 2.6, 5, 0.3);

	glColor3ub(130, 95, 55);
	bloque(4, 5, 0.5, 6, 6, 0.3);

	glColor3ub(70, 70, 70);
	bloque(6.8, 7, 0.7, 0.6, 1, 0.6);

	glPopMatrix();
}

//CAMA
void patasCama(float x, float z) {
	colorMaderaOscura();
	bloque(x, 1, z, 2, 2, 2);
}

void cama() {
	//patas
	patasCama(-21, -12);
	patasCama(-11, -12);
	patasCama(-21, 8);
	patasCama(-11, 8);

	//marco
	colorMadera();
	bloque(-16, 3.25, -2, 14, 2.5, 24);

	//frazada
	glColor3ub(175, 30, 30);
	bloque(-16, 5.5, 1.25, 13, 2, 16.5);
	glColor3ub(140, 20, 20);
	bloque(-16, 5.6, -0.4, 13.2, 2.1, 1.2);

	//sabana
	glColor3ub(235, 235, 235);
	bloque(-16, 5.4, -10.25, 13, 1.8, 6.5);

	//almohada
	glColor3ub(250, 250, 250);
	bloque(-16, 7, -10.25, 9, 1.5, 4.5);
}

//COFRE
void cofre() {
	//cuerpo
	glColor3ub(160, 105, 50);
	bloque(6, 3.5, -18.5, 10, 7, 9);

	glColor3ub(60, 40, 25);
	bloque(6, 7, -18.5, 9.6, 0.4, 8.6);
	glColor3ub(40, 25, 15);
	bloque(6, 6.5, -18.5, 9, 1, 8);

	//antorcha
	if (conAntorcha < 1) {
		glPushMatrix();
		glTranslated(10, 7.6, -16.5);
		glRotated(90, 0, 0, 1);
		glScaled(0.6, 0.6, 0.6);
		antorcha();
		glPopMatrix();
	}

	//hacha
	if (conHacha < 1) {
		glPushMatrix();
		glTranslated(9, 7.6, -20.5);
		glRotated(90, 0, 0, 1);
		glScaled(0.6, 0.6, 0.6);
		hacha();
		glPopMatrix();
	}

	//tapa
	glPushMatrix();
	glTranslated(6, 7.2, -23);
	glRotated(-anguloTapa, 1, 0, 0);

	glColor3ub(170, 112, 55);
	bloque(0, 1.5, 4.5, 10, 3, 9);

	//cerrojo
	glColor3ub(190, 190, 195);
	bloque(0, 0, 9.3, 1.6, 2.6, 0.6);

	glPopMatrix();
}

//MESA
void mesaTrabajo() {
	glPushMatrix();
	glTranslated(17, 0, -18);

	//cuerpo
	glColor3ub(165, 120, 70);
	bloque(0, 5, 0, 10, 10, 10);

	colorMaderaOscura();
	bloque(0, 9.5, 0, 10.2, 1, 10.2);

	//tapa
	glColor3ub(185, 140, 85);
	bloque(0, 10.1, 0, 9, 0.3, 9);
	glColor3ub(80, 55, 30);
	bloque(-1.5, 10.3, 0, 0.3, 0.2, 9);
	bloque(1.5, 10.3, 0, 0.3, 0.2, 9);
	bloque(0, 10.3, -1.5, 9, 0.2, 0.3);
	bloque(0, 10.3, 1.5, 9, 0.2, 0.3);

	colorMaderaOscura();
	bloque(-3, 5.5, 5, 1, 5, 0.4);
	bloque(1.5, 4.5, 5, 1, 5, 0.4);
	glColor3ub(150, 150, 150);
	bloque(-2.5, 7.5, 5, 3, 1, 0.4);
	bloque(1.5, 7.5, 5, 3, 1.5, 0.4);

	colorMaderaOscura();
	bloque(5, 5.5, -2.5, 0.4, 5, 1);
	glColor3ub(120, 120, 120);
	bloque(5, 7, -1, 0.4, 2, 3);
	glColor3ub(70, 70, 70);
	bloque(5, 4, 2.5, 0.4, 4, 2);

	glPopMatrix();
}

//ALFOMBRA
void alfombra() {
	glColor3ub(120, 60, 140);
	bloque(0, 0.2, 8, 20, 0.4, 14);
	glColor3ub(160, 90, 180);
	bloque(0, 0.3, 8, 16, 0.4, 10);
}

//estrellas
void estrellas() {
	srand(25);
	glColor3ub(255, 255, 230);

	for (int i = 0; i < 400; i++) {
		int pared = rand() % 4;
		int x = rand() % 600 - 300;
		int y = rand() % 220 + 30;

		glPushMatrix();
		glRotated(90 * pared, 0, 1, 0);
		glTranslated(x, y, -300);
		glutSolidSphere(0.8, 6, 6);
		glPopMatrix();
	}

	//arriba
	for (int i = 0; i < 150; i++) {
		int x = rand() % 600 - 300;
		int z = rand() % 600 - 300;

		glPushMatrix();
		glTranslated(x, 260, z);
		glutSolidSphere(0.8, 6, 6);
		glPopMatrix();
	}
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

	glPushMatrix();
	glTranslated(posSteveX, 0, posSteveZ);
	glRotated(giroSteve, 0, 1, 0);
	steve(anguloPierna + anguloBrazo, -anguloPierna, -anguloPierna, anguloPierna, 0, 10);
	glPopMatrix();
}

void escena() {
	estrellas();
	piso();
	paredes();
	puerta();
	alfombra();
	cama();
	cofre();
	mesaTrabajo();

	//antorcha
	glPushMatrix();
	glTranslated(6, 19, -22);
	glRotated(30, 1, 0, 0);
	antorcha();
	glPopMatrix();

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
	glClearColor(25 / 255.0, 27 / 255.0, 40 / 255.0, 1);

	glPushMatrix();
	escena();
	glPopMatrix();

	glutSwapBuffers();
}

void timerIrCama(int t) {
	posSteveX -= 0.3;
	if (posSteveX > -3) {
		glutTimerFunc(20, timerIrCama, 0);
	}
	else {
		caminando = 0;
	}
}

void timerGirar3(int t) {
	giroSteve += 3;
	if (giroSteve < 270) {
		glutTimerFunc(20, timerGirar3, 0);
	}
	else {
		glutTimerFunc(0, timerIrCama, 0);
	}
}

void timerCerrar(int t) {
	anguloTapa -= 2;
	if (anguloTapa > 0) {
		glutTimerFunc(20, timerCerrar, 0);
	}
	else {
		anguloBrazo = 0;
		caminando = 1;
		glutTimerFunc(300, timerGirar3, 0);
	}
}

void timerCambiar(int t) {
	conHacha = 0;
	conAntorcha = 1;
	glutTimerFunc(800, timerCerrar, 0);
}

void timerAbrir(int t) {
	anguloTapa += 2;
	if (anguloTapa < 80) {
		glutTimerFunc(20, timerAbrir, 0);
	}
	else {
		glutTimerFunc(800, timerCambiar, 0);
	}
}

void timerGirar2(int t) {
	giroSteve += 3;
	if (giroSteve < 180) {
		glutTimerFunc(20, timerGirar2, 0);
	}
	else {
		caminando = 0;
		anguloBrazo = 60;
		glutTimerFunc(300, timerAbrir, 0);
	}
}

void timerCaminar(int t) {
	posSteveX += 0.3;
	if (posSteveX < 6) {
		glutTimerFunc(20, timerCaminar, 0);
	}
	else {
		glutTimerFunc(0, timerGirar2, 0);
	}
}

void timerGirar1(int t) {
	giroSteve += 3;
	if (giroSteve < 90) {
		glutTimerFunc(20, timerGirar1, 0);
	}
	else {
		caminando = 1;
		glutTimerFunc(0, timerCaminar, 0);
	}
}

void timerCerrarPuerta(int t) {
	anguloPuerta -= 2;
	if (anguloPuerta > 0) {
		glutTimerFunc(20, timerCerrarPuerta, 0);
	}
	else {
		glutTimerFunc(300, timerGirar1, 0);
	}
}

void timerEntrar(int t) {
	posSteveZ += 0.3;
	if (posSteveZ < -8) {
		glutTimerFunc(20, timerEntrar, 0);
	}
	else {
		caminando = 0;
		glutTimerFunc(300, timerCerrarPuerta, 0);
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
	glutCreateWindow("Escena 3");
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerEntrar, 0);
	glutMainLoop();
	return 0;
}