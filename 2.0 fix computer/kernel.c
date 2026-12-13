#include <stdarg.h>
char* arr1=(char*)0xB8000;
int j=0;
static volatile unsigned int g_ticks = 0;
void reboot() {
    __asm__ volatile("outb %%al, $0x64" : : "a"(0xFE));
}
void clearscreen(unsigned char a){
    int i=0;
    while(i<80*25*2){
        arr1[i]=0;
        arr1[i+1]=a;
        i+=2;
    }
    j=0;
}
void kSleep(unsigned int ms) {
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x36), "Nd"((unsigned short)0x43));
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)(1193 & 0xFF)), "Nd"((unsigned short)0x40));
    __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)(1193 >> 8)), "Nd"((unsigned short)0x40));
    for (unsigned int i = 0; i < ms; i++) {
        unsigned short p = 0xFFFF, c;
        unsigned char l, h;
        do {
            __asm__ volatile ("outb %0, %1" : : "a"((unsigned char)0x00), "Nd"((unsigned short)0x43));
            __asm__ volatile ("inb %1, %0" : "=a"(l) : "Nd"((unsigned short)0x40));
            __asm__ volatile ("inb %1, %0" : "=a"(h) : "Nd"((unsigned short)0x40));
            c = (unsigned short)((h << 8) | l);
        } while (c <= p && (p = c, 1));
    }
}
void kstr(char* str,unsigned char a){
    int i=0;
    while(str[i]){
        if (str[i]=='\n') {
            j=(j/160)*160+160;
            i++;
            continue;
        }
        arr1[j]=str[i];
        arr1[j+1]=a;
        i++;
        j+=2;
    }
}
void kstrm(char* str,unsigned char a,int t){
    int i=0;
    while(str[i]){
        if (str[i]=='\n') {
            j=(j/160)*160+160;
            i++;
            continue;
        }
        arr1[j]=str[i];
        arr1[j+1]=a;
        i++;
        j+=2;
        kSleep(t);
    }
}
void knum(int num, unsigned char color) {
    char buf[16];
    int i=0;
    if (num==0) {
        kstr("0",color);
        return;
    }
    unsigned int u=(num < 0)?(unsigned int)(-num) : (unsigned int)num;
    if (num<0){
        kstr("-",color);
    }
    while (u>0&&i<15) {
        buf[i++]=(char)('0'+(u%10));
        u/=10;
    }
    while (i>0) {
        char ch[2];
        ch[0]=buf[--i];
        ch[1]='\0';
        kstr(ch,color);
    }
}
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