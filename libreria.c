/*******************************
 *                             *
 * MHIDS Software - LIBRERIA.C *
 *                             *
 *******************************/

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

// Mensajes
char *mensajes_error[]={
	" Error de ejecuci¢n ",
	"Programa detenido.",
	"Heap libre:     ",
	"Far heap libre: ",
	"Tarjeta gr fica VGA no encontrada o hubo un error grave durante",
	"su inicializaci¢n.",
	"Compruebe la causa del problema y reintente.",
	"Driver de rat¢n no encontrado o hubo un error grave durante",
	"su inicializaci¢n.",
	"Compruebe la causa del problema y reintente.",
	"No hay suficiente memoria base libre o hubo un problema grave",
	"al inicializar la memoria. Intente solucionarlo liberando programas",
	"residentes o drivers especiales de memoria y reintente.",
	"No fue posible crear un fichero temporal en su disco duro.",
	"Compruebe que la unidad en la que ejecut¢ el programa tiene",
	"aproximadamente 300 kbytes libres y reintente.",
	"No fue posible leer un fichero temporal creado anteriormente",
	"en su disco duro. Compruebe que el disco duro no tiene alg£n tipo",
	"de defecto y reintente.",
	"Alguno de los componentes del programa falla o est  corrupto.",
	"Reinstale el programa y reintente. Si el problema persiste",
	"contacte con el distribuidor del programa.",
	"No se pudo leer el fichero de configuraci¢n o resulta impo-",
	"sible crear uno nuevo. Compruebe el estado del fichero, sus",
	"atributos y el espacio libre en el disco.",
	"Programa detenido a petici¢n del usuario.",
	"",
	""};

// Men£s
opcion menu_directorio[10]={
	{479,138,584,158,Gris,Negro,"Principio"},
	{479,158,584,178,Gris,Negro,""},
	{479,178,584,198,Gris,Negro,""},
	{479,198,584,218,Gris,Negro,"Final"},
	{479,246,584,266,Gris,Negro,"Cambiar unidad"},
	{479,266,584,286,Gris,Negro,"Cambiar directorio"},
	{479,286,584,306,Gris,Negro,"Cambiar m scara"},
	{479,334,584,354,VerdeOscuro,Blanco,"Seleccionar fichero"},
	{479,354,584,374,RojoOscuro,Blanco,"Cancelar"},
	{ 60,159,469,368,0,0,""}};
opcion menu_ventanaerror[1]={
	{430,260,530,280,Gris,Negro,"Aceptar"}};

// Variables
		 void  				*bufferboton;
		 int     			svga,mcga,ncol,resx,resy,xrat,yrat;
		 char  				bizq,bder,numbot=No,raton=No;
		 char  				fichero[MAXPATH];
		 char  				cabMHF[]="MHIDS Fuente\x1A";
		 char  				cabMHG[]="MHIDS Gr fico\x1A";
		 char  				cabMHP[]="MHIDS Paleta\x1A";
		 char  				letraactual=No;
		 int   				altofuente,tipofile;
		 int   				ancholetra[97];
		 long  				bytesletra[97];
		 char					numalm='0',ficalm[]="temp. ";
		 color				paleta[256];

// Drivers de v¡deo
extern int far _cdecl	EGAVGA_driver_far[];
extern int far _cdecl	SVGA256_driver_far[];
extern int far _cdecl   VGA256_driver_far[];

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
extern void             InicializaColor      (void);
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
extern char					EstadoRaton				(void);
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

extern int huge 			XDetecta					(void);
extern int      			XLeeDirectorio     	(char[]);

// C¢digo
// Almacenar
void Memoriza(int xmin,int ymin,int xmax,int dy,char veces)
	{
	char i;
	file *f;
	int y0,y1;
	unsigned size;
	void *buffer;

	y0=ymin;
	y1=y0+dy-1;
	size=imagesize(xmin,ymin,xmax,ymin+dy-1);
	if (numalm==9)
		Error(NoETem);
	else
		ficalm[5]=numalm++;
	if ((f=fopen(ficalm,"wb"))==NULL) Error(NoETem);
	if ((buffer=malloc(size))==NULL) Error(NoMem);
	for (i=0;i<veces;i++)
		{
		getimage(xmin,y0,xmax,y1,buffer);
		y0=y1+1;
		y1=y0+dy-1;
		if (fwrite(buffer,size,1,f)!=1) Error(NoETem);
		}
	free(buffer);
	fclose(f);
	}
void Recupera(int xmin,int ymin,int xmax,int dy,char veces)
	{
   char i;
	file *f;
	int y0,y1;
	unsigned size;
	void *buffer;

	y0=ymin;
	y1=y0+dy-1;
	size=imagesize(xmin,ymin,xmax,ymin+dy-1);
	if (numalm==0)
		Error(NoLTem);
	else
		ficalm[5]=--numalm;
	if ((f=fopen(ficalm,"rb"))==NULL) Error(NoLTem);
	if ((buffer=malloc(size))==NULL) Error(NoMem);
	for (i=0;i<veces;i++)
		{
		if (fread(buffer,size,1,f)!=1) Error(NoLTem);
		putimage(xmin,y0,buffer,COPY_PUT);
		y0=y1+1;
		y1=y0+dy-1;
		}
	free(buffer);
	fclose(f);
	remove(ficalm);
	}
char LeeGrafico(char fichero[])
	{
	char *buffer,cadena[14],l;
	color paleta[256];
	file *f;
	int cabecera[121],i,j,k=0,modov,veces,y0,y1;
	unsigned size;

	if ((f=fopen(fichero,"rb"))==NULL) return Mal;
	fread(&cadena,sizeof(cadena),1,f);
	fread(&cabecera,sizeof(cabecera),1,f);
	cadena[14]='\0';
	if (strcmp(cadena,cabMHG)!=0) return Mal;
	if (cabecera[0]!=1) return Mal;
	modov=cabecera[3];
	veces=cabecera[4];
	size =resx*(resy/veces);
	PonVideoSVGA(modov);
	l=0;
	do
		{
		if (fread(&paleta[l],3,1,f)!=1) return Bien+1;
		PonColor(l,paleta[l]);
		}
	while (l++!=255);
	for (l=0;l<veces;l++,k=0)
		{
		if ((buffer=(char *)malloc(size))==NULL) Error(NoMem);
		if (fread(buffer,size,1,f)!=1)
			{
			free(buffer);
			return Bien+1;
			}
		y0=l*resy/veces;
		y1=(l+1)*resy/veces;
		for (i=y0;i<y1;i++)
			for (j=0;j<resx;j++)
				PonPunto(j,i,*(buffer+(k++)));
		free(buffer);
		}
	fclose(f);
	return Bien;
	}
