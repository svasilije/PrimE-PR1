// masina stanja: pir -> pozdrav -> alko test -> start/stop dugme na glcd -> servo
#include <p30fxxxx.h>

#include "adc.h"
#include "buzzer.h"
#include "servo.h"
#include "mq3.h"
#include "pir.h"
#include "ldr.h"
#include "uart.h"
#include "glcd.h"
#include "touch.h"
#include "timer.h"

_FOSC(CSW_FSCM_OFF & XT_PLL4);
_FWDT(WDT_OFF);

#define ALKO_LIMIT      3000U   
#define ALKO_PRIPREMA   5       // sekundi odbrojavanja
#define ALKO_UZORAKA    50      // 50 x 100 ms = 5 s uzorka
#define SERVO_POLA_MS   1000U   // vrijeme izmedju krajnjih polozaja

// dugme na sredini ekrana
#define BTN_X1  39
#define BTN_Y1  19
#define BTN_X2  88
#define BTN_Y2  36
#define BTN_PRAG 5              // broj uzastopnih ocitavanja

typedef enum {
    ST_INIT,
    ST_CEKAJ_PIR,
    ST_POZDRAV,
    ST_ALKO_TEST,
    ST_PAO,
    ST_CEKAJ_START,
    ST_MOTOR
} Stanje;

// redoslijed MORA da prati enum
static const char *ime_stanja[] = {
    "INIT", "CEKAJ_PIR", "POZDRAV", "ALKO_TEST", "PAO", "CEKAJ_START", "MOTOR"
};

static volatile unsigned int ms_brojac = 0;

void __attribute__((__interrupt__, no_auto_psv)) _T1Interrupt(void)
{
    IFS0bits.T1IF = 0;
    ms_brojac++;
}

static void delay_ms(unsigned int ms)
{
    unsigned int pocetak = ms_brojac;
    while ((unsigned int)(ms_brojac - pocetak) < ms);
}

static Stanje promijeni_stanje(Stanje sada, Stanje sledece)
{
    RS232_putst("stanje: ");
    RS232_putst(ime_stanja[sada]);
    RS232_putst(" -> ");
    RS232_putst(ime_stanja[sledece]);
    RS232_putst("\r");
    return sledece;
}

static void initAll(void)
{
    initUART1();

    ConfigureLCDPins();
    GLCD_LcdInit();
    GLCD_ClrScr();

    ConfigureADCPins();
    ADCinit();
    LDR_Init();
    MQ3_Init();
    touchInit();
    PIR_Init();
    servoInit();

    Init_T1();
    PR1 = 9999;                 // 1 ms uz fcy = 10 mhz
    T1CONbits.TON = 1;

    ADCON1bits.ADON = 1;
}

static void crtaj_dugme(char *tekst, unsigned char x)
{
    GLCD_ClrScr();
    GLCD_Rectangle(BTN_X1, BTN_Y1, BTN_X2, BTN_Y2);
    GoToXY(x, 3);
    GLCD_Printf(tekst);
}

// vraca 1 samo jednom po dodiru tek kad je panel pusten
static int dugme_pritisnuto(int reset)
{
    static int dodir = 0, pusten = 0, spreman = 0;
    int unutra, ekran_y;

    if (reset) {
        dodir = 0;
        pusten = 0;
        spreman = 0;
        return 0;
    }

    Touch_Panel();
    ekran_y = 64 - (int)Y;
    unutra = X > BTN_X1 && X < BTN_X2 && ekran_y > BTN_Y1 && ekran_y < BTN_Y2;

    if (unutra) {
        pusten = 0;
        if (spreman && ++dodir >= BTN_PRAG) {
            spreman = 0;
            dodir = 0;
            return 1;
        }
    } else {
        dodir = 0;
        if (!spreman && ++pusten >= BTN_PRAG) {
            spreman = 1;
        }
    }
    return 0;
}

static unsigned int alko_prosjek(void)
{
    unsigned long suma = 0;
    int i;

    for (i = 0; i < ALKO_UZORAKA; i++) {
        suma += MQ3_GetValue();
        delay_ms(100);
    }
    return (unsigned int)(suma / ALKO_UZORAKA);
}

int main(void)
{
    Stanje stanje = ST_INIT;
    unsigned int servo_t = 0;
    unsigned char ugao = 0;
    int i;

    initAll();

    while (1) {
        switch (stanje) {
        case ST_INIT:
            servoSetAngle(0);
            GLCD_ClrScr();
           // PIR_Init();         // trazi novi pokret
            stanje = promijeni_stanje(stanje, ST_CEKAJ_PIR);
            break;

        case ST_CEKAJ_PIR:
            if (PIR_MotionStarted()) {
                stanje = promijeni_stanje(stanje, ST_POZDRAV);
            }
            break;

        case ST_POZDRAV:
            if (LDR_IsDark()) {
                RS232_putst("Dobro vece\r");
            } else {
                RS232_putst("Dobar dan\r");
            }
            stanje = promijeni_stanje(stanje, ST_ALKO_TEST);
            break;

        case ST_ALKO_TEST:
            RS232_putst("Molimo vas pristupite alko testu\r");

            for (i = ALKO_PRIPREMA; i > 0; i--) {
                WriteUART1('0' + i);
                RS232_putst("\r");
                delay_ms(1000);
            }

            RS232_putst("Duvajte...\r");
            if (alko_prosjek() > ALKO_LIMIT) {
                stanje = promijeni_stanje(stanje, ST_PAO);
            } else {
                RS232_putst("Test prosao\r");
                crtaj_dugme("START", 49);
                dugme_pritisnuto(1);
                stanje = promijeni_stanje(stanje, ST_CEKAJ_START);
            }
            break;

        case ST_PAO:
            for (i = 0; i < 3; i++) {
                buzz();
                delay_ms(200);
            }
            RS232_putst("Niste u stanju da vozite, probajte kasnije\r");
            stanje = promijeni_stanje(stanje, ST_INIT);
            break;

        case ST_CEKAJ_START:
            if (dugme_pritisnuto(0)) {
                crtaj_dugme("STOP", 52);
                dugme_pritisnuto(1);
                ugao = 0;
                servo_t = ms_brojac;
                stanje = promijeni_stanje(stanje, ST_MOTOR);
            }
            break;

        case ST_MOTOR:
            // servo ide -90 <-> +90, tj. 0 <-> 180 u drajveru
            if ((unsigned int)(ms_brojac - servo_t) >= SERVO_POLA_MS) {
                servo_t = ms_brojac;
                ugao = (ugao == 0) ? 180 : 0;
                servoSetAngle(ugao);
            }
            if (dugme_pritisnuto(0)) {
                stanje = promijeni_stanje(stanje, ST_INIT);
            }
            break;
        }
    }

    return 0;
}