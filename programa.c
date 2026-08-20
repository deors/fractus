/*******************************
 *                             *
 * MHIDS Software - PROGRAMA.C *
 *                             *
 *******************************/

#include <incluye.c>
#include <fractal.c>

// Men£s
opcion menu_principal[30]={
	{ 10, 70,312, 90,Celeste,Negro,"Conjunto de Benoit B. Mandelbrot"},
	{ 10, 90,312,110,Celeste,Negro,"Conjuntos de Gaston Julia"},
	{ 10,110,312,130,Celeste,Negro,"Conjuntos biomorfos de Clifford Pickover"},
	{ 10,130,312,150,Celeste,Negro,"Atractores din micos"},
	{ 10,150,312,170,Celeste,Negro,"Curvas fractales sencillas"},
	{ 10,170,312,190,Celeste,Negro,"Fractales por el m‚todo de plasma"},
	{ 10,190,312,210,Celeste,Negro,"Otros conjuntos fractales"},
	{ 10,210,312,230,Celeste,Negro,"Modelos fractales naturales"},
	{ 10,230,312,250,Celeste,Negro,"Lenguajes 0-L"},
	{ 10,250,312,270,Celeste,Negro,"Sistemas de funci¢n iterada (IFS)"},
	{327, 70,629, 90,VerdeOscuro,Blanco,"Cargar un dibujo"},
	{327, 90,629,110,VerdeOscuro,Blanco,"Grabar el dibujo siguiente"},
	{327,130,629,150,VerdeOscuro,Blanco,"Cargar una paleta"},
	{327,150,629,170,VerdeOscuro,Blanco,"Grabar la paleta actual"},
	{327,170,629,190,VerdeOscuro,Blanco,"Cargar la paleta de un dibujo"},
	{327,190,629,210,VerdeOscuro,Blanco,"Cambiar la paleta de un dibujo"},
	{327,210,629,230,VerdeOscuro,Blanco,"Mostrar la paleta actual"},
	{327,230,629,250,VerdeOscuro,Blanco,"Modificar un color de la paleta"},
	{327,250,629,270,VerdeOscuro,Blanco,"Copiar un color de la paleta"},
	{327,270,629,290,VerdeOscuro,Blanco,"Crear un gradiente"},
	{327,290,629,310,VerdeOscuro,Blanco,"Restaurar la paleta por defecto"},
	{327,330,629,350,VerdeOscuro,Blanco,"Borrar un fichero del disco"},
	{327,350,629,370,VerdeOscuro,Blanco,"Renombrar un fichero del disco"},
	{ 10,290,312,310,AzulOscuro,Blanco,"Modos de v¡deo"},
	{ 10,310,312,330,AzulOscuro,Blanco,"N£mero m ximo de iteraciones"},
	{ 10,330,312,350,AzulOscuro,Blanco,"Radio de la bola de escape"},
	{ 10,350,312,370,AzulOscuro,Blanco,"Radio de la bola de escape para los biomorfos"},
	{170,390,320,410,Gris,Negro,"Ayuda"},
	{320,390,470,410,Gris,Negro,"Acerca de..."},
	{170,430,470,470,Gris,0,""}};

opcion menu_coord[5]={
	{385,152,465,172,Gris,Negro,"Cambiar"},
	{385,182,465,203,Gris,Negro,"Cambiar"},
	{385,212,465,232,Gris,Negro,"Cambiar"},
	{385,242,465,262,Gris,Negro,"Cambiar"},
	{270,272,370,292,Negro,Blanco,"Aceptar"}};
opcion menu_selvideo[7]={
	{220,200,420,220,Gris,Negro,"320x200"},
	{320,220,420,240,Gris,Negro,"640x400"},
	{220,240,320,260,Gris,Negro,"640x480"},
	{320,240,420,260,Gris,Negro,"800x600"},
	{220,260,320,280,Gris,Negro,"1024x768"},
	{220,220,320,240,Gris,Negro,"640x350"},
	{320,260,420,280,Gris,Negro,"1280x1024"}};
opcion menu_sino[2]={
	{210,240,315,260,VerdeOscuro,Blanco,"Si"},
	{325,240,430,260,RojoOscuro,Blanco,"No"}};

opcion menu_mandel1[3]={
	{220,212,420,232,Gris,Negro,"M‚todo de iteraci¢n inversa"},
	{220,242,420,262,Gris,Negro,"M‚todo de tiempo de escape"},
	{220,272,420,292,Gris,Negro,"M‚todo de estimaci¢n de distancias"}};
opcion menu_plasma1[2]={
	{210,160,310,180,Gris,Negro,"Rect ngulos"},
	{320,160,420,180,Gris,Negro,"C¡rculos"}};
opcion menu_plasma2[2]={
	{385,220,465,240,Gris,Negro,"Cambiar"},
	{270,265,370,285,Negro,Blanco,"Dibujar"}};
opcion menu_plasma3[3]={
	{385,205,465,225,Gris,Negro,"Cambiar"},
	{385,235,465,255,Gris,Negro,"Cambiar"},
	{270,265,370,285,Negro,Blanco,"Dibujar"}};

opcion menu_selcolor[1]={
	{ 80, 50,560,170,0,0,""}};