char HazGrafico(char fichero[])
	{
	char *buffer,l;
	file *f;
	int cabecera[121],i,j,k=0,modov,veces,y0,y1;
	unsigned size;

	if (resx== 320 && resy== 200) { modov=0; veces= 2; }
	if (resx== 640 && resy== 350) { modov=5; veces= 8; }
	if (resx== 640 && resy== 400) { modov=1; veces= 8; }
	if (resx== 640 && resy== 480) { modov=2; veces=10; }
	if (resx== 800 && resy== 600) { modov=3; veces=16; }
	if (resx==1024 && resy== 768) { modov=4; veces=32; }
	if (resx==1280 && resy==1024) { modov=6; veces=64; }
	cabecera[0]=1;
	cabecera[1]=resx;
	cabecera[2]=resy;
	cabecera[3]=modov;
	cabecera[4]=veces;
	size=resx*(resy/veces);
	for (l=5;l<121;l++) cabecera[l]=0;
	if ((f=fopen(fichero,"wb"))==NULL) return Mal;
	if (fwrite(&cabMHG,strlen(cabMHG),1,f)!=1) return Mal;
	if (fwrite(&cabecera,sizeof(cabecera),1,f)!=1) return Mal;
	l=0;
	do
		if (fwrite(&paleta[l],3,1,f)!=1) return Mal;
	while (l++!=255);
	for (l=0;l<veces;l++,k=0)
		{
		if ((buffer=(char *)malloc(size))==NULL) Error(NoMem);
		y0=l*resy/veces;
		y1=(l+1)*resy/veces;
		for (i=y0;i<y1;i++)
			for (j=0;j<resx;j++)
				 *(buffer+(k++))=LeePunto(j,i);
		if (fwrite(buffer,size,1,f)!=1)
			{
			free(buffer);
			return Mal;
			}
		free(buffer);
		}
	fclose(f);
	return Bien;
	}

// Capturar
char CapturaTexto(char lon,int x,int y,char cadena[])
	{
	char c,d[]=" ",l=0;

	Marco(x,y,x+4+8*lon,y+21);
	for (c=0;c<lon;c++) cadena[c]=' ';
	x+=3;
	do
		{
		if (bioskey(1)==-1) Error(NoBreak);
		c=tolower(getch());
		if (c==27) return Mal;
		if (c==13) break;
		if (c==8 && l>0)
			{
			d[0]=cadena[--l];
			cadena[l]=' ';
			x-=Escribe(0,0,0,Small,d)+1;
			Escribe(-x,y+5,Blanco,Small,d);
			}
		if (c>=0x20 && c<=0x7e && l<lon)
			{
			cadena[l++]=d[0]=c;
			Escribe(-x,y+5,Negro,Small,d);
			x+=Escribe(0,0,0,Small,d)+1;
			}
		}
	while (l<lon+1);
	cadena[l]='\0';
	return Bien;
	}
int CapturaEntero(char lon,int x,int y,int min,int max)
	{
	char c,cadena[16],d[]=" ",l=1,nosigno=min<0?0:1,signo=0;
	int numero=0,xo;

	Marco(x,y,x+12+(lon-1)*5,y+21);
	for (c=0;c<lon;c++) cadena[c]=' ';
	xo=x;
	x+=9;
	do
		{
		if (bioskey(1)==-1) Error(NoBreak);
		c=getch();
		if (c==27) return min-2;
		if (c==13) break;
		if (c==8 && l>1)
			{
			d[0]=cadena[--l];
			cadena[l]=' ';
			x-=Escribe(0,0,0,Small,d)+1;
			Escribe(-x,y+5,Blanco,Small,d);
			}
		if (c>='0' && c<='9' && l<lon)
			{
			cadena[l++]=d[0]=c;
			Escribe(-x,y+5,Negro,Small,d);
			x+=Escribe(0,0,0,Small,d)+1;
			}
		if (c=='-' && nosigno==0)
			if (signo==0)
				{
				signo=1;
				cadena[0]=d[0]=c;
				Escribe(-xo-6,y+5,Negro,Small,d);
				}
			else
				{
				signo=0;
				cadena[0]=d[0]=c;
				Escribe(-xo-6,y+5,Blanco,Small,d);
				}
		}
	while (l<lon+1);
	numero=atoi(cadena);
	if (numero<min || numero>max)
		return min-1;
	else
		return numero;
	}
float CapturaReal(char lon,int x,int y,float min,float max)
	{
	char c,cadena[16],d[]=" ",l=1,nosigno=min<0?0:1,punto=0,signo=0;
	int xo;
	float numero=0;

	Marco(x,y,x+12+(lon-1)*5,y+21);
	for (c=0;c<lon;c++) cadena[c]=' ';
	xo=x;
	x+=9;
	do
		{
		if (bioskey(1)==-1) Error(NoBreak);
		c=getch();
		if (c==27) return min-2;
		if (c==13) break;
		if (c==8 && l>1)
			{
			d[0]=cadena[--l];
			if (cadena[l]=='.') punto=0;
			cadena[l]=' ';
			x-=Escribe(0,0,0,Small,d)+1;
			Escribe(-x,y+5,Blanco,Small,d);
			}
		if (c>='0' && c<='9' && l<lon)
			{
			cadena[l++]=d[0]=c;
			Escribe(-x,y+5,Negro,Small,d);
			x+=Escribe(0,0,0,Small,d)+1;
			}
		if (c=='.' && punto==0)
			{
			punto=1;
			cadena[l++]=d[0]=c;
			Escribe(-x,y+5,Negro,Small,d);
			x+=Escribe(0,0,0,Small,d)+1;
			}
		if (c=='-' && nosigno==0)
			if (signo==0)
				{
				signo=1;
				cadena[0]=d[0]=c;
				Escribe(-xo-6,y+5,Negro,Small,d);
				}
			else
				{
				signo=0;
				cadena[0]=d[0]=c;
				Escribe(-xo-6,y+5,Blanco,Small,d);
				}
		}
	while (l<lon+1);
	numero=atof(cadena);
	if (numero<min || numero>max)
		return min-1;
	else
		return numero;
	}

