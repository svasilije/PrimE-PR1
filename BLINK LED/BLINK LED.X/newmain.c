/* 
 * File:   newmain.c
 * Author: dr Vladimir Rajs
 * Opis programa: Uklju?uju se i iskljuciju se diode na pinovima B4 i B5
 * proizvoljnom frekvencijom. 
 * Akcenat programa je ozan?avanju izlaznih pinova na mikrokontroleru
 * Created on 16. mart 2017., 10.04
 */

#include <stdio.h>
#include <stdlib.h>
#include<p30fxxxx.h>

_FOSC(CSW_FSCM_OFF & XT_PLL4);//instruction takt je isti kao i kristal
_FWDT(WDT_OFF);


int main(int argc, char** argv) {
   
    unsigned int broj1,broj2;

	ADPCFGbits.PCFG4=1;//defini?emo da pin B4 nije analogni vec digitalni
	ADPCFGbits.PCFG5=1;//defini?emo da pin B5 nije analogni vec digitalni

	TRISBbits.TRISB4=0;//konfigurisemo kao izlaz
	TRISBbits.TRISB5=0;//konfigurisemo kao izlaz
	TRISDbits.TRISD0=1;//konfigurisemo kao ulaz
  
	while(1)
	{

        for(broj1=0;broj1<700;broj1++)
        for(broj2=0;broj2<300;broj2++);

	LATBbits.LATB4=~LATBbits.LATB4;
	LATBbits.LATB5=~LATBbits.LATB5;

	for(broj1=0;broj1<700;broj1++)
	for(broj2=0;broj2<300;broj2++);

	}// while    
    return (EXIT_SUCCESS);
}//main