opcion menu_camcolor[8]={
	{180,175,200,195,Gris,0,""},
	{210,175,230,195,Gris,0,""},
	{240,175,260,195,Gris,0,""},
	{180,275,200,295,Gris,0,""},
	{210,275,230,295,Gris,0,""},
	{240,275,260,295,Gris,0,""},
	{280,300,370,320,Gris,Negro,"Aceptar"},
	{370,300,460,320,Gris,Negro,"Cancelar"}};

opcion menu_video[7]={
	{340,180,460,200,Gris,Negro,"320x200 256 colores"},
	{340,220,460,240,Gris,Negro,"640x400 256 colores"},
	{340,240,460,260,Gris,Negro,"640x480 256 colores"},
	{340,260,460,280,Gris,Negro,"800x600 256 colores"},
	{340,280,460,300,Gris,Negro,"1024x768 256 colores"},
	{340,200,460,220,Gris,Negro,"640x350 256 colores"},
	{340,300,460,320,Gris,Negro,"1280x1024 256 colores"}};
opcion menu_detvideo[4]={
	{170,225,270,245,RojoOscuro,Blanco,"No disponible"},
	{270,225,370,245,AmarilloOscuro,Blanco,"Autodetecci¢n"},
	{370,225,470,245,VerdeOscuro,Blanco,"Disponible"},
	{240,255,400,275,Gris,Negro,"Prueba del modo"}};
opcion menu_cambia[1]={
	{270,300,370,320,Gris,Negro,"Cambiar"}};

opcion menu_acerca[1]={
	{270,350,370,370,Gris,Negro,"Aceptar"}};

// Variables
		 char					grabamos=No,op;
		 char					detvideo[7]={1,1,1,1,1,1,1};
		 int					it=240,radio=4,radiobio=1000;

// Procedimientos
		 void					XDesempaquetaFuentes	(void);

		 void					XDibujaMenuPrincipal	(void);

		 char					XCoordenadas			(char*,float*,float*,float*,float*,char*);
		 void					XDibujaPaleta			(void);
		 void					XGrabaFrac				(void);
		 char					XSelecModoVideo		(void);

		 void					XMandel					(void);
		 void					XPlasma					(void);

		 void					XCargaDibujo			(void);
		 void					XGrabaDibujo			(void);
		 void					XCargaPaleta			(void);
		 void					XGrabaPaleta			(void);
		 void					XCargaPalDib			(void);
		 void					XVerPaleta				(void);
		 void					XCambiaColor			(void);
		 void					XCopiaColor				(void);
		 void					XCreaGradiente			(void);
		 void					XRestauraPaleta		(void);

		 void					XLeeConfig				(void);
		 void					XHazConfig				(void);
		 void					XVideo					(void);
		 void					XItera					(void);
		 void					XRadio					(void);
		 void					XRadioBio				(void);

		 void					XAcerca					(void);

		 void					XSalir					(void);

// C¢digo
// Desempaqueta fuentes
void XDesempaquetaFuentes(void)
	{
	file *f,*g;
	void *buffer;

	if ((f=fopen("fractus.fon","rb"))==NULL) Error(NoElem);
	if ((g=fopen("arial.mhf","wb"))==NULL) Error(NoETem);
	if ((buffer=malloc(13685))==NULL) Error(NoMem);
	if (fread(buffer,13685,1,f)!=1) Error(NoElem);
	if (fwrite(buffer,13685,1,g)!=1) Error(NoETem);
	free(buffer);
	fclose(g);
	if ((g=fopen("france.mhf","wb"))==NULL) Error(NoETem);
	if ((buffer=malloc(33891))==NULL) Error(NoMem);
	if (fread(buffer,33891,1,f)!=1) Error(NoElem);
	if (fwrite(buffer,33891,1,g)!=1) Error(NoETem);
	free(buffer);
	fclose(g);
	if ((g=fopen("small.mhf","wb"))==NULL) Error(NoETem);
	if ((buffer=malloc(4746))==NULL) Error(NoMem);
	if (fread(buffer,4746,1,f)!=1) Error(NoElem);
	if (fwrite(buffer,4746,1,g)!=1) Error(NoETem);
	free(buffer);
	fclose(g);
	if ((g=fopen("courier.mhf","wb"))==NULL) Error(NoETem);
	if ((buffer=malloc(11948))==NULL) Error(NoMem);
	if (fread(buffer,11948,1,f)!=1) Error(NoElem);
	if (fwrite(buffer,11948,1,g)!=1) Error(NoETem);
	free(buffer);
	fclose(g);
	fclose(f);
	}

// Dibujo de los men£s
void XDibujaMenuPrincipal(void)
	{
	FundidoPaleta(Out);
	Ventana(0,0,640,480);
	Marco(4,4,635,52);
	Escribe(320,5,Negro,France,"Fractus I");
	Escribe(320,30,Negro,Arial,"Dibujo de conjuntos fractales");
	Cuadro(  5, 60,318,275,Gris,Negro,"Tipos de conjuntos");
	Cuadro(322, 60,635,375,Gris,Negro,"Gr ficos y colores");
	Cuadro(  5,280,318,375,Gris,Negro,"Configuraci¢n");
	DibujaMenu(menu_principal,30);
	Escribe(320,441,Negro,Arial,"Salir del programa");
	FundidoPaleta(In);
	}

