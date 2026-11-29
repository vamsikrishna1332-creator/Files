#include <stdint.h>
#define W 1024
#define H 768
#define RGB(r,g,b) ((uint32_t)((r)<<16)|((g)<<8)|(b))
typedef struct __attribute__((packed)) { uint32_t address; uint16_t pitch,width,height; uint8_t bpp; } Video;
static volatile uint32_t *fb;
static uint32_t pitch,width,height;
static int window=0;
static char terminal[48]="DRAEVIX 3.0 native kernel";
static inline uint8_t inb(uint16_t p){uint8_t v;__asm__ volatile("inb %1,%0":"=a"(v):"Nd"(p));return v;}
static void pixel(int x,int y,uint32_t c){ if((unsigned)x<width&&(unsigned)y<height)fb[y*pitch+x]=c; }
static void rect(int x,int y,int w,int h,uint32_t c){for(int j=0;j<h;j++)for(int i=0;i<w;i++)pixel(x+i,y+j,c);}
static uint32_t blend(uint32_t a,uint32_t b,int alpha){int q=255-alpha;return RGB((((a>>16)&255)*q+((b>>16)&255)*alpha)/255,(((a>>8)&255)*q+((b>>8)&255)*alpha)/255,((a&255)*q+(b&255)*alpha)/255);}
static void circle(int x,int y,int r,uint32_t c){for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++)if(i*i+j*j<=r*r)pixel(x+i,y+j,c);}
static const uint8_t glyphs[43][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,14},{17,17,17,31,17,17,17},
{14,4,4,4,4,4,14},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
{2,6,10,18,31,2,2},{31,16,30,1,1,17,14},{6,8,16,30,17,17,14},{31,1,2,4,8,8,8},
{14,17,17,14,17,17,14},{14,17,17,15,1,2,12},
{0,0,0,0,0,0,0},{0,4,4,4,0,4,0},{0,0,0,31,0,0,0},{0,0,0,0,0,12,12},{0,0,0,4,0,0,0},{0,0,2,4,8,16,0},{0,0,0,0,0,0,0}};
static int idx(char c){if(c>='A'&&c<='Z')return c-'A';if(c>='a'&&c<='z')return c-'a';if(c>='0'&&c<='9')return c-'0'+26; if(c=='!')return 37;if(c=='-')return 38;if(c=='.')return 39;if(c==':')return 40;if(c=='/')return 41;return 36;}
static void text(int x,int y,const char *s,uint32_t c,int scale){for(;*s;s++,x+=6*scale){int n=idx(*s);for(int a=0;a<7;a++)for(int b=0;b<5;b++)if(glyphs[n][a]&(16>>b))rect(x+b*scale,y+a*scale,scale,scale,c);}}
static void gradient(void){for(unsigned y=0;y<height;y++){for(unsigned x=0;x<width;x++){int rr=111-(int)(x*83/width)-(int)(y*12/height);int gg=0;int bb=194-(int)(x*106/width)+(int)(y*21/height);pixel(x,y,RGB(rr,gg,bb));}}}
static void wallpaper(void){gradient();
 int cx=width*54/100,cy=height*51/100;
 for(int k=0;k<5;k++){int rx=width*(28+k*4)/100,ry=height*(12+k*3)/100;for(int d=0;d<1024;d++){
 int t=d<512?d:1023-d;int x=cx-rx+(2*rx*d/1024);int z=t*(512-t);int y=cy-(int)((int64_t)ry*4*z/(512*512));
 pixel(x,y-(x-cx)/3,RGB(137,80,207));pixel(x,2*cy-y-(x-cx)/3,RGB(104,75,174));}}
 int px=width*46/100,py=height*43/100,r=height/9;
 for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++){int d=i*i+j*j;if(d<=r*r){int light=(r-i-j)/3;int red=113+light*2,blue=212+light;if(red>255)red=255;if(red<0)red=0;if(blue>255)blue=255;pixel(px+i,py+j,RGB(red,37+light/2,blue));}}
 for(int x=-r*12/10;x<r*13/10;x++){int yy=py+r/3-x/3+(x*x)/(r*12);for(int j=-6;j<=6;j++)pixel(px+x,yy+j,RGB(249,130+(j+6)*4,177+(j+6)*3));}
 circle(px+r/4,py-r/3,r/7,RGB(105,13,223));circle(px-r/3,py-r/5,r/11,RGB(136,56,229));
 circle(width*79/100,height*29/100,height/25,RGB(183,58,235));
 circle(width*60/100,height*70/100,height/38,RGB(237,104,211));
 circle(width*30/100,height*74/100,height/60,RGB(224,90,230));
}
static void icon(int x,int y,int type){uint32_t color=type==0?RGB(35,132,241):type==1?RGB(41,189,181):type==2?RGB(52,135,245):RGB(86,101,250);rect(x,y,38,38,color);rect(x+4,y+4,30,22,blend(color,RGB(255,255,255),60));rect(x+7,y+9,24,11,RGB(40,40,120));rect(x+13,y+28,13,3,RGB(240,240,255));}
static void dock(void){rect(0,height-45,width,45,RGB(174,145,211));for(int i=0;i<10;i++){int x=width/2-173+i*38;rect(x,height-36,30,30,i%2?RGB(29,94,208):RGB(58,72,151));rect(x+4,height-32,22,22,i%2?RGB(78,204,235):RGB(120,89,222));}text(18,height-28,"D",RGB(255,255,255),2);text(width-96,height-27,"14:10",RGB(37,26,55),1);}
static void desktop(void){wallpaper();const char *names[]={"COMPUTER","MANUAL","TRANSLATE","BROWSER","DEEPIN HOME"};for(int i=0;i<5;i++){int y=20+i*96;icon(30,y,i%4);text(12,y+45,names[i],RGB(255,255,255),1);}dock();}
static void panel(void){rect(width/4,height/5,width/2,height/2,RGB(24,19,62));rect(width/4,height/5,width/2,39,RGB(83,32,151));text(width/4+15,height/5+12,window==1?"DRAEVIX TERMINAL":window==2?"ABOUT DRAEVIX":"FILES",RGB(255,255,255),2);text(width*3/4-32,height/5+11,"X",RGB(255,128,170),2);if(window==1){text(width/4+18,height/5+65,"DRAEVIX NATIVE KERNEL",RGB(106,240,214),2);text(width/4+18,height/5+99,"TYPE HELP OR CLEAR",RGB(192,186,225),1);text(width/4+18,height/5+133,terminal,RGB(255,255,255),1);}else if(window==2){text(width/4+18,height/5+75,"DRAEVIX 3.0 GENESIS",RGB(255,255,255),2);text(width/4+18,height/5+110,"BARE METAL X86 KERNEL",RGB(149,225,237),1);}else{text(width/4+18,height/5+75,"FILESYSTEM NOT YET IMPLEMENTED",RGB(245,229,255),1);}}
static void draw(void){desktop();if(window)panel();}
static int shifted=0;
static char decode(uint8_t s){static const char sc[128]={[0x02]='1',[0x03]='2',[0x04]='3',[0x05]='4',[0x06]='5',[0x07]='6',[0x08]='7',[0x09]='8',[0x0a]='9',[0x0b]='0',[0x10]='q',[0x11]='w',[0x12]='e',[0x13]='r',[0x14]='t',[0x15]='y',[0x16]='u',[0x17]='i',[0x18]='o',[0x19]='p',[0x1e]='a',[0x1f]='s',[0x20]='d',[0x21]='f',[0x22]='g',[0x23]='h',[0x24]='j',[0x25]='k',[0x26]='l',[0x2c]='z',[0x2d]='x',[0x2e]='c',[0x2f]='v',[0x30]='b',[0x31]='n',[0x32]='m',[0x39]=' '};char c=sc[s];return shifted&&c>='a'&&c<='z'?c-32:c;}
static void keyboard(uint8_t s){if(s==0x2a||s==0x36){shifted=1;return;}if(s==0xaa||s==0xb6){shifted=0;return;}if(s&128)return;if(s==0x01){window=0;draw();return;}if(s==0x3b){window=1;draw();return;}if(s==0x3c){window=2;draw();return;}if(s==0x3d){window=3;draw();return;}if(window!=1)return;int n=0;while(terminal[n]&&n<45)n++;if(s==0x0e){if(n)terminal[n-1]=0;}else if(s==0x1c){terminal[n]=0;if(terminal[0]=='h'||terminal[0]=='H'){const char *r="F1 TERMINAL F2 ABOUT F3 FILES";int i=0;while(r[i]&&i<47){terminal[i]=r[i];i++;}terminal[i]=0;}else if(terminal[0]=='c'||terminal[0]=='C')terminal[0]=0;else{const char *r="COMMAND NOT FOUND";int i=0;while(r[i]){terminal[i]=r[i];i++;}terminal[i]=0;}}else{char c=decode(s);if(c&&n<46){terminal[n]=c;terminal[n+1]=0;}}draw();}
void kernel_main(Video *video){if(video->bpp!=32||video->width<640||video->height<480){
 uint8_t *v=(uint8_t*)0xa0000;for(int i=0;i<64000;i++)v[i]=(i/320/8)%16;for(;;)__asm__ volatile("hlt");}
 window=0;shifted=0;fb=(volatile uint32_t*)(uintptr_t)video->address;pitch=video->pitch/4;width=video->width;height=video->height;draw();
 for(;;){if(inb(0x64)&1){keyboard(inb(0x60));}__asm__ volatile("pause");}}
