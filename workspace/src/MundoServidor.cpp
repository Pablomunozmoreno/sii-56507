// Mundo.cpp: implementation of the CMundo class.
//
//////////////////////////////////////////////////////////////////////#include <fstream>
#include "MundoServidor.h"
#include "glut.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

//Librerias FIFO
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/mman.h>
//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CMundo::CMundo()
{
	Init();
    }

CMundo::~CMundo()
{
close(fd);
	servidor.Close();
	for (size_t i=0;i<conexiones.size();i++) conexiones[i].Close();
}

void CMundo::InitGL()
{
	//Habilitamos las luces, la renderizacion y el color de los materiales
	glEnable(GL_LIGHT0);
	glEnable(GL_LIGHTING);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_COLOR_MATERIAL);
	
	glMatrixMode(GL_PROJECTION);
	gluPerspective( 40.0, 800/600.0f, 0.1, 150);
}

void print(char *mensaje, int x, int y, float r, float g, float b)
{
	glDisable (GL_LIGHTING);

	glMatrixMode(GL_TEXTURE);
	glPushMatrix();
	glLoadIdentity();

	glMatrixMode(GL_PROJECTION);
	glPushMatrix();
	glLoadIdentity();
	gluOrtho2D(0, glutGet(GLUT_WINDOW_WIDTH), 0, glutGet(GLUT_WINDOW_HEIGHT) );

	glMatrixMode(GL_MODELVIEW);
	glPushMatrix();
	glLoadIdentity();

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_BLEND);
	glColor3f(r,g,b);
	glRasterPos3f(x, glutGet(GLUT_WINDOW_HEIGHT)-18-y, 0);
	int len = strlen (mensaje );
	for (int i = 0; i < len; i++) 
		glutBitmapCharacter (GLUT_BITMAP_HELVETICA_18, mensaje[i] );
		
	glMatrixMode(GL_TEXTURE);
	glPopMatrix();

	glMatrixMode(GL_PROJECTION);
	glPopMatrix();

	glMatrixMode(GL_MODELVIEW);
	glPopMatrix();

	glEnable( GL_DEPTH_TEST );
}
void CMundo::OnDraw()
{
	//Borrado de la pantalla	
   	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//Para definir el punto de vista
	glMatrixMode(GL_MODELVIEW);	
	glLoadIdentity();
	
	gluLookAt(0.0, 0, 17,  // posicion del ojo
		0.0, 0.0, 0.0,      // hacia que punto mira  (0,0,0) 
		0.0, 1.0, 0.0);      // definimos hacia arriba (eje Y)    

	/////////////////
	///////////
	//		AQUI EMPIEZA MI DIBUJO
	char cad[100];
	sprintf(cad,"Jugador1: %d",puntos1);
	print(cad,10,0,1,1,1);
	sprintf(cad,"Jugador2: %d",puntos2);
	print(cad,650,0,1,1,1);
	int i;
	for(i=0;i<paredes.size();i++)
		paredes[i].Dibuja();

	fondo_izq.Dibuja();
	fondo_dcho.Dibuja();
	jugador1.Dibuja();
	jugador2.Dibuja();
	esfera.Dibuja();

	/////////////////
	///////////
	//		AQUI TERMINA MI DIBUJO
	////////////////////////////

	//Al final, cambiar el buffer
	glutSwapBuffers();
}


#include <signal.h>

void CMundo::OnTimer(int value)
{
    // La partida solo avanza cuando estan conectados los dos jugadores
    if (conexiones.size() >= 2) {
        jugador1.Mueve(0.025f);
        jugador2.Mueve(0.025f);
        esfera.Mueve(0.025f);
        int i;
        for(i=0;i<paredes.size();i++)
        {
            paredes[i].Rebota(esfera);
            paredes[i].Rebota(jugador1);
            paredes[i].Rebota(jugador2);
        }

        jugador1.Rebota(esfera);
        jugador2.Rebota(esfera);

        if(fondo_izq.Rebota(esfera))
        {
            esfera.centro.x=0;
            esfera.centro.y=rand()/(float)RAND_MAX;
            esfera.velocidad.x=2+2*rand()/(float)RAND_MAX;
            esfera.velocidad.y=2+2*rand()/(float)RAND_MAX;
            puntos2++;

            char mensaje[100];
            sprintf(mensaje, "Jugador 2 marca 1 punto, lleva un total de %d puntos.", puntos2);
            write(fd, mensaje, strlen(mensaje) + 1);
            if(puntos2>=3){
                close(fd);
                exit(0);
            }
        }

        if(fondo_dcho.Rebota(esfera))
        {
            esfera.centro.x=0;
            esfera.centro.y=rand()/(float)RAND_MAX;
            esfera.velocidad.x=-2-2*rand()/(float)RAND_MAX;
            esfera.velocidad.y=-2-2*rand()/(float)RAND_MAX;
            puntos1++;

            char mensaje[100];
            sprintf(mensaje, "Jugador 1 marca 1 punto, lleva un total de %d puntos.", puntos1);
            write(fd, mensaje, strlen(mensaje) + 1);
            if(puntos1>=3){
                close(fd);
                exit(0);
            }
        }
    }

    // Enviar las coordenadas a todos los clientes conectados (tamaño fijo)
    char cad[200];
    memset(cad, 0, sizeof(cad));
    sprintf(cad, "%f %f %f %f %f %f %f %f %f %f %d %d",
        esfera.centro.x, esfera.centro.y,
        jugador1.x1, jugador1.y1, jugador1.x2, jugador1.y2,
        jugador2.x1, jugador2.y1, jugador2.x2, jugador2.y2,
        puntos1, puntos2);
    pthread_mutex_lock(&mutex);
    for (size_t k=0; k<conexiones.size(); k++)
        conexiones[k].Send(cad, sizeof(cad));
    pthread_mutex_unlock(&mutex);
}