// Rutinas
char XCoordenadas(char *texto,float *xmin,float *xmax,float *ymin,float *ymax,char *modo)
	{
	char cadena[12],ctrl=No;
	float x;

	*xmin=-2.4;
	*xmax=1.2;
	*ymin=-1.2;
	*ymax=1.2;

	Memoriza(160,112,479,64,4);
	Ventana(160,112,479,366);
	Escribe(320,116,Blanco,Arial,"Coordenadas del dibujo");
	Cuadro(165,142,474,302,Gris,Negro,texto);
	Cuadro(165,307,474,361,Gris,Negro,"Ayuda");
	Escribe(-175,157,Negro,Small,"M¡nimo valor real (-5 a 5)");
	Escribe(-175,187,Negro,Small,"M ximo valor real (-5 a 5)");
	Escribe(-175,217,Negro,Small,"M¡nimo valor imaginario (-5 a 5)");
	Escribe(-175,247,Negro,Small,"M ximo valor imaginario (-5 a 5)");
	Escribe(-173,315,Negro,Small,"   Las  coordenadas del dibujo  limitan el  rea del plano  complejo que");
	Escribe(-173,325,Negro,Small,"ser  visualizado.  Recintos m s  peque¤os implican  mayores detalles");
	Escribe(-173,335,Negro,Small,"pero mayores  tiempos de  c lculo.  Recintos m s grandes  muestran");
	Escribe(-173,345,Negro,Small,"una visi¢n general del conjunto y se generan m s r pidamente.");
	DibujaMenu(menu_coord,5);
	do
		{
		Marco(315,152,377,173);	gcvt(*xmin,7,cadena);	Escribe((*xmin<0)?-321:-324,157,Negro,Small,cadena);
		Marco(315,182,377,203);	gcvt(*xmax,7,cadena);	Escribe((*xmax<0)?-321:-324,187,Negro,Small,cadena);
		Marco(315,212,377,233);	gcvt(*ymin,7,cadena);	Escribe((*ymin<0)?-321:-324,217,Negro,Small,cadena);
		Marco(315,242,377,263);	gcvt(*ymax,7,cadena);	Escribe((*ymax<0)?-321:-324,247,Negro,Small,cadena);
		op=Menu(menu_coord,5);
		switch (op)
			{
			case 0:	do
							x=CapturaReal(11,315,152,-5,5);
						while (x==-6);
						if (x!=-7) *xmin=x;
						break;
			case 1:	do
							x=CapturaReal(11,315,182,-5,5);
						while (x==-6);
						if (x!=-7) *xmax=x;
						break;
			case 2:	do
							x=CapturaReal(11,315,212,-5,5);
						while (x==-6);
						if (x!=-7) *ymin=x;
						break;
			case 3:	do
							x=CapturaReal(11,315,242,-5,5);
						while (x==-6);
						if (x!=-7) *ymax=x;
						break;
			case 4:  *modo=XSelecModoVideo();
						if (*modo==7) break;
						ctrl=Si;
						break;
			case 5:  ctrl=Si;
						break;
			}
		}
	while (ctrl==No);
	Recupera(160,112,479,64,4);
	if (op==5) return Mal;
	return Bien;
	}
void XDibujaPaleta(void)
	{
	char i,j,k=16;

	Ventana(0,0,319,199);
	for (i=0;i<16;i++)
		RectanguloRelleno(i*15+40,35,i*15+55,43,Negro,i);
	for (j=0;j<15;j++)
		for (i=0;i<16;i++,k++)
			RectanguloRelleno(i*15+40,j*8+50,i*15+55,j*8+58,Blanco,k);
	}
void XGrabaFrac(void)
	{
	if (grabamos==Si) op=HazGrafico(fichero);
	if (op==Bien || grabamos==No) Pausa(0);
	PonVideoVGA();
	XDibujaMenuPrincipal();
	if (op==Mal && grabamos==Si) VentanaError("Hubo un error durante la grabaci¢n del dibujo","Puede que el disco seleccionado est‚ lleno");
	grabamos=No;
	}
char XSelecModoVideo(void)
	{
	Memoriza(210,170,430,120,1);
	Ventana(210,170,430,289);
	Escribe(320,174,Blanco,Arial,"Seleccione un modo de v¡deo");
	DibujaMenu(menu_selvideo,7);
	do
		{
		op=Menu(menu_selvideo,7);
		if (op<7 && detvideo[op]==0)
			{
			VentanaError("El modo de v¡deo seleccionado no est  disponible","Revise la configuraci¢n de los modos de v¡deo");
			op=8;
			}
		}
	while (op==8);
	Recupera(210,170,430,120,1);
	return op;
	}

// Conjuntos
void XMandel(void)
	{
	char conjunto,modo;
	float xmax,xmin,ymax,ymin;

	Memoriza(160,172,479,68,2);
	Ventana(160,172,479,307);
	Escribe(320,177,Blanco,Arial,"Conjunto de Benoit B. Mandelbrot");
	Cuadro(165,202,474,302,Gris,Negro,"M‚todo de dibujo");
	DibujaMenu(menu_mandel1,3);
	op=Menu(menu_mandel1,3);
	if (op==3)
		{
		Recupera(160,172,479,68,2);
		return;
		}
	if (op==2)
		{


		}
	conjunto=op;
	Recupera(160,172,479,68,2);
	if (XCoordenadas(menu_mandel1[op].texto,&xmin,&xmax,&ymin,&ymax,&modo)==Mal) return;
	PonVideoSVGA(modo);
	FundidoPaleta(In);
	switch (conjunto)
		{
//		case 0:	MandelInv(xmin,xmax,ymin,ymax);			break;
		case 1:	MandelEsc(xmin,xmax,ymin,ymax);			break;
//		case 2:	MandelDis(xmin,xmax,ymin,ymax,dist);	break;
		}
	XGrabaFrac();
	}

