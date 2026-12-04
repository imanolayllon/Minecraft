#include <GL/glut.h>
#include <math.h>
#include <ctime>

#include <iostream>
using namespace std;

float camaraX = 0;
float camaraY = 40;
float camaraZ = 0;

float radio = 110;
float angulo = 1.75;
float centroY = 16;

//variables de Steve
float velocidadSteve = 2;
float anguloPierna = 0;
float ladoPierna = 1;
float posSteveX = -110;
float posSteveY = 0;
float posSteveZ = 20;
float giroSteve = 90;
int caminando = 1;

//variables de la puerta
float anguloPuerta = 90;

//variables del creeper
float velocidadCreeper = 0.3;
float posCreeperX = -60;
float ladoCreeper = 1;
float anguloPata = 0;
float ladoPata = 1;

void iniciarVentana(int w, int h) {
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(70, (float)w / (float)h, 1, 900);
}

void inicializarLuces() {
	GLfloat luz_ambiente[] = { 0.15,0.15,0.2,1 };
	GLfloat luz_difusa[] = { 0.35,0.35,0.45,1 };
	GLfloat luz_especular[] = { 0.1,0.1,0.1,1 };

	float reflejo[] = { 0,0,0,1 };
	float posicionLuz[] = { 60,150,150,1 };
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

	GLfloat luz_antorcha[] = { 0.6,0.4,0.15,1 };
	float posicionAntorcha[] = { 52,24,4,1 };

	glEnable(GL_LIGHT1);
	glLightfv(GL_LIGHT1, GL_DIFFUSE, luz_antorcha);
	glLightfv(GL_LIGHT1, GL_POSITION, posicionAntorcha);

	GLfloat light_ambient1[] = { 0.05,0.05,0.05,1 };
	GLfloat light_difusse1[] = { 0.1,0.1,0.12,1 };
	GLfloat light_specular1[] = { 0.1,0.1,0.1,1 };

	float posicionLuz2[] = { 0,20,150,1 };
	float posicionLuz3[] = { 150,20,0,1 };
	float posicionLuz4[] = { -150,20,0,1 };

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

void colorTierra() {
	glColor3ub(120, 88, 60);
}

void colorPasto() {
	glColor3ub(95, 150, 70);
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

//PLATAFORMA
void plataforma() {
	for (int i = -6; i <= 9; i++) {
		int kMax = 0;
		if (i < 0) {
			kMax = (i - 1) / 2;
		}
		for (int k = -8; k <= kMax; k++) {
			bloquePasto(i * 8 + 4, 4, k * 8 + 4);
		}
	}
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
	cerro(-12, -16, 5, 5);
	cerro(-3, -20, 4, 3);
	cerro(12, -17, 4, 4);
}

//ARBOLES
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

//CASA
void paredFrente(float z, int conPuerta, int lado) {
	colorTablon();
	if (conPuerta > 0) {
		bloque(26, 24, z, 20, 32, 1);
		bloque(54, 24, z, 20, 32, 1);
		bloque(40, 32, z, 8, 16, 1);
	}
	else {
		bloque(40, 24, z, 48, 32, 1);
	}

	colorTablonOscuro();
	for (int h = 0; h <= 16; h++) {
		int hueco = 0;
		if (conPuerta > 0) {
			hueco++;
		}
		if (h < 8) {
			hueco++;
		}
		if (hueco < 2) {
			bloque(40, 8 + h * 2, z + 0.6 * lado, 48, 0.3, 0.3);
		}
		else {
			bloque(26, 8 + h * 2, z + 0.6 * lado, 20, 0.3, 0.3);
			bloque(54, 8 + h * 2, z + 0.6 * lado, 20, 0.3, 0.3);
		}
	}

	for (int fila = 0; fila < 16; fila++) {
		for (int c = 0; c < 6; c++) {
			float xUnion = 16 + c * 8 + (fila % 2) * 4;
			int hueco = 0;
			if (conPuerta > 0) {
				hueco++;
			}
			if (fila < 8) {
				hueco++;
			}
			if (xUnion > 35) {
				hueco++;
			}
			if (xUnion < 45) {
				hueco++;
			}
			if (hueco < 4) {
				bloque(xUnion, 9 + fila * 2, z + 0.6 * lado, 0.3, 2, 0.3);
			}
		}
	}
}

void paredCostado(float x, int lado) {
	colorTablon();
	bloque(x, 24, -28, 1, 32, 40);

	colorTablonOscuro();
	for (int h = 0; h <= 16; h++) {
		bloque(x + 0.6 * lado, 8 + h * 2, -28, 0.3, 0.3, 40);
	}

	for (int fila = 0; fila < 16; fila++) {
		for (int c = 0; c < 5; c++) {
			float zUnion = -48 + c * 8 + (fila % 2) * 4;
			bloque(x + 0.6 * lado, 9 + fila * 2, zUnion, 0.3, 2, 0.3);
		}
	}
}

void columnaTronco(float x, float z) {
	colorTronco();
	bloque(x, 24, z, 8, 32, 8);

	colorCorteza();
	for (int v = 0; v < 3; v++) {
		bloque(x - 2.5 + v * 2.5, 24, z + 4, 0.4, 28, 0.4);
		bloque(x - 2.5 + v * 2.5, 24, z - 4, 0.4, 28, 0.4);
		bloque(x + 4, 24, z - 2.5 + v * 2.5, 0.4, 28, 0.4);
		bloque(x - 4, 24, z - 2.5 + v * 2.5, 0.4, 28, 0.4);
	}
}

void puerta() {
	glPushMatrix();
	glTranslated(36, 0, -7.6);
	glRotated(anguloPuerta, 0, 1, 0);

	//puerta
	glColor3ub(160, 120, 70);
	bloque(4, 16, 0, 8, 16, 0.8);

	glColor3ub(30, 30, 40);
	bloque(2.2, 21, 0.5, 2.6, 5, 0.3);
	bloque(5.8, 21, 0.5, 2.6, 5, 0.3);

	glColor3ub(130, 95, 55);
	bloque(4, 13, 0.5, 6, 6, 0.3);

	glColor3ub(70, 70, 70);
	bloque(6.8, 15, 0.7, 0.6, 1, 0.6);

	glPopMatrix();
}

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

void techo() {
	for (int n = 0; n < 4; n++) {
		float m = 4 - n * 6;
		glColor3ub(175, 140, 85);
		bloque(40, 42 + n * 4, -28, 48 + 2 * m, 4, 40 + 2 * m);

		colorTablonOscuro();
		bloque(40, 42 + n * 4, -8 + m + 0.1, 48 + 2 * m, 0.4, 0.4);
		bloque(40, 42 + n * 4, -48 - m - 0.1, 48 + 2 * m, 0.4, 0.4);
		bloque(16 - m - 0.1, 42 + n * 4, -28, 0.4, 0.4, 40 + 2 * m);
		bloque(64 + m + 0.1, 42 + n * 4, -28, 0.4, 0.4, 40 + 2 * m);
	}
}

void casa() {
	paredFrente(-8.5, 1, 1);
	paredFrente(-47.5, 0, -1);
	paredCostado(16.5, -1);
	paredCostado(63.5, 1);

	columnaTronco(18, -10);
	columnaTronco(62, -10);
	columnaTronco(18, -46);
	columnaTronco(62, -46);

	puerta();

	//antorcha
	glPushMatrix();
	glTranslated(52, 20, -6.5);
	glRotated(25, 1, 0, 0);
	antorcha();
	glPopMatrix();

	techo();
}

//CREEPER
void patasCreeper(float x, float z, float paso) {
	glPushMatrix();
	glTranslated(x, 6, z);
	glRotated(paso, 1, 0, 0);
	bloque(0, -3, 0, 4, 6, 4);
	glPopMatrix();
}

void creeper(float paso) {
	glPushMatrix();
	glScaled(0.5, 0.5, 0.5);

	//patas
	glColor3ub(75, 155, 65);
	patasCreeper(-2, 2, paso);
	patasCreeper(2, 2, -paso);
	patasCreeper(-2, -2, -paso);
	patasCreeper(2, -2, paso);

	//cuerpo
	glColor3ub(95, 175, 85);
	bloque(0, 12, 0, 8, 12, 4);

	glColor3ub(140, 210, 130);
	bloque(-1, 11, 2, 2, 2, 0.4);
	glColor3ub(60, 130, 55);
	bloque(2, 15, 2, 2, 2, 0.4);

	//cabeza
	glColor3ub(95, 175, 85);
	bloque(0, 22, 0, 8, 8, 8);

	//cara
	glColor3ub(20, 25, 20);
	bloque(-2, 23, 4, 2, 2, 0.4);
	bloque(2, 23, 4, 2, 2, 0.4);
	bloque(0, 20.5, 4, 2, 3, 0.4);
	bloque(0, 20, 4, 4, 2, 0.4);
	bloque(-1.5, 18.5, 4, 1, 1, 0.4);
	bloque(1.5, 18.5, 4, 1, 1, 0.4);

	glPopMatrix();
}

//CIELO
void luna() {
	glColor3ub(235, 235, 220);
	bloque(-20, 110, -330, 36, 36, 3);

	//crateres
	glColor3ub(185, 185, 175);
	bloque(-26, 118, -328, 8, 8, 1);
	bloque(-11, 103, -328, 6, 6, 1);
	glColor3ub(200, 200, 190);
	bloque(-16, 120, -328, 4, 4, 1);
	bloque(-30, 102, -328, 4, 4, 1);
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
	glTranslated(posSteveX, posSteveY, posSteveZ);
	glRotated(giroSteve, 0, 1, 0);
	steve(anguloPierna, -anguloPierna, -anguloPierna, anguloPierna, 0, 0);
	glPopMatrix();
}

//creeper
void creeperCaminando() {
	posCreeperX += (velocidadCreeper * ladoCreeper);
	if (posCreeperX >= -20) {
		ladoCreeper = -1;
	}
	if (posCreeperX <= -100) {
		ladoCreeper = 1;
	}

	anguloPata += (velocidadSteve * ladoPata);
	if (anguloPata >= 20) {
		ladoPata = -1;
	}
	if (anguloPata <= -20) {
		ladoPata = 1;
	}

	glPushMatrix();
	glTranslated(posCreeperX, 0, -78);
	glRotated(90 * ladoCreeper, 0, 1, 0);
	creeper(anguloPata);
	glPopMatrix();
}

void escena() {
	estrellas();
	luna();
	piso();
	plataforma();
	cerros();
	casa();

	//arboles
	roble(-92, 48, -124, 5);
	roble(100, 40, -132, 4);

	//arboles
	roble(-124, 0, -20, 6);
	roble(124, 0, -60, 6);
	roble(-160, 0, 60, 6);
	roble(160, 0, 40, 5);
	roble(150, 0, -150, 6);
	roble(-170, 0, -170, 7);

	//bloque
	bloquePasto(4, 4, 12);

	steveCaminando();
	creeperCaminando();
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

void timerCerrar(int t) {
	anguloPuerta -= 2;
	if (anguloPuerta > 0) {
		glutTimerFunc(20, timerCerrar, 0);
	}
}

void timerEntrar(int t) {
	posSteveZ -= 0.4;
	if (posSteveZ > -26) {
		glutTimerFunc(20, timerEntrar, 0);
	}
	else {
		caminando = 0;
		glutTimerFunc(300, timerCerrar, 0);
	}
}

void timerSubir(int t) {
	posSteveY += 0.4;
	posSteveZ -= 0.2;
	if (posSteveY < 8) {
		glutTimerFunc(20, timerSubir, 0);
	}
	else {
		posSteveY = 8;
		glutTimerFunc(0, timerEntrar, 0);
	}
}

void timerAcercar(int t) {
	posSteveZ -= 0.4;
	if (posSteveZ > 12) {
		glutTimerFunc(20, timerAcercar, 0);
	}
	else {
		glutTimerFunc(0, timerSubir, 0);
	}
}

void timerGirar(int t) {
	giroSteve += 3;
	if (giroSteve < 180) {
		glutTimerFunc(20, timerGirar, 0);
	}
	else {
		glutTimerFunc(0, timerAcercar, 0);
	}
}

void timerLlegar(int t) {
	posSteveX += 0.5;
	if (posSteveX < 40) {
		glutTimerFunc(20, timerLlegar, 0);
	}
	else {
		glutTimerFunc(0, timerGirar, 0);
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
	glutCreateWindow("Escena 2");
	glutReshapeFunc(iniciarVentana);
	glutDisplayFunc(dibujar);
	glutSpecialFunc(teclado);
	glutTimerFunc(0, timer, 0);
	glutTimerFunc(1000, timerLlegar, 0);
	glutMainLoop();
	return 0;
}