// Directorio
char Directorio(char acceso,char mascara[])
	{
	char buffer[512],c,ctl1=Si,ctl2=No,disco0,disco1,n1,n2,op;
	char nombre[512][43],discos[26];
	char direc0[MAXPATH],direc1[MAXPATH],cadena[MAXPATH];
	file *f;
	int i,j,num,nini=0;

	Memoriza(50,80,589,60,5);
	Ventana(50,80,589,379);
	Escribe(320,84,Blanco,Arial,"Explorando el directorio");
	Cuadro(54,109,585,133,Gris,Negro,"Directorio actual");
	Cuadro(54,138,475,374,Gris,Negro,"Listado de los ficheros");
	Escribe(-105,146,Negro,Small,"Nombre");
	Escribe(-230,146,Negro,Small,"Fecha");
	Escribe(-332,146,Negro,Small,"Hora");
	Escribe(-414,146,Negro,Small,"Tama¤o");
	Marco(58,157,471,370);
	DibujaMenu(menu_directorio,9);
	Icono(526,166,Negro,Arriba);
	Icono(526,186,Negro,Abajo);

	disco0=getdisk();
	getcwd(direc0,MAXPATH);

	do
		{
		if (ctl1==Si)
			{
			ctl1=No;
			disco1=getdisk();
			getcwd(direc1,MAXPATH);
			strcpy(cadena,direc1);
			if (cadena[strlen(cadena)-1]!='\\') strcat(cadena,"\\");
			strcat(cadena,mascara);
			for (j=0;j<strlen(cadena);j++) cadena[j]=tolower(cadena[j]);
			RectanguloRelleno(61,117,580,127,Gris,Gris);
			setdisk(disco0);
			chdir(direc0);
			Escribe(-61,117,Negro,Small,cadena);
			setdisk(disco1);
			chdir(direc1);
			num=minimo(XLeeDirectorio(cadena),512);
			if ((f=fopen("temp","ra"))==NULL) Error(NoETem);
			for (i=0;i<maximo(num,15);i++)
				{
				fgets(nombre[i],43,f);
				for (j=0;j<strlen(nombre[i]);j++) nombre[i][j]=tolower(nombre[i][j]);
				}
			fclose(f);
			remove("temp");
			RectanguloRelleno(60,159,469,367,Blanco,Blanco);
			setdisk(disco0);
			chdir(direc0);
			for (i=0;i<15;i++) Escribe(-62,i*14+158,Negro,Courier,nombre[nini+i]);
			setdisk(disco1);
			chdir(direc1);
			}
		op=Menu(menu_directorio,10);
		switch (op)
			{
			case 0:
				if (nini!=0 && num>15)
					{
					nini=0;
					ctl1=Si;
					}
				break;
			case 1:
				if (nini>=1 && num>15)
					{
					nini--;
					ctl1=Si;
					}
				break;
			case 2:
				if (nini<num-15 && num>15)
					{
					nini++;
					ctl1=Si;
					}
				break;
			case 3:
				if (nini!=num-15 && num>15)
					{
					nini=num-15;
					ctl1=Si;
					}
				break;
			case 4:
				for (c=0;c<26;c++)
					{
					setdisk(c);
					if (c==getdisk()) discos[c]=Si; else discos[c]=No;
					}
				setdisk(disco0);
				chdir(direc0);
				Memoriza(189,214,449,52,1);
				Ventana(189,214,449,265);
				Escribe(320,218,Blanco,Arial,"Seleccione una unidad");
				for (c=0;c<26;c++)
					{
					cadena[0]=c+'A';
					cadena[1]='\0';
					Escribe(197+9.8*c,245,discos[c]==Si?Negro:GrisOscuro,Small,cadena);
					}
				ctl1=No;
				do
					{
					c=toupper(getch());
					if (c==27 || discos[c-'A']==Si) ctl1=Si;
					}
				while (ctl1==No);
				Recupera(189,214,449,52,1);
				if (c==27)
					{
					ctl1=No;
					break;
					}
/*				if (c=='A' || c=='B')
					{
					i=biosdisk(4,c-'A',0,0,0,1,buffer);
					if (!i&0x02)
						{
						VentanaError("El disquete no est  preparado","Compruebe el motivo y reintente");
						ctl1=No;
						break;
						}
					}
*/				setdisk(c-'A');
				ctl1=Si;
				ctl2=No;
				nini=0;
				break;
			case 5:
				if (ctl2==Si)
					{
					if (nombre[nini+n1][13]!='<') break;
					for (c=0;c<13;c++)
						{
						if (nombre[nini+n1][c]==' ')
							{
							cadena[c]='\0';
							break;
							}
						else
							cadena[c]=nombre[nini+n1][c];
						}
					chdir(cadena);
					ctl1=Si;
					ctl2=No;
					nini=0;
					}
				break;
			case 6:
				setdisk(disco0);
				chdir(direc0);
				Memoriza(189,214,449,52,1);
				Ventana(189,214,449,265);
				Escribe(320,218,Blanco,Arial,"Escriba la nueva m scara");
				c=CapturaTexto(12,267,240,cadena);
				Recupera(189,214,449,52,1);
				setdisk(disco1);
				chdir(direc1);
				if (c==Bien)
					{
					strcpy(mascara,cadena);
					ctl1=Si;
					ctl2=No;
					nini=0;
					}
				break;
			case 7:
				switch (acceso)
					{
					case Lee:
						if (ctl2==Si)
							{
							if (nombre[nini+n1][13]=='<') break;
							strcpy(fichero,direc1);
							if (cadena[strlen(fichero)-1]!='\\') strcat(fichero,"\\");
							for (c=0;c<13;c++)
								{
								if (nombre[nini+n1][c]==' ')
									{
									cadena[c]='\0';
									break;
									}
								else
									cadena[c]=nombre[nini+n1][c];
								}
							strcat(fichero,cadena);
							setdisk(disco0);
							chdir(direc0);
							Recupera(50,80,589,60,5);
							return Bien;
							}
						break;
					case Graba:
						setdisk(disco0);
						chdir(direc0);
						Memoriza(189,214,449,52,1);
						Ventana(189,214,449,265);
						Escribe(320,218,Blanco,Arial,"Escriba el nombre del fichero");
						c=CapturaTexto(12,267,240,cadena);
						Recupera(189,214,449,52,1);
						setdisk(disco1);
						chdir(direc1);
						if (c==Bien)
							{
							if ((f=fopen(cadena,"rb"))!=NULL)
								{
								fclose(f);
								VentanaError("El fichero seleccionado ya existe","");
								}
							else
								{
								strcpy(fichero,direc1);
								if (cadena[strlen(fichero)-1]!='\\') strcat(fichero,"\\");
								strcat(fichero,cadena);
								setdisk(disco0);
								chdir(direc0);
								Recupera(50,80,589,60,5);
								return Bien;
								}
							}
						break;
					}
				break;
			case 9:
				n1=(int)((yrat-159)/14);
				if (nini+n1>num-1) break;
				setdisk(disco0);
				chdir(direc0);
				if (ctl2==No)
					n2=n1;
				if (n1!=n2)
					{
					RectanguloRelleno(60,n2*14+159,469,(n2+1)*14+159-1,Blanco,Blanco);
					Escribe(-62,n2*14+158,Negro,Courier,nombre[nini+n2]);
					}
				RectanguloRelleno(60,n1*14+159,469,(n1+1)*14+159-1,Negro,Negro);
				Escribe(-62,n1*14+159,Blanco,Courier,nombre[nini+n1]);
				ctl2=Si;
				n2=n1;
				setdisk(disco1);
				chdir(direc1);
				break;
			}
		}
	while (op!=10 && op!=8);
	setdisk(disco0);
	chdir(direc0);
	Recupera(50,80,589,60,5);
	return Mal;
	}
	int XLeeDirectorio(char mascara[])
		{
		file *f;
		int i,num=0;
		struct ffblk ffblk;

		if ((f=fopen("temp","wa"))==NULL) Error(NoETem);
		do
			{
			if (num==0)
				i=findfirst(mascara,&ffblk,FA_NORMAL|FA_DIREC|FA_ARCH);
			else
				i=findnext(&ffblk);
			if (i || !strcmp(ffblk.ff_name,"TEMP\0")) continue;
			num++;

			if (ffblk.ff_attrib&FA_DIREC)
				{
				if (fprintf(f,"%-12s <dir>\n",ffblk.ff_name)==EOF) Error(NoETem);
				}
			else
				{
				if (fprintf(f,"%-12s %02u-%02u-%04u %02u:%02u:%02u %8ld\n",ffblk.ff_name,ffblk.ff_fdate&0x001f,(ffblk.ff_fdate&0x01e0)>>5,((ffblk.ff_fdate&0xfe00)>>9)+1980,(ffblk.ff_ftime&0xf800)>>11,(ffblk.ff_ftime&0x07e0)>>5,(ffblk.ff_ftime&0x001f)*2,ffblk.ff_fsize)==EOF) Error(NoETem);
				}
			}
		while (!i);
		if (num<15)
			for (i=num-1;i<15;i++)
				if (fprintf(f,"\n")==EOF) Error(NoETem);
		fclose(f);
		return num;
		}