void XPlasma(void)
	{
	char cadena[4],ctrl=No,modo;
	int i,disp=10,ncir=500,radmax=30;

	Memoriza(160,120,479,60,4);
	Ventana(160,120,479,359);
	Escribe(320,124,Blanco,Arial,"Fractales por el m‚todo de plasma");
	Cuadro(165,150,474,190,Gris,Negro,"M‚todo de dibujo");
	DibujaMenu(menu_plasma1,2);
	op=Menu(menu_plasma1,2);
	switch (op)
		{
		case 0:  Cuadro(165,195,474,295,Gris,Negro,"Rect ngulos");
					Cuadro(165,300,474,354,Gris,Negro,"Ayuda");
					DibujaMenu(menu_plasma2,2);
					Escribe(-175,225,Negro,Small,"Indice de dispersi¢n (1 a 500)");
					Escribe(-173,308,Negro,Small,"   Este algoritmo divide la pantalla en cuatro partes iguales y cada par-");
					Escribe(-173,318,Negro,Small,"te es  continuamente subdividida.  A cada v‚rtice se le asigna un color");
					Escribe(-173,328,Negro,Small,"aleatorio y el punto central un punto relacionado con los cuatro que lo");
					Escribe(-173,338,Negro,Small,"rodean. Indices bajos implican gradientes de color bajos y viceversa.");
					do
						{
						Marco(345,220,377,241);	gcvt(disp,4,cadena);	Escribe(-354,225,Negro,Small,cadena);
						op=Menu(menu_plasma2,2);
						switch (op)
							{
							case 0:	do
											i=CapturaEntero(5,345,220,1,500);
										while (i==0);
										if (i!=-1) disp=i;
										break;
							case 1:	modo=XSelecModoVideo();
										if (modo==7) break;
										Recupera(160,120,479,60,4);
										PonVideoSVGA(modo);
										FundidoPaleta(In);
										PlasmaR(disp);
										XGrabaFrac();
										ctrl=Si;
										break;
							case 2:  Recupera(160,120,479,60,4);
										ctrl=Si;
										break;
							}
						}
					while (ctrl==No);
					break;
		case 1:	Cuadro(165,195,474,295,Gris,Negro,"C¡rculos");
					Cuadro(165,300,474,354,Gris,Negro,"Ayuda");
					DibujaMenu(menu_plasma3,3);
					Escribe(-175,210,Negro,Small,"N£mero de c¡rculos (10 a 5000)");
					Escribe(-175,240,Negro,Small,"Radio m ximo de cada uno (1 a 100)");
					Escribe(-173,308,Negro,Small,"   Este algoritmo colorea cada punto  bas ndose en el valor medio de");
					Escribe(-173,318,Negro,Small,"los colores de todos los c¡rculos a los que dicho punto pertenece.  Si");
					Escribe(-173,328,Negro,Small,"ambos par metros son bajos se obtienen colores bajos en la paleta y");
					Escribe(-173,338,Negro,Small,"si son altos, colores altos. Valores medios implican colores medios.");
					do
						{
						Marco(345,205,377,226);	gcvt(ncir,4,cadena);		Escribe(-354,210,Negro,Small,cadena);
						Marco(345,235,377,256);	gcvt(radmax,4,cadena);	Escribe(-354,240,Negro,Small,cadena);
						op=Menu(menu_plasma3,3);
						switch (op)
							{
							case 0:	do
											i=CapturaEntero(5,345,205,10,5000);
										while (i==9);
										if (i!=8) ncir=i;
										break;
							case 1:  do
											i=CapturaEntero(5,345,235,1,100);
										while (i==0);
										if (i!=-1) radmax=i;
										break;
							case 2:	modo=XSelecModoVideo();
										if (modo==7) break;
										Recupera(160,120,479,60,4);
										PonVideoSVGA(modo);
										FundidoPaleta(In);
										PlasmaC(ncir,radmax);
										XGrabaFrac();
										ctrl=Si;
										break;
							case 3:  Recupera(160,120,479,60,4);
										ctrl=Si;
										break;
							}
						}
					while (ctrl==No);
					break;
		case 2:	Recupera(160,120,479,60,4);
					break;
		}
	}

// Ficheros y colores
void XCargaDibujo(void)
	{
	if (Directorio(Lee,"*.*")==Mal) return;
	op=LeeGrafico(fichero);
	if (op==Bien) Pausa(0);
	if (op!=Mal)
		{
		PonVideoVGA();
		XDibujaMenuPrincipal();
		}
	if (op!=Bien) VentanaError("El fichero seleccionado no es de tipo MHG","o hubo un error durante su lectura");
	}
void XGrabaDibujo(void)
	{
	if (Directorio(Graba,"*.*")==Mal) return;
	grabamos=Si;
	}
