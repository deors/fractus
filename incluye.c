/******************************
 *                            *
 * MHIDS Software - INCLUYE.C *
 *                            *
 ******************************/

// Librer¡as
#include <alloc.h>
#include <bios.h>
#include <conio.h>
#include <ctype.h>
#include <dir.h>
#include <direct.h>
#include <dos.h>
#include <graphics.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Macros
// Funciones y tipos
#define cua(x)  		   ( (x)*(x) )
#define maximo(x,y)     ( (x)>(y) ?  (x) : (y) )
#define minimo(x,y)     ( (x)<(y) ?  (x) : (y) )
#define vabs(x) 		   ( (x)< 0  ? -(x) : (x) )
#define ulong   		   unsigned long
#define file            FILE
// Constantes matem ticas
#define Pi              3.14159265358979323846
// Colores
#define Negro           0
#define RojoOscuro      1
#define Rojo            2
#define VerdeOscuro     3
#define Verde           4
#define AzulOscuro      5
#define Azul            6
#define GrisOscuro      7
#define Gris            8
#define AmarilloOscuro  9
#define Amarillo       10
#define Celeste        11
#define Turquesa       12
#define Marron         13
#define Naranja        14
#define Blanco         15
// Errores
#define NoVGA           0
#define NoRaton         1
#define NoMem           2
#define NoETem          3
#define NoLTem          4
#define NoElem          5
#define NoCFG           6
#define NoBreak         7
// Fuentes
#define France          1
#define Arial           2
#define Small           3
#define Courier			4
// Constantes booleanas
#define No              0
#define Si              1
#define Mal             0
#define Bien            1
#define Lee             0
#define Graba           1
// Botones
#define Dibuja          0
#define Pulsa           1
#define Suelta          2
#define Arriba          0
#define Abajo           1
#define Izquierda       2
#define Derecha         3
#define Bola				4
// Modos de v¡deo
#define _320x200        0
#define _640x400        1
#define _640x480        2
#define _800x600        3
#define _1024x768       4
#define _640x350        5
#define _1280x1024      6
// Estilos
#define Opaco           0
#define Continuo        1
// Fundidos
#define Out             0
#define In              1

// Estructuras
typedef struct { char r,g,b; }				  		color;
typedef struct { int  xmin,ymin,xmax,ymax;
					  char colorf,colort,*texto; }   opcion;

// Variables
extern int					ncol,resx,resy,xrat,yrat;
extern char					bizq,bder;
extern char  				fichero[];
extern char  				cabMHG[];
extern color            paleta[];

// Procedimientos
extern void 				Memoriza					(int,int,int,int,char);
extern void 				Recupera					(int,int,int,int,char);
extern char					LeeGrafico				(char[]);
extern char					HazGrafico				(char[]);
extern char 				CapturaTexto			(char,int,int,char[]);
extern int					CapturaEntero			(char,int,int,int,int);
extern float				CapturaReal				(char,int,int,float,float);
extern char   				Directorio       		(char,char[]);
extern void   				Error            		(char);
extern int    				Escribe           	(int,int,char,char,char*);
extern void     			InicializaVideo      (void);
extern void     			PonVideoVGA          (void);
extern char     			PonVideoSVGA         (char);
extern void     			PonPunto            	(int,int,char);
extern char   				LeePunto         		(int,int);
extern void   				Linea            		(int,int,int,int,char);
extern void   				Rectangulo       		(int,int,int,int,char);
extern void   				RectanguloRelleno		(int,int,int,int,char,char);
extern void 				InicializaColor		(void);
extern void   				PonColor            	(char,color);
extern color				LeeColor            	(char);
extern color				HazColor					(char,char,char);
extern void     			PonPaleta            (char);
extern char     			LeePaleta            (char[]);
extern char     			HazPaleta            (char[]);
extern void     			FundidoPaleta        (char);
extern void   				InicializaRaton     	(void);
extern void   				MuestraRaton       	(void);
extern void   				OcultaRaton      		(void);
extern char             EstadoRaton          (void);
extern char   				EsperaPulsar      	(void);
extern void   				EsperaSoltar      	(void);
extern void					MueveRaton				(int,int);
extern void     			PantallaRaton        (int,int,int,int);
extern char     			PerteneceRaton    	(int,int,int,int);
extern void					Pausa						(char);
extern void     			Ventana           	(int,int,int,int);
extern void     			Marco             	(int,int,int,int);
extern void     			Cuadro            	(int,int,int,int,char,char,char*);
extern void     			Boton             	(int,int,int,int,char,char,char,char*);
extern void     			Icono             	(int,int,char,char);
extern char     			Menu              	(opcion[],char);
extern void					DibujaMenu           (opcion[],char);
extern void     			VentanaError         (char*,char*);
extern void     			VentanaMensaje       (char*,char*);
extern void     			CuadroTexto       	(char,char,char,char,char,char,char*);