// Errores
void Error(char numerr)
	{
	char mensaje,salida;

	restorecrtmode();
	clrscr();
	CuadroTexto(1,1,80,(numerr==NoMem)?8:6,1,Blanco,mensajes_error[0]);
	gotoxy(3,2);
	printf("Error %d:",numerr);
	gotoxy(12,2); printf("%s",mensajes_error[(numerr+1)*3+1]);
	gotoxy(12,3); printf("%s",mensajes_error[(numerr+1)*3+2]);
	gotoxy(12,4); printf("%s",mensajes_error[(numerr+1)*3+3]);
	if (numerr==NoMem)
		{
		gotoxy(12,5); printf("%s%u",mensajes_error[2],coreleft());
		gotoxy(12,6); printf("%s%lu",mensajes_error[3],farcoreleft());
		}
	gotoxy(3,(numerr==NoMem)?7:5);
	printf("%s\n\n",mensajes_error[1]);
   textcolor(7);
	textbackground(0);
	remove("arial.mhf");
	remove("france.mhf");
	remove("small.mhf");
	remove("courier.mhf");
	exit(Mal);
	}

// Fuentes
int Escribe(int x,int y,char col,char tipo,char *texto)
	{
	char c,k,l,n,*pixel,cadena[13];
	file *f;
	int i,j,anchot=0,ancho[100];
	long pos[100];

	if (!(l=strlen(texto))) return 0;
	if ((f=fopen((tipo==France)?"france.mhf":(tipo==Arial)?"arial.mhf":(tipo==Small)?"small.mhf":"courier.mhf","rb"))==NULL) Error(NoElem);
	if (tipo!=letraactual)
		{
		letraactual=tipo;
		fread(&cadena,13,1,f);
		fread(&tipofile,sizeof(tipofile),1,f);
		fread(&altofuente,sizeof(altofuente),1,f);
		cadena[13]='\0';
		if (strcmp(cadena,cabMHF)) Error(NoElem);
		if (tipofile!=0 && tipofile!=1) Error(NoElem);
		for (n=0;n<97;n++)
			{
			if (fread(&ancholetra[n],sizeof(ancholetra[n]),1,f)!=1) Error(NoElem);
   	   if (fread(&bytesletra[n],sizeof(bytesletra[n]),1,f)!=1) Error(NoElem);
      	}
   	}
	for (n=0;n<l;anchot=anchot+ancho[n],n++)
      {
		c=texto[n];
		if (c>= 33 && c<= 47)	{ pos[n]=bytesletra[c-33+64];	 ancho[n]=ancholetra[c-33+64];  									continue; }
		if (c>= 48 && c<= 57)	{ pos[n]=bytesletra[c-48+27];  ancho[n]=ancholetra[c-48+27];  									continue; }
		if (c>= 58 && c<= 64)	{ pos[n]=bytesletra[c-58+79];	 ancho[n]=ancholetra[c-58+79];  									continue; }
		if (c>= 65 && c<= 78)	{ pos[n]=bytesletra[c-65];     ancho[n]=ancholetra[c-65];     									continue; }
		if (c>= 79 && c<= 90)	{ pos[n]=bytesletra[c-79+15];  ancho[n]=ancholetra[c-79+15];  									continue; }
		if (c>= 91 && c<= 93)	{ pos[n]=bytesletra[c-91+86];  ancho[n]=ancholetra[c-91+86];  									continue; }
		if (c>= 97 && c<=110)	{ pos[n]=bytesletra[c-97+37];  ancho[n]=ancholetra[c-97+37];  									continue; }
		if (c>=111 && c<=122)	{ pos[n]=bytesletra[c-111+52]; ancho[n]=ancholetra[c-111+52]; 									continue; }
		if (c>=123 && c<=125)	{ pos[n]=bytesletra[c-123+89]; ancho[n]=ancholetra[c-123+89]; 									continue; }
		if (c=='¥')          	{ pos[n]=bytesletra[14];		 ancho[n]=ancholetra[14];       									continue; }
		if (c=='¤')          	{ pos[n]=bytesletra[51];		 ancho[n]=ancholetra[51];       									continue; }
		if (c==' ')          	{ pos[n]=bytesletra[92];       ancho[n]=ancholetra[92];       									continue; }
		if (c=='‚')          	{ pos[n]=bytesletra[93];		 ancho[n]=ancholetra[93];       									continue; }
		if (c=='¡')          	{ pos[n]=bytesletra[94];       ancho[n]=ancholetra[94];       									continue; }
		if (c=='¢')          	{ pos[n]=bytesletra[95];       ancho[n]=ancholetra[95];       									continue; }
		if (c=='£')          	{ pos[n]=bytesletra[96];       ancho[n]=ancholetra[96];       									continue; }
		if (c==' ')          	{ pos[n]=-1;						 ancho[n]=(tipo==Courier)?ancholetra[8]:ancholetra[8]+1;	continue; }
		else                 	{ pos[n]=-1;                   ancho[n]=0;                    									continue; }
		}
   anchot=anchot+l-1;
	if (x==0 && y==0 && col==0)
		{
		fclose(f);
		return anchot;
		}
	if (x>0)
		x=x-anchot/2;
	else
		x=-x;
	for (n=0;n<l;n++)
		{
		c=texto[n];
		if (pos[n]==-1)
			{
			x+=ancho[n]+1;
			continue;
			}
		fseek(f,pos[n],SEEK_SET);
		if ((pixel=(char *)malloc(ancho[n]*altofuente))==NULL) Error(NoMem);
		fread(pixel,ancho[n]*altofuente,1,f);
		for (j=y;j<y+altofuente;j++)
			for (i=x;i<x+ancho[n];i++)
				{
				k=*(pixel+((i-x)+(j-y)*ancho[n]));
				if (tipofile==0 && k!=0)
					PonPunto(i,j,col);
				else if (tipofile==1)
					PonPunto(i,j,k);
				}
		free(pixel);
		x+=ancho[n]+1;
		}
	fclose(f);
	return anchot;
	}

