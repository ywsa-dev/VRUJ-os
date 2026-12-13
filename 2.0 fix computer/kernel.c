#include <stdarg.h>
#include "../vruj.h"
char* arr1=(char*)0xB8000;
int j=0;
static volatile unsigned int g_ticks = 0;
int cnt=0;
int kmain(){
    clearscreen(0x0F);
    kstr("Repairing file system on /VRUJ/2.0:\nThe type of the file system is VRUJ.\nOne of your disks contains errors and needs to be repaired.\nThis process may take several hours to complete. It is strongly recommended to let it complete.\n",0x0F);
    kSleep(1000);
    kstrm("Reset the error data.... ",0x0F,50);
    int i=0;
    kSleep(20);
    while(i<=90){
        knum(i,0x0F);
        kstr("%",0x0F);
        kSleep(30);
        arr1[j-2]=0;
        arr1[j-4]=0;
        if (i >= 10) {
            arr1[j-6]=0;
            j-=6;
        } else {
            j-=4;
        }
        i++;
    }
    kstrm("[fail]",0x04,50);
    kSleep(2000);
    clearscreen(0x37);
    kstr("The operating system has shut down to prevent damage to the computer.\nThis issue appears to be caused by a failure to recover core files;\nit is estimated that the recovery process stopped at 90%.\nThe computer will automatically reboot after this screen appears.\nLoading.... ",0x37);
    kSleep(1000);
    i=0;
    while(i<=99){
        knum(i,0x37);
        kstr("%",0x37);
        kSleep(2000);
        arr1[j-2]=0;
        arr1[j-4]=0;
        if (i >= 10) {
            arr1[j-6]=0;
            j-=6;
        } else {
            j-=4;
        }
        i+=25;
    }
    kstrm("fail.... [99%]",0x37,35);
    kSleep(2000);
    reboot();
    while(1){
        ;
    }
} 