void CMundo::OnKeyboardDown(unsigned char key, int x, int y)
{
    switch(key)
    {
    case 'a':jugador1.velocidad.x=-1;break;
    case 'd':jugador1.velocidad.x=1;break;
    case 's':jugador1.velocidad.y=-4;break;
    case 'w':jugador1.velocidad.y=4;break;
    case 'l':jugador2.velocidad.y=-4;break;
    case 'o':jugador2.velocidad.y=4;break;
    }
}

// Argumentos que se pasan al hilo de cada cliente
struct ArgsHilo {
    CMundo* mundo;
    int indice;
};

void* hilo_comandos(void* d)
{
    ArgsHilo* a = (ArgsHilo*) d;
    CMundo* p = a->mundo;
    int indice = a->indice;
    delete a;
    p->RecibeComandosJugador(indice);
    return NULL;
}

void* hilo_conexiones(void* d)
{
    CMundo* p = (CMundo*) d;
    p->GestionaConexiones();
    return NULL;
}

void CMundo::GestionaConexiones()
{
    while (1) {
        // Accept es bloqueante: espera a que se conecte un cliente
        Socket s = servidor.Accept();

        char nombre[100];
        memset(nombre, 0, sizeof(nombre));
        if (s.Receive(nombre, sizeof(nombre)) < 0) {
            s.Close();
            continue;
        }

        pthread_mutex_lock(&mutex);
        if (conexiones.size() >= 2) {
            pthread_mutex_unlock(&mutex);
            printf("Conexion rechazada (ya hay dos jugadores): %s\n", nombre);
            s.Close();
            continue;
        }
        conexiones.push_back(s);
        nombres.push_back(nombre);
        int indice = conexiones.size() - 1;
        pthread_mutex_unlock(&mutex);

        printf("Cliente %d conectado: %s\n", indice + 1, nombre);

        // Un hilo por cliente para recibir sus teclas
        ArgsHilo* args = new ArgsHilo;
        args->mundo = this;
        args->indice = indice;
        pthread_t th;
        pthread_create(&th, NULL, hilo_comandos, args);
        pthread_detach(th);
    }
}

void CMundo::RecibeComandosJugador(int indice)
{
    while (1) {
        usleep(10);
        char cad[100];
        // Receive devuelve -1 si el cliente cierra la conexion
        if (conexiones[indice].Receive(cad, sizeof(cad)) < 0) break;
        unsigned char key;
        sscanf(cad, "%c", &key);
        if (indice == 0) {
            // Primer cliente: raqueta izquierda
            if(key=='s')jugador1.velocidad.y=-4;
            if(key=='w')jugador1.velocidad.y=4;
        } else {
            // Segundo cliente: raqueta derecha
            if(key=='l')jugador2.velocidad.y=-4;
            if(key=='o')jugador2.velocidad.y=4;
        }
    }
}

void CMundo::Init()
{
    Plano p;
    //pared inferior
    p.x1=-7;p.y1=-5;
    p.x2=7;p.y2=-5;
    paredes.push_back(p);

    //superior
    p.x1=-7;p.y1=5;
    p.x2=7;p.y2=5;
    paredes.push_back(p);

    fondo_izq.r=0;
    fondo_izq.x1=-7;fondo_izq.y1=-5;
    fondo_izq.x2=-7;fondo_izq.y2=5;

    fondo_dcho.r=0;
    fondo_dcho.x1=7;fondo_dcho.y1=-5;
    fondo_dcho.x2=7;fondo_dcho.y2=5;

    //a la izq
    jugador1.g=0;
    jugador1.x1=-6;jugador1.y1=-1;
    jugador1.x2=-6;jugador1.y2=1;

    //a la dcha
    jugador2.g=0;
    jugador2.x1=6;jugador2.y1=-1;
    jugador2.x2=6;jugador2.y2=1;

    esfera.velocidad.x=3.0f;
    esfera.velocidad.y=3.0f;

    puntos1=0;
    puntos2=0;

    pthread_mutex_init(&mutex, NULL);
    // Si un cliente se desconecta, que el servidor no muera por SIGPIPE
    signal(SIGPIPE, SIG_IGN);
    // Reservamos sitio para que el vector no se reubique mientras los hilos lo usan
    conexiones.reserve(4);
    nombres.reserve(4);

    // Abrir la tuberia del logger en modo escritura
    fd = open("tuberia", O_WRONLY);
    if (fd < 0) {
        perror("No se pudo abrir la tuberia para escritura");
    }

    // Socket de conexion: enlazar a IP y puerto y escuchar
    char ip[] = "127.0.0.1";
    int puerto = 12345;
    if (servidor.InitServer(ip, puerto) < 0) {
        printf("No se pudo iniciar el servidor en %s:%d\n", ip, puerto);
        exit(1);
    }

    // Hilo que acepta conexiones de clientes
    pthread_create(&thid1, NULL, hilo_conexiones, this);
}