// Gr ficos
void InicializaVideo(void)
	{
	char i;
	int driver,modo;

	svga=installuserdriver("SVGA256",XDetecta);
	mcga=installuserdriver("VGA256",XDetecta);
	registerfarbgidriver(EGAVGA_driver_far);
	registerfarbgidriver(SVGA256_driver_far);
	registerfarbgidriver(VGA256_driver_far);
	detectgraph(&driver,&modo);
	if(graphresult()!=grOk) Error(NoVGA);
	}
	int huge XDetecta(void)
		{
		return _320x200;
		}
void PonVideoVGA(void)
	{
	char i;
	int driver,modo;

	FundidoPaleta(Out);
	driver=VGA;
	modo=VGAHI;
	closegraph();
	initgraph(&driver,&modo,"");
	if (graphresult()!=grOk) Error(NoVGA);
	for (i=0;i<16;i++) setpalette(i,i);
	PonPaleta(No);
	resx=640;
	resy=480;
	ncol=16;
	}
char PonVideoSVGA(char modov)
	{
	int driver,modo;

	FundidoPaleta(Out);
	if (modov==_320x200)
		driver=mcga;
	else
		driver=svga;
	modo=modov;
	closegraph();
	initgraph(&driver,&modo,"");
	if (graphresult()!=grOk)
		{
		PonVideoVGA();
		return Mal;
		}
	PonPaleta(No);
	resx=1+getmaxx();
	resy=1+getmaxy();
	ncol=240;
	return Bien;
	}
void PonPunto(int x,int y,char color)
	{
	putpixel(x,y,color);
	}
char LeePunto(int x,int y)
	{
	return getpixel(x,y);
	}
void Linea(int x1,int y1,int x2,int y2,char color)
	{
	setcolor(color);
	line(x1,y1,x2,y2);
	}
void Rectangulo(int x1,int y1,int x2,int y2,char color)
	{
	Linea(x1,y1,x2,y1,color);
	Linea(x2,y1,x2,y2,color);
	Linea(x2,y2,x1,y2,color);
	Linea(x1,y2,x1,y1,color);
	}
void RectanguloRelleno(int x1,int y1,int x2,int y2,char color,char fondo)
	{
	int i;

	Linea(x1,y1,x2,y1,color);
	Linea(x2,y1,x2,y2,color);
	Linea(x2,y2,x1,y2,color);
	Linea(x1,y2,x1,y1,color);
	for (i=y1+1;i<y2;i++)
		Linea(x1+1,i,x2-1,i,fondo);
	}

// Colores
void InicializaColor(void)
	{
	char i=16;

	paleta[ 0]=HazColor( 0, 0, 0);
	paleta[ 1]=HazColor(40, 0, 0);
	paleta[ 2]=HazColor(60,10,10);
	paleta[ 3]=HazColor( 0,32,16);
	paleta[ 4]=HazColor(10,60,10);
	paleta[ 5]=HazColor( 0,16,32);
	paleta[ 6]=HazColor(10,10,60);
	paleta[ 7]=HazColor(32,32,32);
	paleta[ 8]=HazColor(48,48,48);
	paleta[ 9]=HazColor(40,40,16);
	paleta[10]=HazColor(60,60,10);
	paleta[11]=HazColor(40,45,60);
	paleta[12]=HazColor(25,55,60);
	paleta[13]=HazColor(40,15,15);
	paleta[14]=HazColor(50,30,15);
	paleta[15]=HazColor(60,60,60);
	do
		paleta[i]=HazColor(0,0,0);
	while (i++!=255);
	}
void PonColor(char i,color col)
	{
	outportb(0x3c8,i);
	outportb(0x3c9,col.r);
	outportb(0x3c9,col.g);
	outportb(0x3c9,col.b);
	}
color LeeColor(char i)
	{
	color col;

	outportb(0x3c7,i);
	col.r=inportb(0x3c9);
	col.g=inportb(0x3c9);
	col.b=inportb(0x3c9);
	return col;
	}
color HazColor(char r,char g,char b)
	{
	color col;

	col.r=r;
	col.g=g;
	col.b=b;
	return col;
	}
void PonPaleta(char modo)
	{
	char i=0;

	do
		switch (modo)
			{
			case No:	PonColor(i,HazColor(0,0,0));	break;
			case Si:	PonColor(i,paleta[i]);			break;
			}
	while (i++!=255);
   }
char LeePaleta(char fichero[])
	{
	char cadena[13],i=16;
	file *f;

	if ((f=fopen(fichero,"rb"))==NULL) return Mal;
	fread(&cadena,13,1,f);
	cadena[13]='\0';
	if (strcmp(cadena,cabMHP)) return Mal;
	do
		if (fread(&paleta[i],3,1,f)!=1) return Mal;
	while (i++!=255);
	fclose(f);
	return Bien;
	}
char HazPaleta(char fichero[])
	{
	char i=16;
	file *f;

	if ((f=fopen(fichero,"wb"))==NULL) return Mal;
	if (fwrite(&cabMHP,13,1,f)!=1) return Mal;
	do
		if (fwrite(&paleta[i],3,1,f)!=1) return Mal;
	while (i++!=255);
	fclose(f);
	return Bien;
	}
void FundidoPaleta(char modo)
	{
	char i,j=0,tabla[256];
	color col;

	switch (modo)
		{
		case Out:
			for (i=0;i<64;i++,j=0,delay(5))
				do
					{
					col=LeeColor(j);
					if (col.r>0) col.r--;
					if (col.g>0) col.g--;
					if (col.b>0) col.b--;
					PonColor(j,col);
					}
				while (j++!=255);
			break;
		case In:
			do
				tabla[j]=0;
			while (j++!=255);
			for (i=0;i<64;i++,j=0,delay(5))
				do
					{
					if (tabla[j]==1) continue;
					col=LeeColor(j);
					if (col.r==paleta[j].r &&
						 col.g==paleta[j].g &&
						 col.b==paleta[j].b)
						{
						tabla[j]=1;
						continue;
						}
					if (col.r< paleta[j].r) col.r++;
					if (col.g< paleta[j].g) col.g++;
					if (col.b< paleta[j].b) col.b++;
					PonColor(j,col);
					}
            while (j++!=255);
         break;
      }
   }

// Rat¢n
void InicializaRaton(void)
	{
	asm mov ax,0;
	asm int 33h;
	if (_AX==0x0000) Error(NoRaton);
	}
void MuestraRaton(void)
	{
	asm mov ax,1;
	asm int 33h;
	}
void OcultaRaton(void)
	{
	asm mov ax,2;
	asm int 33h;
	}
char EstadoRaton(void)
	{
	union REGS reg;

	reg.x.ax=3;
	int86(0x33,&reg,&reg);
	if (bioskey(1)==-1) Error(NoBreak);
	if (bioskey(1)!=0)
		{
		getch();
		return 2;
		}
	if ((reg.x.bx & 3)!=0)
		{
		EsperaSoltar();
		return 1;
		}
	else
		return 0;
	}
