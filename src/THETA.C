# include <alloc.h>
# include <stdio.h>
# include <graphics.h>

void graphics_setup (void);
void capture_images (void);

main(){

graphics_setup();
capture_images();}


void capture_images(void){

FILE *fp;
unsigned size;
void *buffer;

char alpha[2];
char theta[2];

alpha[0]=(int) 224;
theta[0]=(int) 233;
alpha[1]='\0';
theta[1]='\0';

cleardevice();

setcolor(15);
rectangle(55,40,420,200);
setfillstyle(1,12);
floodfill(56,41,15);
setcolor(15);
outtextxy(150,70,theta);
outtextxy(200,70,alpha);
size=imagesize(150,70,160,80);
buffer=malloc(size);

fp=fopen("THETA.DAT","wb");

getimage(150,70,160,80,buffer);
putimage(250,70,buffer,COPY_PUT);

getimage(200,70,210,80,buffer);
putimage(300,70,buffer,COPY_PUT);
fwrite(buffer,sizeof(buffer),1,fp);

fclose(fp);

while (!bioskey(1));

closegraph();}



void graphics_setup(void){      /* establishes EGAHI graphics mode */

int graphics_adapter,graphics_mode;

detectgraph(&graphics_adapter,&graphics_mode);
if ((graphics_adapter==3)||(graphics_adapter==9)){
   if (graphics_adapter==9) graphics_mode=1;
   initgraph(&graphics_adapter,&graphics_mode,"");}

return;}
