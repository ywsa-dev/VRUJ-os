#include <stdarg.h>
#include "../vruj.h"
char* arr1=(char*)0xB8000;
int j=0;
static volatile unsigned int g_ticks = 0;
int cnt=0;
int kmain(){
    clearscreen(0x0F);
    kstr("Your PC Died by a virus.\n",0x0F);
    kSleep(1000);
    kstr("PC Death.\n",0x01);
    kSleep(1500);
    clearscreen(0x0F);
    while(cnt<=5){
        kstr("0x0",0x04);
        knum(cnt,0x04);
        kstr(" Death\n",0x04);
        kSleep(700);
        cnt++;
    }
    kSleep(1000);
    clearscreen(0x0F);
    kstr("DeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath",0x02);
    kSleep(1000);
    clearscreen(0x02);
    kstr("\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath",0x02);
    kSleep(1000);
    clearscreen(0x02);
    kstr("\n\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath\nDeathDeathDeathDeath",0x02);
    kSleep(900);
    clearscreen(0x04);
    kstr("kernel.bin",0x74);
    kSleep(3000);
    kstr("\nkernel.bin",0x74);
    kSleep(3000);
    clearscreen(0x37);
    kstr("Vruj 1.0> ",0x0F);
    kSleep(100);
    kstrm(" cd ;v/VRUJ/reboot",0x0F,120);
    kSleep(800);
    kstr("\n;v/VRUJ/reboot> ",0x0F);
    kSleep(100);
    kstrm(" restrt --VRUJ",0x0F,120);
    kSleep(1500);
    cnt=0;
    while(cnt<5){
        clearscreen(0x17);
        kSleep(300);
        clearscreen(0x27);
        kSleep(300);
        clearscreen(0x37);
        kSleep(300);
        clearscreen(0x47);
        kSleep(300);
        clearscreen(0x57);
        kSleep(300);
        cnt++;
    }
    reboot();
    while(1){
        ;
    }
} 