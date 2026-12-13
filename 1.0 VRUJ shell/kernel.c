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