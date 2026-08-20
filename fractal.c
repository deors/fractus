
/******************************
 *                            *
 * MHIDS Software - FRACTAL.C *
 *                            *
 ******************************/

// Variables externas
extern int it,radio,radiobio;

// Procedimientos auxiliares
void ajustar(int,int,int,int,int,int,int);
void dividir(int,int,int,int,int);

// Conjunto de Benoit B. Mandelbrot
void MandelEsc(float xmin,float xmax,float ymin,float ymax)
	{
	double dx,dy,pre,pim,pr,pi,pri,pii;
	int x,y,k;

	dx=(xmax-xmin)/(resx-1);
	dy=(ymax-ymin)/(resy-1);
	for (y=0;y<resy;y++)
		{
		for (x=0;x<resx;x++)
			{
			pri=xmin+x*dx;
			pii=ymax-y*dy;
			pr=pi=0;
			for (k=1;k<=it;k++)
				{
				pre=cua(pr)-cua(pi)+pri;
				pim=2*pr*pi+pii;
				pr=pre;
				pi=pim;
				if (cua(pre)+cua(pim)>radio)
					{
					PonPunto(x,y,(k%ncol)+16);
					break;
					}
				}
			if (EstadoRaton()!=0) return;
			}
		}
	}

// Fractales por el m‚todo de plasma
void PlasmaR(int disp)
	{
	randomize();
	PonPunto(0,0,1+(((rand()/ncol)*(ncol-1))>>7)+16);
	PonPunto(resx-1,0,1+(((rand()/ncol)*(ncol-1))>>7)+16);
	PonPunto(resx-1,resy-1,1+(((rand()/ncol)*(ncol-1))>>7)+16);
	PonPunto(0,resy-1,1+(((rand()/ncol)*(ncol-1))>>7)+16);
	dividir(0,0,resx-1,resy-1,disp);
	}
	void ajustar(int xa,int ya,int x,int y,int xb,int yb,int disp)
		{
		long aleat;
		if (LeePunto(x,y)!=0) return;
		aleat=((long)disp)*((rand()-16383));
		aleat=aleat*(abs(xa-xb)+abs(ya-yb));
		aleat=aleat>>18;
		aleat=((LeePunto(xa,ya)+LeePunto(xb,yb)+1)>>1)+aleat;
		if (aleat<16)    aleat=16;
		if (aleat>=ncol) aleat=ncol-1;
		PonPunto(x,y,aleat);
		}
	void dividir(int x1,int y1,int x2,int y2,int disp)
		{
		int x,y,v;
		if (x2-x1<2 && y2-y1<2) return;
		x=(x1+x2)>>1;
		y=(y1+y2)>>1;
		ajustar(x1,y1,x ,y1,x2,y1,disp);
		ajustar(x2,y1,x2,y ,x2,y2,disp);
		ajustar(x1,y2,x ,y2,x2,y2,disp);
		ajustar(x1,y1,x1,y ,x1,y2,disp);
		if (LeePunto(x,y)==0)
			{
			v=(LeePunto(x1,y1)+LeePunto(x2,y1)+LeePunto(x2,y2)+LeePunto(x1,y2)+2)>>2;
			PonPunto(x,y,v);
			}
		dividir(x1,y1,x ,y ,disp);
		dividir(x ,y1,x2,y ,disp);
		dividir(x ,y ,x2,y2,disp);
		dividir(x1,y ,x ,y2,disp);
		}
void PlasmaC(int ncir,int radmax)
	{
	int centrox[5000],centroy[5000],radio[5000],color[5000];
	int col,dx,dy,i,n,x,y;
	long tot;

	randomize();
	for (n=0;n<ncir;n++)
		{
		centrox[n]=(int)(resx*((float)rand()/RAND_MAX));
		centroy[n]=(int)(resy*((float)rand()/RAND_MAX));
		radio[n]=(int)(radmax*((float)rand()/RAND_MAX));
		color[n]=(int)(ncol*((float)rand()/RAND_MAX));
		}
	for (y=0;y<resy;y++)
		{
		for (x=0;x<resx;x++)
			{
			col=i=0;
			tot=0;
			for (n=0;n<ncir;n++)
				{
				dx=x-centrox[n];
				dy=y-centroy[n];
				if (cua(dx)+cua(dy)<=cua(radio[n]))
					{
					i++;
					tot=tot+color[n];
					}
				}
			if (i>0) col=(int)(tot/i);
			PonPunto(x,y,col+16);
			}
		if (EstadoRaton()!=0) return;
		}
	}