void XCargaPaleta(void)
	{
	if (Directorio(Lee,"*.*")==Mal) return;
	if (LeePaleta(fichero)==Mal) VentanaError("El fichero seleccionado no es del tipo MHP","o hubo un error durante su lectura");
	}
void XGrabaPaleta(void)
	{
	if (Directorio(Graba,"*.*")==Mal) return;
	if (HazPaleta(fichero)==Mal) VentanaError("Hubo un error durante la grabaci¢n de la paleta","Puede que el disco seleccionado est‚ lleno");
	}
void XCargaPalDib(void)
	{
	char cadena[14],err=No,l;
	file *f;
	int cabecera[121];
	unsigned size;

	if (Directorio(Lee,"*.*")==Mal) return;
	if ((f=fopen(fichero,"rb"))==NULL) err=Si;
	fread(&cadena,sizeof(cadena),1,f);
	fread(&cabecera,sizeof(cabecera),1,f);
	cadena[14]='\0';
	if (strcmp(cadena,cabMHG)!=0) err=Si;
	if (cabecera[0]!=1) err=Si;
	l=0;
	do
		if (fread(&paleta[l],3,1,f)!=1) { err=Si; break; }
	while (l++!=255);
	if (err==Si)
		{
		VentanaError("El fichero seleccionado no es del tipo MHG","o hubo un error durante su lectura");
		XLeeConfig();
		}
	else
		PonPaleta(Si);
	}
void XVerPaleta(void)
	{
	Memoriza(0,0,639,96,5);
	PonVideoSVGA(_320x200);
	XDibujaPaleta();
	Escribe(160,4,Blanco,Arial,"Paleta de colores");
	Escribe(160,180,Negro,Small,"Pulse una tecla o un bot¢n del rat¢n para continuar");
	FundidoPaleta(In);
	Pausa(0);
	PonVideoVGA();
	Recupera(0,0,639,96,5);
	FundidoPaleta(In);
	}
void XCambiaColor(void)
	{
	char i,j,k=No,cadena[3];
	color viejo,nuevo;

	Memoriza(0,0,639,96,5);
	PonVideoSVGA(_320x200);
	XDibujaPaleta();
	Escribe(160,4,Blanco,Arial,"Modificar un color de la paleta");
	Escribe(160,180,Negro,Small,"Seleccione un color con el rat¢n");
	FundidoPaleta(In);
	PantallaRaton(80,50,560,170);
	do
		{
		i=Menu(menu_selcolor,1);
		j=LeePunto(xrat/2,yrat);
		if ((i==0 && j!=15) || i==1) k=Si;
		}
	while (k==No);
	PonVideoVGA();
	Recupera(0,0,639,96,5);
	FundidoPaleta(In);
	if (i==1) return; else i=4;
	viejo=LeeColor(Naranja);
	nuevo=LeeColor(j);
	Memoriza(160,145,479,190,1);
	Ventana(160,145,479,334);
	Escribe(320,149,Blanco,Arial,"Modificar un color de la paleta");
	DibujaMenu(menu_camcolor,8);
	Icono(185,182,Negro,Arriba);
	Icono(215,182,Negro,Arriba);
	Icono(245,182,Negro,Arriba);
	Icono(185,282,Negro,Abajo);
	Icono(215,282,Negro,Abajo);
	Icono(245,282,Negro,Abajo);
	Escribe(190,299,Negro,Small,"rojo");
	Escribe(220,299,Negro,Small,"verde");
	Escribe(250,299,Negro,Small,"azul");
	PonColor(Naranja,nuevo);
	RectanguloRelleno(280,175,460,295,Negro,Naranja);
	do
		{
		if (i!=0)
			{
			if (i==1 || i==4)
				{
				RectanguloRelleno(180,195,200,275,Negro,GrisOscuro);
				Boton(180,255-nuevo.r,200,275-nuevo.r,Dibuja,Gris,0,"");
				RectanguloRelleno(180,309,200,319,Gris,Gris);
				gcvt(nuevo.r,2,cadena);
				Escribe(190,309,Negro,Small,cadena);
				}
			if (i==2 || i==4)
				{
				RectanguloRelleno(210,195,230,275,Negro,GrisOscuro);
				Boton(210,255-nuevo.g,230,275-nuevo.g,Dibuja,Gris,0,"");
				RectanguloRelleno(210,309,230,319,Gris,Gris);
				gcvt(nuevo.g,2,cadena);
				Escribe(220,309,Negro,Small,cadena);
				}
			if (i==3 || i==4)
				{
				RectanguloRelleno(240,195,260,275,Negro,GrisOscuro);
				Boton(240,255-nuevo.b,260,275-nuevo.b,Dibuja,Gris,0,"");
				RectanguloRelleno(240,309,260,319,Gris,Gris);
				gcvt(nuevo.b,2,cadena);
				Escribe(250,309,Negro,Small,cadena);
				}
			PonColor(Naranja,nuevo);
			i=0;
			}
		op=Menu(menu_camcolor,8);
		switch (op)
			{
			case 0:	if (nuevo.r<60)
							{
							nuevo.r++;
							i=1;
							}
						break;
			case 1:  if (nuevo.g<60)
							{
							nuevo.g++;
							i=2;
							}
						break;
			case 2:  if (nuevo.b<60)
							{
							nuevo.b++;
							i=3;
							}
						break;
			case 3:  if (nuevo.r>0)
							{
							nuevo.r--;
							i=1;
							}
						break;
			case 4:	if (nuevo.g>0)
							{
							nuevo.g--;
							i=2;
							}
						break;
			case 5:  if (nuevo.b>0)
							{
							nuevo.b--;
							i=3;
							}
						break;
			case 6:  paleta[j]=nuevo;
						PonColor(j,nuevo);
						break;
			}
		}
	while (op<6);
	Recupera(160,145,479,190,1);
	PonColor(Naranja,viejo);
	}