char EsperaPulsar(void)
	{
	union REGS reg,regsa;

	reg.x.ax=3;
	bizq=bder=0;
	do
		{
		if (bioskey(1)==-1) Error(NoBreak);
		if (bioskey(1)!=0) return Mal;
		int86(0x33,&reg,&regsa);
		}
	while ((regsa.x.bx & 3)==0);
	bizq=regsa.x.bx & 1;
	bder=(regsa.x.bx >> 1) & 1;
	xrat=regsa.x.cx;
	yrat=regsa.x.dx;
	return Bien;
	}
void EsperaSoltar(void)
	{
	union REGS reg,regsa;

	reg.x.ax=3;
	do
		int86(0x33,&reg,&regsa);
	while ((regsa.x.bx & 3)!=0);
	bizq=regsa.x.bx & 1;
	bder=(regsa.x.bx >> 1) & 1;
	xrat=regsa.x.cx;
	yrat=regsa.x.dx;
	}
void MueveRaton(int x,int y)
	{
	asm mov ax,4;
	asm mov cx,x;
	asm mov dx,y;
	asm int 33h;
	}
void PantallaRaton(int xmin,int ymin,int xmax,int ymax)
	{
	asm mov ax,7;
	asm mov cx,xmin;
	asm mov dx,xmax;
	asm int 33h;
	asm mov ax,8;
	asm mov cx,ymin;
	asm mov dx,ymax;
	asm int 33h;
	}
char PerteneceRaton(int xmin,int ymin,int xmax,int ymax)
	{
	if (xrat>=xmin && xrat<=xmax && yrat>=ymin && yrat<=ymax)
		return Si;
	else
		return No;
	}

// Varios
void Pausa(char tiempo)
	{
	if (tiempo!=0)
		delay(tiempo*1000);
	else
		{
		EsperaPulsar();
		EsperaSoltar();
		}
	while (bioskey(1)!=0) bioskey(0);
	}

// Ventanas
void Ventana(int x1,int y1,int x2,int y2)
	{
	RectanguloRelleno(x1,y1,x2-1,y2-1,GrisOscuro,Gris);
	Linea(x1,y2,x2,y2,Negro);
	Linea(x2,y2,x2,y1,Negro);
	Linea(x1+1,y2-2,x1+1,y1+1,Blanco);
	Linea(x1+1,y1+1,x2-2,y1+1,Blanco);
	Linea(x1+4,y1+22,x1+4,y1+4,GrisOscuro);
	Linea(x1+4,y1+4,x2-5,y1+4,GrisOscuro);
	Linea(x1+4,y1+23,x2-4,y1+23,Blanco);
	Linea(x2-4,y1+23,x2-4,y1+4,Blanco);
	RectanguloRelleno(x1+5,y1+5,x2-5,y1+22,AzulOscuro,AzulOscuro);
	}
void Marco(int x1,int y1,int x2,int y2)
	{
	RectanguloRelleno(x1,y1,x2-1,y2-1,GrisOscuro,Blanco);
	Linea(x1+1,y2-2,x1+1,y1+1,Negro);
	Linea(x1+1,y1+1,x2-2,y1+1,Negro);
	Linea(x1,y2,x2,y2,Blanco);
	Linea(x2,y2,x2,y1,Blanco);
	Linea(x1+1,y2-1,x2-1,y2-1,Gris);
	Linea(x2-1,y2-1,x2-1,y1+1,Gris);
	}
void Cuadro(int x1,int y1,int x2,int y2,
				char colorf,char colort,char *texto)
	{
	int l;

	Rectangulo(x1,y1,x2-1,y2-1,GrisOscuro);
	Rectangulo(x1+1,y1+1,x2,y2,Blanco);
	l=Escribe(0,0,0,Small,texto);
	Linea(x1+4,y1,x1+6+l,y1,colorf);
	Linea(x1+4,y1+1,x1+6+l,y1+1,colorf);
	Escribe(-(x1+6),y1-4,colort,Small,texto);
	}
void Boton(int x1,int y1,int x2,int y2,char estado,
			  char colorf,char colort,char *texto)
	{
	unsigned size;

	switch (estado)
		{
      case Dibuja:   Linea(x1+1,y1,x2-1,y1,Negro);
                     Linea(x2,y1+1,x2,y2-1,Negro);
							Linea(x2-1,y2,x1+1,y2,Negro);
                     Linea(x1,y2-1,x1,y1+1,Negro);
                     Linea(x1+1,y2-2,x1+1,y1+1,Blanco);
                     Linea(x1+1,y1+1,x2-2,y1+1,Blanco);
                     Linea(x1+2,y2-3,x1+2,y1+2,Blanco);
                     Linea(x1+2,y1+2,x2-3,y1+2,Blanco);
                     Linea(x1+1,y2-1,x2-1,y2-1,GrisOscuro);
                     Linea(x2-1,y2-1,x2-1,y1+1,GrisOscuro);
                     Linea(x1+2,y2-2,x2-2,y2-2,GrisOscuro);
                     Linea(x2-2,y2-2,x2-2,y1+2,GrisOscuro);
                     RectanguloRelleno(x1+3,y1+3,x2-3,y2-3,colorf,colorf);
                     Escribe((x1+x2)/2,(y1+y2)/2-5,colort,Small,texto);
							break;
		case Pulsa:    size=imagesize(x1+3,y1+3,x2-3,y2-3);
			            if ((bufferboton=malloc(size))==NULL) Error(NoMem);
							getimage(x1+3,y1+3,x2-3,y2-3,bufferboton);
			            putimage(x1+4,y1+4,bufferboton,Opaco);
			            free(bufferboton);
                     Linea(x1+1,y2-1,x1+1,y1+1,GrisOscuro);
                     Linea(x1+1,y1+1,x2-1,y1+1,GrisOscuro);
                     Linea(x1+2,y2-1,x1+2,y1+2,colorf);
                     Linea(x1+2,y1+2,x2-1,y1+2,colorf);
                     Rectangulo(x1+3,y1+3,x2-1,y2-1,colorf);
                     break;
      case Suelta:   size=imagesize(x1+4,y1+4,x2-2,y2-2);
							if ((bufferboton=malloc(size))==NULL) Error(NoMem);
							getimage(x1+4,y1+4,x2-2,y2-2,bufferboton);
							putimage(x1+3,y1+3,bufferboton,Opaco);
			            free(bufferboton);
                     Linea(x1+1,y2-2,x1+1,y1+1,Blanco);
                     Linea(x1+1,y1+1,x2-2,y1+1,Blanco);
							Linea(x1+2,y2-3,x1+2,y1+2,Blanco);
                     Linea(x1+2,y1+2,x2-3,y1+2,Blanco);
                     Linea(x1+1,y2-1,x2-1,y2-1,GrisOscuro);
                     Linea(x2-1,y2-1,x2-1,y1+1,GrisOscuro);
							Linea(x1+2,y2-2,x2-2,y2-2,GrisOscuro);
                     Linea(x2-2,y2-2,x2-2,y1+2,GrisOscuro);
							break;
		}
	}
