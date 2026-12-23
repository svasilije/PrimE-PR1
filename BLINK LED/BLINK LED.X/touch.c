#include "touch.h"

/*===============================================================================
  TOUCH PANEL (radi paralelno sa GLCD-om)

  Sve se odvija u ADC prekidu, preko Touch_ADC_Update: naizmenicno se napaja
  X pa Y osa, sacekaju se TOUCH_SMIRENJE prekida da se napon smiri i tek onda
  se uzme vrednost. Ne koristi tajmere, ne ceka u petlji i ne dira pinove
  displeja, pa main sme da crta u isto vreme.
===============================================================================*/

/* skaliranje mnozenjem umesto deljenjem, da prekid bude kratak */
#define TOUCH_KX	((unsigned int)(128UL*65536UL/(TOUCH_X_MAX-TOUCH_X_MIN)))
#define TOUCH_KY	((unsigned int)(64UL*65536UL/(TOUCH_Y_MAX-TOUCH_Y_MIN)))

static volatile unsigned int touch_raw_x=0, touch_raw_y=0;
static volatile unsigned int touch_xy=0;	/* x<<8 | y, cita se odjednom */
static volatile unsigned char touch_pritisnut=0;
static volatile unsigned char touch_klik=0;

static void touch_osa_x(void)
{
	TOUCH_DRIVE_B=0;
	TOUCH_DRIVE_A=1;
}

static void touch_osa_y(void)
{
	TOUCH_DRIVE_A=0;
	TOUCH_DRIVE_B=1;
}

void Touch_Init(void)
{
	ADPCFGbits.PCFG8=0;	/* AN8, AN9 analogni ulazi */
	ADPCFGbits.PCFG9=0;
	TRISBbits.TRISB8=1;
	TRISBbits.TRISB9=1;

	touch_osa_x();
	TOUCH_DRIVE_A_TRIS=0;
	TOUCH_DRIVE_B_TRIS=0;
}

static unsigned char touch_skaliraj(unsigned int raw, unsigned int min, unsigned int k, unsigned char max)
{
	unsigned long v;

	if (raw<=min)
		return 0;
	v=((unsigned long)(raw-min)*k)>>16;
	if (v>max)
		return max;
	return (unsigned char)v;
}

static unsigned int touch_abs(unsigned int a, unsigned int b)
{
	if (a>b)
		return a-b;
	return b-a;
}

/* obrada jednog para merenja; dodir vazi tek kad se dva uzastopna slazu */
static void touch_obradi(unsigned int rx, unsigned int ry)
{
	static unsigned int prosli_x=0, prosli_y=0;
	static unsigned char bez_dodira=0;
	unsigned char x,y;

	if (rx<TOUCH_PRAG || ry<TOUCH_PRAG)
	{
		prosli_x=0;
		prosli_y=0;
		if (bez_dodira<2)
			bez_dodira++;
		else
			touch_pritisnut=0;
		return;
	}
	bez_dodira=0;

	if (prosli_x && touch_abs(rx,prosli_x)<TOUCH_RAZLIKA && touch_abs(ry,prosli_y)<TOUCH_RAZLIKA)
	{
		x=touch_skaliraj((rx+prosli_x)/2,TOUCH_X_MIN,TOUCH_KX,127);
		y=touch_skaliraj((ry+prosli_y)/2,TOUCH_Y_MIN,TOUCH_KY,63);
#if TOUCH_OKRENI_X
		x=127-x;
#endif
#if TOUCH_OKRENI_Y
		y=63-y;
#endif
		touch_xy=((unsigned int)x<<8) | y;
		if (!touch_pritisnut)
		{
			touch_pritisnut=1;
			touch_klik=1;
		}
	}
	prosli_x=rx;
	prosli_y=ry;
}

/* poziva se iz _ADCInterrupt: an8 = X, an9 = Y */
void Touch_ADC_Update(unsigned int an8, unsigned int an9)
{
	static unsigned char brojac=0;
	static unsigned char meri_y=0;

	if (++brojac<TOUCH_SMIRENJE)
		return;
	brojac=0;

	if (!meri_y)
	{
		touch_raw_x=an8;
		touch_osa_y();
		meri_y=1;
	}
	else
	{
		touch_raw_y=an9;
		touch_osa_x();
		meri_y=0;
		touch_obradi(touch_raw_x,touch_raw_y);
	}
}

unsigned char Touch_Read(unsigned char *x, unsigned char *y)
{
	unsigned int xy=touch_xy;

	if (!touch_pritisnut)
		return 0;
	*x=(unsigned char)(xy>>8);
	*y=(unsigned char)(xy & 0xFF);
	return 1;
}

unsigned char Touch_Click(unsigned char *x, unsigned char *y)
{
	unsigned int xy;

	if (!touch_klik)
		return 0;
	touch_klik=0;
	xy=touch_xy;
	*x=(unsigned char)(xy>>8);
	*y=(unsigned char)(xy & 0xFF);
	return 1;
}

unsigned char Touch_InRect(unsigned char x, unsigned char y,
	unsigned char x1, unsigned char y1, unsigned char x2, unsigned char y2)
{
	return (x>=x1 && x<=x2 && y>=y1 && y<=y2);
}

void Touch_GetRaw(unsigned int *x, unsigned int *y)
{
	*x=touch_raw_x;
	*y=touch_raw_y;
}