void XCopiaColor(void)
	{
	color col;
	int i,j,k=No;

	Memoriza(0,0,639,96,5);
	PonVideoSVGA(_320x200);
	XDibujaPaleta();
	Escribe(160,4,Blanco,Arial,"Copiar un color de la paleta");
	Escribe(160,180,Negro,Small,"Seleccione el color origen con el rat¢n");
	FundidoPaleta(In);
	PantallaRaton(80,50,560,170);
	do
		{
		i=Menu(menu_selcolor,1);
		j=LeePunto(xrat/2,yrat);
		if ((i==0 && j!=15) || i==1) k=Si;
		}
	while (k==No);
	if (i==1)
		{
		PonVideoVGA();
		Recupera(0,0,639,96,5);
		FundidoPaleta(In);
		return;
		}
	col=LeeColor(j);
	RectanguloRelleno(79,180,241,190,Gris,Gris);
	Escribe(160,175,Negro,Small,"Seleccione los colores destino con el bot¢n izquierdo");
	Escribe(160,185,Negro,Small,"Pulse el bot¢n derecho para terminar");
	do
		{
		i=Menu(menu_selcolor,1);
		j=LeePunto(xrat/2,yrat);
		if (i==0 && j!=15)
			{
			paleta[j]=col;
			PonColor(j,col);
			}
		}
	while (i==0);
	PonVideoVGA();
	Recupera(0,0,639,96,5);
	FundidoPaleta(In);
	return;
	}
void XCreaGradiente(void)
	{
	color col1,col2;
	int c1,c2,dr,dg,db,i,j,k=No;

	Memoriza(0,0,639,96,5);
	PonVideoSVGA(_320x200);
	XDibujaPaleta();
	Escribe(160,4,Blanco,Arial,"Crear un gradiente de color");
	Escribe(160,180,Negro,Small,"Seleccione dos posiciones con el rat¢n");
	FundidoPaleta(In);
	PantallaRaton(80,50,560,170);
	do
		{
		i=Menu(menu_selcolor,1);
		j=LeePunto(xrat/2,yrat);
		if ((i==0 && j!=15) || i==1) k=Si;
		}
	while (k==No);
	if (i==1)
		{
		PonVideoVGA();
		Recupera(0,0,639,96,5);
		FundidoPaleta(In);
		return;
		}
	col1=LeeColor(c1=j);
	k=No;
	do
		{
		i=Menu(menu_selcolor,1);
		j=LeePunto(xrat/2,yrat);
		if ((i==0 && j!=15) || i==1) k=Si;
		}
	while (k==No);
	if (i==1)
		{
		PonVideoVGA();
		Recupera(0,0,639,96,5);
		FundidoPaleta(In);
		return;
		}
	col2=LeeColor(c2=j);
	if (c1==c2) return;
	dr=col2.r-col1.r;
	dg=col2.g-col1.g;
	db=col2.b-col1.b;
	k=0;
	i=minimo(c1,c2);
	do
		{
		paleta[i].r=col1.r+(dr*k/vabs(c1-c2));
		paleta[i].g=col1.g+(dg*k/vabs(c1-c2));
		paleta[i].b=col1.b+(db*k/vabs(c1-c2));
		k++;
		}
	while (i++!=maximo(c1,c2));
	PonPaleta(Si);
	RectanguloRelleno(77,180,243,190,Gris,Gris);
	Escribe(160,180,Negro,Small,"Pulse una tecla o un bot¢n del rat¢n para continuar");
	Pausa(0);
	PonVideoVGA();
	Recupera(0,0,639,96,5);
	FundidoPaleta(In);
	}
void XRestauraPaleta(void)
	{
	XLeeConfig();
	VentanaMensaje("Paleta por defecto restaurada","");
	}

// Configuraci¢n
void XLeeConfig(void)
	{
	char i;
	color pal[240];
	file *f;

	if ((f=fopen("fractus.cfg","rb"))==NULL) Error(NoCFG);
	if (fread(&detvideo,sizeof(detvideo),1,f)!=1) Error(NoCFG);
	if (fread(&it,sizeof(it),1,f)!=1) Error(NoCFG);
	if (fread(&radio,sizeof(radio),1,f)!=1) Error(NoCFG);
	if (fread(&radiobio,sizeof(radiobio),1,f)!=1) Error(NoCFG);
	if (fread(&pal,sizeof(pal),1,f)!=1) Error(NoCFG);
	for (i=0;i<240;i++) paleta[i+16]=pal[i];
	fclose(f);
	}
