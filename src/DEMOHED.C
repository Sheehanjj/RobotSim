# include <stdio.h>
# include <graphics.h>

FILE *fp;

int H,V;
int x,y;
int i;
int color1,color2,color3,color4;
unsigned size;
char image[1722];
char *buffer=image;

struct byte {
   int a : 1;
   int b : 1;
   int c : 1;
   int d : 1;
   int e : 1;
   int f : 1;
   int g : 1;
   int h : 1;
   };

union bits{
   unsigned char ch;
   struct byte bit;}
ascii;

void graphics_setup (void);
void display_colors (void);

main(){

graphics_setup();
cleardevice();
fp=fopen("DEMOHED.TIF","rb");
x=0;
y=0;
i=0;

while(i<212){
   ascii.ch=getc(fp);
   i++;}

for (i=1;i<=8;i=i*2){

   x=0;
   y=0;

   while (y<97){
	 ascii.ch=getc(fp);
	 display_colors();
	 if (x==296){ x=0; y++;} else x=x+8;}}

fclose(fp);

setcolor(15);

rectangle(0,0,304,95);

size=imagesize(0,0,305,10);
fp=fopen("DEMOHED.HED","wb");
for (i=10;i<=100;i=i+10){
   getimage(0,i-10,305,i,buffer);
   putimage(300,200+i,buffer,COPY_PUT);
   fwrite(image,sizeof(image),1,fp);}
fclose(fp);

while (bioskey(1)==0);

closegraph();}

void graphics_setup(void){      /* establishes EGAHI graphics mode */

int graphics_adapter,graphics_mode;

detectgraph(&graphics_adapter,&graphics_mode);
if ((graphics_adapter==3)||(graphics_adapter==9)){
   if (graphics_adapter==9) graphics_mode=1;
   initgraph(&graphics_adapter,&graphics_mode,"");
   H=getmaxx();
   V=getmaxy();}
return;}

void display_colors(void){

int color;

   if (ascii.bit.h){
	 color=getpixel(x,y);
	 putpixel(x,y,i+color);}

   if (ascii.bit.g){
	 color=getpixel(x+1,y);
	 putpixel(x+1,y,i+color);}

   if (ascii.bit.f){
	 color=getpixel(x+2,y);
	 putpixel(x+2,y,i+color);}

   if (ascii.bit.e){
	 color=getpixel(x+3,y);
	 putpixel(x+3,y,i+color);}

   if (ascii.bit.d){
	 color=getpixel(x+4,y);
	 putpixel(x+4,y,i+color);}

   if (ascii.bit.c){
	 color=getpixel(x+5,y);
	 putpixel(x+5,y,i+color);}

   if (ascii.bit.b){
	 color=getpixel(x+6,y);
	 putpixel(x+6,y,i+color);}

   if (ascii.bit.a){
	 color=getpixel(x+7,y);
	 putpixel(x+7,y,i+color);}

return;}