void Icono(int x,int y,char color,char tipo)
	{
	switch (tipo)
		{
		case Arriba:      Linea(x+ 5,y   ,x+ 5,y   ,Negro);
								Linea(x+ 4,y+ 1,x+ 6,y+ 1,Negro);
								Linea(x+ 3,y+ 2,x+ 7,y+ 2,Negro);
								Linea(x+ 2,y+ 3,x+ 8,y+ 3,Negro);
								Linea(x+ 1,y+ 4,x+ 9,y+ 4,Negro);
								Linea(x   ,y+ 5,x+10,y+ 5,Negro);
								break;
		case Abajo:       Linea(x+ 5,y+ 5,x+ 5,y+ 5,Negro);
								Linea(x+ 4,y+ 4,x+ 6,y+ 4,Negro);
								Linea(x+ 3,y+ 3,x+ 7,y+ 3,Negro);
								Linea(x+ 2,y+ 2,x+ 8,y+ 2,Negro);
								Linea(x+ 1,y+ 1,x+ 9,y+ 1,Negro);
								Linea(x   ,y   ,x+10,y   ,Negro);
								break;
		case Izquierda:
//								Linea(x   ,y+4 ,x+12,y   ,color);
//								Linea(x+12,y   ,x+12,y+8 ,color);
//								Linea(x+12,y+8 ,x   ,y+4 ,color);
								break;
		case Derecha:
//								Linea(x+12,y+4 ,x   ,y+8 ,color);
//								Linea(x   ,y+8 ,x   ,y   ,color);
//								Linea(x   ,y   ,x+12,y+4 ,color);
								break;
		case Bola:			PonPunto(x+ 4,y   ,GrisOscuro);
								PonPunto(x+ 5,y   ,GrisOscuro);
								PonPunto(x+ 6,y   ,GrisOscuro);
								PonPunto(x+ 7,y   ,GrisOscuro);
								PonPunto(x+ 8,y   ,GrisOscuro);
								PonPunto(x+ 2,y+ 1,GrisOscuro);
								PonPunto(x+ 3,y+ 1,GrisOscuro);
								PonPunto(x+ 9,y+ 1,GrisOscuro);
								PonPunto(x+10,y+ 1,GrisOscuro);
								PonPunto(x+ 1,y+ 2,GrisOscuro);
								PonPunto(x+11,y+ 2,GrisOscuro);
								PonPunto(x+ 1,y+ 3,GrisOscuro);
								PonPunto(x+11,y+ 3,GrisOscuro);
								PonPunto(x   ,y+ 4,GrisOscuro);
								PonPunto(x+12,y+ 4,GrisOscuro);
								PonPunto(x   ,y+ 5,GrisOscuro);
								PonPunto(x+12,y+ 5,GrisOscuro);
								PonPunto(x   ,y+ 6,GrisOscuro);
								PonPunto(x+12,y+ 6,GrisOscuro);
								PonPunto(x   ,y+ 7,GrisOscuro);
								PonPunto(x+12,y+ 7,GrisOscuro);
								PonPunto(x   ,y+ 8,GrisOscuro);
								PonPunto(x+12,y+ 8,GrisOscuro);
								PonPunto(x+ 1,y+ 9,GrisOscuro);
								PonPunto(x+11,y+ 9,GrisOscuro);
								PonPunto(x+ 1,y+10,GrisOscuro);
								PonPunto(x+11,y+10,GrisOscuro);
								PonPunto(x+ 2,y+11,GrisOscuro);
								PonPunto(x+ 3,y+11,GrisOscuro);
								PonPunto(x+ 9,y+11,GrisOscuro);
								PonPunto(x+10,y+11,GrisOscuro);
								PonPunto(x+ 4,y+12,GrisOscuro);
								PonPunto(x+ 5,y+12,GrisOscuro);
								PonPunto(x+ 6,y+12,GrisOscuro);
								PonPunto(x+ 7,y+12,GrisOscuro);
								PonPunto(x+ 8,y+12,GrisOscuro);
								PonPunto(x+ 4,y+ 3,Blanco);
								PonPunto(x+ 5,y+ 3,Blanco);
								PonPunto(x+ 6,y+ 3,Blanco);
								PonPunto(x+ 3,y+ 4,Blanco);
								PonPunto(x+ 4,y+ 4,Blanco);
								PonPunto(x+ 5,y+ 4,Blanco);
								PonPunto(x+ 3,y+ 5,Blanco);
								PonPunto(x+ 4,y+ 5,Blanco);
								PonPunto(x+ 3,y+ 6,Blanco);
								PonPunto(x+ 4,y+ 1,color-1);
								PonPunto(x+ 6,y+ 1,color-1);
								PonPunto(x+ 8,y+ 1,color-1);
								PonPunto(x+ 3,y+ 2,color-1);
								PonPunto(x+ 5,y+ 2,color-1);
								PonPunto(x+ 7,y+ 2,color-1);
								PonPunto(x+ 9,y+ 2,color-1);
								PonPunto(x+ 2,y+ 3,color-1);
								PonPunto(x+ 8,y+ 3,color-1);
								PonPunto(x+10,y+ 3,color-1);
								PonPunto(x+ 1,y+ 4,color-1);
								PonPunto(x+ 7,y+ 4,color-1);
								PonPunto(x+ 9,y+ 4,color-1);
								PonPunto(x+11,y+ 4,color-1);
								PonPunto(x+ 2,y+ 5,color-1);
								PonPunto(x+ 6,y+ 5,color-1);
								PonPunto(x+ 8,y+ 5,color-1);
								PonPunto(x+10,y+ 5,color-1);
								PonPunto(x+ 1,y+ 6,color-1);
								PonPunto(x+ 5,y+ 6,color-1);
								PonPunto(x+ 7,y+ 6,color-1);
								PonPunto(x+ 9,y+ 6,color-1);
								PonPunto(x+11,y+ 6,color-1);
								PonPunto(x+ 2,y+ 7,color-1);
								PonPunto(x+ 4,y+ 7,color-1);
								PonPunto(x+ 6,y+ 7,color-1);
								PonPunto(x+ 8,y+ 7,color-1);
								PonPunto(x+10,y+ 7,color-1);
								PonPunto(x+ 1,y+ 8,color-1);
								PonPunto(x+ 3,y+ 8,color-1);
								PonPunto(x+ 5,y+ 8,color-1);
								PonPunto(x+ 7,y+ 8,color-1);
								PonPunto(x+ 9,y+ 8,color-1);
								PonPunto(x+11,y+ 8,color-1);
								PonPunto(x+ 2,y+ 9,color-1);
								PonPunto(x+ 4,y+ 9,color-1);
								PonPunto(x+ 6,y+ 9,color-1);
								PonPunto(x+ 8,y+ 9,color-1);
								PonPunto(x+10,y+ 9,color-1);
								PonPunto(x+ 3,y+10,color-1);
								PonPunto(x+ 5,y+10,color-1);
								PonPunto(x+ 7,y+10,color-1);
								PonPunto(x+ 9,y+10,color-1);
								PonPunto(x+ 4,y+11,color-1);
								PonPunto(x+ 6,y+11,color-1);
								PonPunto(x+ 8,y+11,color-1);
								PonPunto(x+ 5,y+ 1,color);
								PonPunto(x+ 7,y+ 1,color);
								PonPunto(x+ 2,y+ 2,color);
								PonPunto(x+ 4,y+ 2,color);
								PonPunto(x+ 6,y+ 2,color);
								PonPunto(x+ 8,y+ 2,color);
								PonPunto(x+10,y+ 2,color);
								PonPunto(x+ 3,y+ 3,color);
								PonPunto(x+ 7,y+ 3,color);
								PonPunto(x+ 9,y+ 3,color);
								PonPunto(x+ 2,y+ 4,color);
								PonPunto(x+ 6,y+ 4,color);
								PonPunto(x+ 8,y+ 4,color);
								PonPunto(x+10,y+ 4,color);
								PonPunto(x+ 1,y+ 5,color);
								PonPunto(x+ 5,y+ 5,color);
								PonPunto(x+ 7,y+ 5,color);
								PonPunto(x+ 9,y+ 5,color);
								PonPunto(x+11,y+ 5,color);
								PonPunto(x+ 2,y+ 6,color);
								PonPunto(x+ 4,y+ 6,color);
								PonPunto(x+ 6,y+ 6,color);
								PonPunto(x+ 8,y+ 6,color);
								PonPunto(x+10,y+ 6,color);
								PonPunto(x+ 1,y+ 7,color);
								PonPunto(x+ 3,y+ 7,color);
								PonPunto(x+ 5,y+ 7,color);
								PonPunto(x+ 7,y+ 7,color);
								PonPunto(x+ 9,y+ 7,color);
								PonPunto(x+11,y+ 7,color);
								PonPunto(x+ 2,y+ 8,color);
								PonPunto(x+ 4,y+ 8,color);
								PonPunto(x+ 6,y+ 8,color);
								PonPunto(x+ 8,y+ 8,color);
								PonPunto(x+10,y+ 8,color);
								PonPunto(x+ 3,y+ 9,color);
								PonPunto(x+ 5,y+ 9,color);
								PonPunto(x+ 7,y+ 9,color);
								PonPunto(x+ 9,y+ 9,color);
								PonPunto(x+ 2,y+10,color);
								PonPunto(x+ 4,y+10,color);
								PonPunto(x+ 6,y+10,color);
								PonPunto(x+ 8,y+10,color);
								PonPunto(x+10,y+10,color);
								PonPunto(x+ 5,y+11,color);
								PonPunto(x+ 7,y+11,color);
								break;
		}
	setfillstyle(Continuo,color);
	floodfill(x+6,y+4,color);
	}