void XHazConfig(void)
	{
	char i;
	color pal[240];
	file *f;

	for (i=0;i<240;i++) pal[i]=paleta[i+16];
	if ((f=fopen("fractus.cfg","wb"))==NULL) Error(NoCFG);
	if (fwrite(&detvideo,sizeof(detvideo),1,f)!=1) Error(NoCFG);
	if (fwrite(&it,sizeof(it),1,f)!=1) Error(NoCFG);
	if (fwrite(&radio,sizeof(radio),1,f)!=1) Error(NoCFG);
	if (fwrite(&radiobio,sizeof(radiobio),1,f)!=1) Error(NoCFG);
	if (fwrite(&pal,sizeof(pal),1,f)!=1) Error(NoCFG);
	fclose(f);
	}
void XVideo(void)
	{
	char i,modo;

	Memoriza(150,150,489,180,1);
	Ventana(150,150,489,329);
	Escribe(320,154,Blanco,Arial,"Modos de v¡deo");
	Escribe(-160,180,Negro,Small,"   La detecci¢n de modos de v¡deo pue-");
	Escribe(-160,190,Negro,Small,"de no  funcionar en algunos modelos de");
	Escribe(-160,200,Negro,Small,"tarjeta, monitor o driver de VESA, apare-");
	Escribe(-160,210,Negro,Small,"ciendo como disponibles modos que no");
	Escribe(-160,220,Negro,Small,"lo est n.  Como el monitor puede resul-");
	Escribe(-160,230,Negro,Small,"tar  da¤ado del uso de estos modos,  si");
	Escribe(-160,240,Negro,Small,"ha tenido  problemas con  alguno de los");
	Escribe(-160,250,Negro,Small,"modos de v¡deo,  pulse sobre ‚l y selec-");
	Escribe(-160,260,Negro,Small,"cione la  opci¢n  \"No disponible\". Si por");
	Escribe(-160,270,Negro,Small,"el  contrario no  aparecen modos que s¡");
	Escribe(-160,280,Negro,Small,"lo est n, seleccione  \"Disponible\".  Para");
	Escribe(-160,290,Negro,Small,"volver a la opci¢n por defecto, seleccio-");
	Escribe(-160,300,Negro,Small,"ne la opci¢n \"Autodetecci¢n\".");
	DibujaMenu(menu_video,7);
	do
		{
		for (i=0;i<7;i++)
			Icono(466,(i>0 && i<5)?i*20+203:i==5?203:i*20+183,detvideo[i]==0?Rojo:detvideo[i]==1?Amarillo:Verde,Bola);
		if ((modo=Menu(menu_video,7))==7) continue;
		Memoriza(160,195,479,90,1);
		Ventana(160,195,479,284);
		Escribe(320,199,Blanco,Arial,"Detecci¢n de modos de v¡deo");
		DibujaMenu(menu_detvideo,4);
		op=Menu(menu_detvideo,4);
		if (op<3)
			detvideo[modo]=op;
		else if (op==3)
			{
			Memoriza(0,0,639,96,5);
			if (PonVideoSVGA(modo)==Mal)
				{
				Recupera(0,0,639,96,5);
				FundidoPaleta(In);
				VentanaError("El modo de v¡deo seleccionado no est  disponible","o hubo un error durante su inicializaci¢n");
				detvideo[modo]=0;
				}
			else
				{
				RectanguloRelleno(0,0,resx-1,resy-1,Blanco,AzulOscuro);
				Escribe(resx/2,resy/2-10,Blanco,Arial,"espere 5 segundos");
				FundidoPaleta(In);
				Pausa(5);
				PonVideoVGA();
				Recupera(0,0,639,96,5);
				FundidoPaleta(In);
				Memoriza(200,210,439,60,1);
				Ventana(200,210,439,269);
				Escribe(320,214,Blanco,Arial,"Prueba correcta");
				DibujaMenu(menu_sino,2);
				if (Menu(menu_sino,2)==0)
					detvideo[modo]=2;
				else
					detvideo[modo]=0;
				Recupera(200,210,439,60,1);
				}
			}
		XHazConfig();
		Recupera(160,195,479,90,1);
		}
	while (modo!=7);
	Recupera(150,150,489,180,1);
	}
void XItera(void)
	{
	char cadena[4];
	int i;

	Memoriza(150,150,489,180,1);
	Ventana(150,150,489,329);
	Escribe(320,154,Blanco,Arial,"Configuraci¢n");
	Escribe(320,180,Negro,Arial,"N£mero m ximo de iteraciones");
	Escribe(320,200,Negro,Small,"El n£mero m ximo de iteraciones controla el n£mero");
	Escribe(320,210,Negro,Small,"de veces que el programa opera en un algoritmo para");
	Escribe(320,220,Negro,Small,"comprobar que se cumple una cierta condici¢n de");
	Escribe(320,230,Negro,Small,"salida. Un valor normal es 240 iteraciones. Para");
	Escribe(320,240,Negro,Small,"c lculos menos precisos y m s r pidos se puede dis-");
	Escribe(320,250,Negro,Small,"minuir hasta 16 iteraciones. El valor m ximo es 1024.");
	Marco(305,270,337,291);
	gcvt(it,4,cadena);
	Escribe(-314,275,Negro,Small,cadena);
	DibujaMenu(menu_cambia,1);
	if (Menu(menu_cambia,1)==0)
		{
		do
			i=CapturaEntero(5,305,270,16,1024);
		while (i==15);
		if (i!=14) it=i;
		XHazConfig();
		}
	Recupera(150,150,489,180,1);
	}
