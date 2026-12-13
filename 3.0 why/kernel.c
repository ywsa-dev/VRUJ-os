#include <stdarg.h>
#include "../vruj.h"
#include "whygets.h"
char* arr1=(char*)0xB8000;
int j=0;
static volatile unsigned int g_ticks = 0;
int cnt=1;
char input[256];
int kmain(){
    clearscreen(0x0F);
    loop:
    kstr("why /vruj/why> ",0x0F);
    kgets(input,256,0x0F);
    if(cnt==1){
        kstrm("Why do I have to do something like this?\n",0x0F,30);
        kSleep(100);
    }
    else if(cnt==2){
        kstrm("Ugh, what a hassle.\n",0x0F,30);
        kSleep(100);
    }
    else if(cnt==3){
        kstrm("Stop ordering!\n",0x04,30);
        kSleep(100);
    }
    else if(cnt==4){
        set_screen_color(0x4F);
        kstrm("This is your final warning! Stop ordering.\n",0x4F,30);
        kSleep(100);
    }
    else if(cnt==5){
        set_screen_color(0x34);
        kstrm("Oh. I will reboot it.",0x34,30);
        kSleep(1000);
        reboot();
    }
    cnt++;
    goto loop;
    while(1){
        ;
    }
}