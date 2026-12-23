/*===============================================================================
  TEST: GLCD + touch + ADC + Timer2

  Ekran:
    red 0   sirove ADC vrednosti panela (za kalibraciju)
    red 1   koordinate dodira, ili crtice kad nema dodira
    red 2   fotootpornik
    red 3   sekunde od ukljucenja (provera Timera 2)
    dole    dugmad A i B, svako broji svoje dodire
===============================================================================*/
#include <p30fxxxx.h>
#include "glcd.h"
#include "adc.h"
#include "timer.h"

/* Ako tvoj projekat vec ima svoje konfiguracione bite, zadrzi njih. */
_FOSC(CSW_ON_FSCM_OFF & XT_PLL4);
_FWDT(WDT_OFF);
_FGS(CODE_PROT_OFF);

/* polozaj dugmadi: gornji levi i donji desni ugao */
#define A_X1	4
#define A_Y1	42
#define A_X2	60
#define A_Y2	61

#define B_X1	67
#define B_Y1	42
#define B_X2	123
#define B_Y2	61

/* ispisuje broj poravnat udesno na zadati broj mesta (najvise 5) */
void IspisiBroj(unsigned int broj, unsigned char mesta)
{
	char tekst[6];
	unsigned char i;

	if (mesta>5)
		mesta=5;
	tekst[mesta]=0;

	i=mesta;
	while (i>0)
	{
		i--;
		if (broj==0 && i!=mesta-1)
		{
			tekst[i]=' ';
		}
		else
		{
			tekst[i]='0'+(broj%10);
			broj=broj/10;
		}
	}
	GLCD_Printf(tekst);
}

/* delovi ekrana koji se ne menjaju */
void NacrtajEkran(void)
{
	GLCD_ClrScr();

	GoToXY(0,0);
	GLCD_Printf("RAW");
	GoToXY(0,1);
	GLCD_Printf("X:    Y:");
	GoToXY(0,2);
	GLCD_Printf("LDR:");
	GoToXY(0,3);
	GLCD_Printf("SEK:");

	GLCD_Rectangle(A_X1,A_Y1,A_X2,A_Y2);
	GLCD_Rectangle(B_X1,B_Y1,B_X2,B_Y2);
}

void IspisiDugmad(unsigned int a, unsigned int b)
{
	GoToXY(17,6);
	GLCD_Printf("A:");
	IspisiBroj(a,3);

	GoToXY(80,6);
	GLCD_Printf("B:");
	IspisiBroj(b,3);
}

void IspisiMerenja(unsigned int sekunde)
{
	unsigned int raw_x,raw_y;
	unsigned char x,y;

	Touch_GetRaw(&raw_x,&raw_y);
	GoToXY(24,0);
	IspisiBroj(raw_x,4);
	GoToXY(54,0);
	IspisiBroj(raw_y,4);

	if (Touch_Read(&x,&y))
	{
		GoToXY(12,1);
		IspisiBroj(x,3);
		GoToXY(48,1);
		IspisiBroj(y,3);
	}
	else
	{
		GoToXY(12,1);
		GLCD_Printf("---");
		GoToXY(48,1);
		GLCD_Printf("---");
	}

	GoToXY(24,2);
	IspisiBroj(adc_ldr_raw,4);

	GoToXY(24,3);
	IspisiBroj(sekunde,5);
}

int main(void)
{
	unsigned char x,y;
	unsigned int brojac_a=0,brojac_b=0;
	unsigned int sekunde=0;
	unsigned int proslo_ekran=0,proslo_sekunda=0;

	ConfigureADCPins();
	ConfigureLCDPins();	/* posle ConfigureADCPins, zbog RB0 */
	Init_T2();

	while (t2_ms<100);	/* da se napajanje displeja smiri */

	GLCD_LcdInit();
	Touch_Init();
	ADCinit();
	ADCON1bits.ADON=1;

	NacrtajEkran();
	IspisiDugmad(brojac_a,brojac_b);

	while (1)
	{
		/* dugmad: Touch_Click javlja svaki dodir samo jednom */
		if (Touch_Click(&x,&y))
		{
			if (Touch_InRect(x,y,A_X1,A_Y1,A_X2,A_Y2))
			{
				brojac_a++;
				IspisiDugmad(brojac_a,brojac_b);
			}
			if (Touch_InRect(x,y,B_X1,B_Y1,B_X2,B_Y2))
			{
				brojac_b++;
				IspisiDugmad(brojac_a,brojac_b);
			}
		}

		/* sekunde */
		if (t2_ms-proslo_sekunda>=1000)
		{
			proslo_sekunda=proslo_sekunda+1000;
			sekunde++;
		}

		/* osvezavanje brojeva na svakih 200ms */
		if (t2_ms-proslo_ekran>=200)
		{
			proslo_ekran=t2_ms;
			IspisiMerenja(sekunde);
		}
	}

	return 0;
}