void XRadio(void)
	{
	char cadena[4];
	int i;

	Memoriza(150,150,489,180,1);
	Ventana(150,150,489,329);
	Escribe(320,154,Blanco,Arial,"Configuraci¢n");
	Escribe(320,180,Negro,Arial,"Radio de la bola de escape");
	Escribe(320,200,Negro,Small,"El radio de la bola de escape controla");
	Escribe(320,210,Negro,Small,"la condici¢n de salida del bucle del m‚todo");
	Escribe(320,220,Negro,Small,"de tiempo de escape. Su cuadrado debe");
	Escribe(320,230,Negro,Small,"estar entre 4 y 1000. El valor de 4 es el");
	Escribe(320,240,Negro,Small,"indicado para la mayor¡a de los conjuntos.");
	Escribe(320,250,Negro,Small,"Otros valores producir n distintos efectos.");
	Marco(305,270,337,291);
	gcvt(radio,4,cadena);
	Escribe(-314,275,Negro,Small,cadena);
	DibujaMenu(menu_cambia,1);
	if (Menu(menu_cambia,1)==0)
		{
		do
			i=CapturaEntero(5,305,270,4,1000);
		while (i==3);
		if (i!=2) radio=i;
		XHazConfig();
		}
	Recupera(150,150,489,180,1);
	}
void XRadioBio(void)
	{
	char cadena[4];
	int i;

	Memoriza(150,150,489,180,1);
	Ventana(150,150,489,329);
	Escribe(320,154,Blanco,Arial,"Configuraci¢n");
	Escribe(320,180,Negro,Arial,"Radio de la bola de escape para los biomorfos");
	Escribe(320,200,Negro,Small,"El radio de la bola de escape controla");
	Escribe(320,210,Negro,Small,"la condici¢n de salida del bucle del m‚todo");
	Escribe(320,220,Negro,Small,"de tiempo de escape. Su cuadrado debe");
	Escribe(320,230,Negro,Small,"estar entre 4 y 1000. El valor de 1000 es el");
	Escribe(320,240,Negro,Small,"indicado para los conjuntos biomorfos.");
	Escribe(320,250,Negro,Small,"Otros valores producir n distintos efectos.");
	Marco(305,270,337,291);
	gcvt(radiobio,4,cadena);
	Escribe(-314,275,Negro,Small,cadena);
	DibujaMenu(menu_cambia,1);
	if (Menu(menu_cambia,1)==0)
		{
		do
			i=CapturaEntero(5,305,270,4,1000);
		while (i==3);
		if (i!=2) radiobio=i;
		XHazConfig();
		}
	Recupera(150,150,489,180,1);
	}

// Acerca de Fractus I
void XAcerca(void)
	{
	Memoriza(100,100,539,140,2);
	Ventana(100,100,539,379);
	Escribe(320,104,Blanco,Arial,"Acerca de Fractus I");
	Escribe(320,130,Negro,France,"Fractus I");
	Escribe(320,170,Negro,France,"(c) MHIDS Software 1.997");
	Escribe(320,220,AzulOscuro,Arial,"Concebido y programado por:");
	Escribe(320,240,AzulOscuro,Arial,"Jorge M. Hidalgo S nchez");
	DibujaMenu(menu_acerca,1);
	Menu(menu_acerca,1);
	Recupera(100,100,539,140,2);
	}

// Salir del programa
void XSalir(void)
	{
	Memoriza(200,210,439,60,1);
	Ventana(200,210,439,269);
	Escribe(320,214,Blanco,Arial,"Salir del programa");
	DibujaMenu(menu_sino,2);
	op=Menu(menu_sino,2);
	if (op==0 || op==2)
		{
		Recupera(200,210,439,60,1);
		FundidoPaleta(Out);
		restorecrtmode();
		remove("arial.mhf");
		remove("france.mhf");
		remove("small.mhf");
		remove("courier.mhf");
		exit(Bien);
		}
	Recupera(200,210,439,60,1);
	}

// Principal
void main(void)
	{
	InicializaVideo();
	InicializaColor();
	InicializaRaton();

	PonVideoVGA();
	XLeeConfig();
	XDesempaquetaFuentes();
	XDibujaMenuPrincipal();

	do
		{
		op=Menu(menu_principal,30);
		switch (op)
			{
			case  0: XMandel();				break;
			case  5: XPlasma();				break;
			case 10: XCargaDibujo();		break;
			case 11: XGrabaDibujo();		break;
			case 12: XCargaPaleta();		break;
			case 13: XGrabaPaleta();		break;
			case 14: XCargaPalDib();		break;
			case 16: XVerPaleta();			break;
			case 17: XCambiaColor();		break;
			case 18: XCopiaColor();			break;
			case 19: XCreaGradiente();		break;
			case 20: XRestauraPaleta();	break;
			case 23: XVideo();				break;
			case 24: XItera();				break;
			case 25: XRadio();				break;
			case 26: XRadioBio();			break;
			case 28: XAcerca();				break;
			case 29: XSalir();				break;
			case 30: XSalir();				break;
			}
		}
	while (op!=31);
	}