char Menu(opcion menu[],char numop)
	{
	char c,i,presop,selop,salir=No;

	MuestraRaton();
	do
		{
		do
			{
			if (EsperaPulsar()==Mal) break;
			OcultaRaton();
			presop=numop;
			if (bizq==Si)
				for (i=0;i<numop;i++)
					if (PerteneceRaton(menu[i].xmin,menu[i].ymin,menu[i].xmax,menu[i].ymax))
						{
						presop=i;
						if (menu[i].colorf!=menu[i].colort)
							Boton(menu[i].xmin,menu[i].ymin,menu[i].xmax,menu[i].ymax,Pulsa,menu[i].colorf,menu[i].colort,menu[i].texto);
						break;
						}
			if (bder==Si)
				{
				salir=Si;
				selop=numop;
				EsperaSoltar();
				break;
				}
			MuestraRaton();
			EsperaSoltar();
			OcultaRaton();
			if (presop!=numop)
				if (menu[i].colorf!=menu[i].colort)
					Boton(menu[i].xmin,menu[i].ymin,menu[i].xmax,menu[i].ymax,Suelta,menu[i].colorf,menu[i].colort,menu[i].texto);
			selop=numop;
			for (i=0;i<numop;i++)
				if (PerteneceRaton(menu[i].xmin,menu[i].ymin,menu[i].xmax,menu[i].ymax) && presop==i)
					{
					salir=Si;
					selop=i;
					break;
					}
			if (selop!=numop) break;
			MuestraRaton();
			}
		while (bioskey(1)==0);
		if (salir==No)
			{
			if (bioskey(1)==-1) Error(NoBreak);
			c=getch();
			if (c==27)
				{
				OcultaRaton();
				salir=Si;
				selop=numop;
				continue;
				}
			}
		}
	while (salir==No);
	return selop;
	}
void DibujaMenu(opcion menu[],char numop)
	{
	char i;

	for (i=0;i<numop;i++)
		Boton(menu[i].xmin,menu[i].ymin,menu[i].xmax,menu[i].ymax,Dibuja,menu[i].colorf,menu[i].colort,menu[i].texto);
	}
void VentanaError(char *texto1,char *texto2)
	{
	Memoriza(100,190,539,100,1);
	Ventana(100,190,539,289);
	RectanguloRelleno(105,195,534,212,RojoOscuro,RojoOscuro);
	Escribe(320,194,Blanco,Arial,"Error");
	Escribe(320,220,Negro,Arial,texto1);
	Escribe(320,240,Negro,Arial,texto2);
	DibujaMenu(menu_ventanaerror,1);
	Menu(menu_ventanaerror,1);
	Recupera(100,190,539,100,1);
	}
void VentanaMensaje(char *texto1,char *texto2)
	{
	Memoriza(100,190,539,100,1);
	Ventana(100,190,539,289);
	Escribe(320,194,Blanco,Arial,"Atenci¢n");
	Escribe(320,220,Negro,Arial,texto1);
	Escribe(320,240,Negro,Arial,texto2);
	DibujaMenu(menu_ventanaerror,1);
	Menu(menu_ventanaerror,1);
	Recupera(100,190,539,100,1);
	}
void CuadroTexto(char x1,char y1,char x2,char y2,
					  char colorf,char colort,char *texto)
	{
	char i,j;

	textbackground(colorf);
	textcolor(colort);
	for (i=x1+1;i<x2;i++)
		{
		gotoxy(i,y1);
		putch(205);
		gotoxy(i,y2);
		putch(205);
		}
	for (i=y1+1;i<y2;i++)
		{
		gotoxy(x1,i);
		putch(186);
		gotoxy(x2,i);
		putch(186);
		}
	gotoxy(x1,y1);
	putch(201);
	gotoxy(x2,y1);
	putch(187);
	gotoxy(x1,y2);
	putch(200);
	gotoxy(x2,y2);
	putch(188);
	for (i=x1+1;i<x2;i++)
		for (j=y1+1;j<y2;j++)
			{
			gotoxy(i,j);
			putch(' ');
			}
   gotoxy(41-strlen(texto)/2,1);
	printf("%s",texto);
	}