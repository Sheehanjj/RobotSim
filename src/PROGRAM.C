/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    PROGRAM MODULE: This module includes all functions which are
                    used to create and edit robot programs.        */


/*-----------------------INCLUDE FILES-----------------------------*/

# include <stdio.h>
# include <graphics.h>
# include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS------------------------*/

/* Program Functions:                                                   */

void display_points(range point_range,range mark_range,int mark_flag3);
void display_program(range point_range,range mark_range,int mark_flag3);
int get_com(void);
int get_var(void);
int program(void);

/*-------------------------FUNCTIONS-------------------------------*/

void display_points(range point_range,range mark_range,int mark_flag3){

int i,j;
int temp;
int left,right,top,bottom;

char letter;

char header[16][2];

letter='A';

for (i=0;i<16;i++){
   header[i][0]=letter;
   header[i][1]='\0';
   letter=letter+1;}

hide_mouse_cursor();
setviewport(1,26,469,348,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
outtextxy(15,30,"LABEL");
for (i=point_range.left;i<point_range.right;i++)
   display_int(108+((i-point_range.left)*45),30,i+1);
if (mark_flag3==TRUE){
   left=10;
   right=460;
   top=48+15*(mark_range.top-point_range.top);
   bottom=60+15*(mark_range.bottom-point_range.top);
   if (top<bottom){
	 if (top<48) top=48;
	 if (bottom>345) bottom=345;
	 if (top<bottom){
	    setcolor(12);
	    rectangle(left,top,right,bottom);
	    setfillstyle(1,12);
	    floodfill(left+1,top+1,12);}}}
setcolor(14);
for (i=point_range.top;i<point_range.bottom;i++){
   outtextxy(15,50+((i-point_range.top)*15),point[i].label);
   for (j=point_range.left;j<point_range.right;j++){
       display_int(100+((j-point_range.left)*45),
              50+((i-point_range.top)*15),point[i].joint[j]);}}

show_mouse_cursor();

return;}

void display_program(range point_range,range mark_range,int mark_flag3){

int i,j;
int left,right,top,bottom;

char com_name[20][10];

char letter;

char header[26][2];

letter='A';

for (i=0;i<26;i++){
   header[i][0]=letter;
   header[i][1]='\0';
   letter=letter+1;}

strcpy(com_name[0],"MOVE");
strcpy(com_name[1],"MOVETO");
strcpy(com_name[2],"MOVEP");
strcpy(com_name[3],"GOTO");
strcpy(com_name[4],"JMPIN");
strcpy(com_name[5],"JMPVAR");
strcpy(com_name[6],"OUTSIG");
strcpy(com_name[7],"GOSUB");
strcpy(com_name[8],"RETURN");
strcpy(com_name[9],"WAITFOR");
strcpy(com_name[10],"ADD");
strcpy(com_name[11],"RESET");
strcpy(com_name[12],"WINDOW");
strcpy(com_name[13],"VIEW");
strcpy(com_name[14],"DELAY");
strcpy(com_name[15],"HRDHOME");
strcpy(com_name[16],"SETSOFT");
strcpy(com_name[17],"GOSOFT");
strcpy(com_name[18],"SET");
strcpy(com_name[19],"END");

hide_mouse_cursor();
setviewport(1,26,469,348,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
outtextxy(40,30,"COMMAND");
for (i=point_range.left;i<point_range.right;i++)
   display_int(108+((i-point_range.left)*45),30,i+1);
if (mark_flag3==TRUE){
   left=10;
   right=460;
   top=48+15*(mark_range.top-point_range.top);
   bottom=60+15*(mark_range.bottom-point_range.top);
   if (top<bottom){
	 if (top<48) top=48;
	 if (bottom>345) bottom=345;
	 if (top<bottom){
	    setcolor(12);
	    rectangle(left,top,right,bottom);
	    setfillstyle(1,12);
	    floodfill(left+1,top+1,12);}}}
setcolor(14);
for (i=point_range.top;i<point_range.bottom;i++){
   display_int(5,50+((i-point_range.top)*15),i+1);
   if (prog[i].com>=0)
      outtextxy(40,50+((i-point_range.top)*15),com_name[prog[i].com]);
   if ((prog[i].com==0)||(prog[i].com==1)){
   for (j=point_range.left;j<point_range.right;j++)
      display_int(100+((j-point_range.left)*45),
            50+((i-point_range.top)*15),prog[i].joint[j]);}
   if (prog[i].com==2){
      if ((prog[i].joint[0]>=0)&&(prog[i].joint[0]<point_num))
      outtextxy(100,50+((i-point_range.top)*15),
                point[prog[i].joint[0]].label);}
   if ((prog[i].com==3)||(prog[i].com==7)){
      if (prog[i].joint[0]>0)
	 display_int(100,50+((i-point_range.top)*15),prog[i].joint[0]);
	 else prog[i].joint[0]=0;}

   if ((prog[i].com>=12)&&(prog[i].com<=14)){
       display_int(100,50+((i-point_range.top)*15),prog[i].joint[0]);}

   if ((prog[i].com==4)||(prog[i].com==6)||(prog[i].com==9)){
	 if ((prog[i].joint[0]>0)&&(prog[i].joint[0]<9))
      display_int(100,50+((i-point_range.top)*15),prog[i].joint[0]);
	 else prog[i].joint[0]=0;}

   if ((prog[i].com==10)||(prog[i].com==12)||(prog[i].com==13)||
       (prog[i].com==18)){
      display_int(145,50+((i-point_range.top)*15),prog[i].joint[1]);}

   if (prog[i].com==4){
      if (prog[i].joint[2]>0)
	 display_int(190,50+((i-point_range.top)*15),prog[i].joint[2]);
	 else prog[i].joint[2]=0;}

   if ((prog[i].com==5)||(prog[i].com==12)||(prog[i].com==13)){
      display_int(190,50+((i-point_range.top)*15),prog[i].joint[2]);}

   if (prog[i].com==5){
      if (prog[i].joint[3]>0)
	 display_int(235,50+((i-point_range.top)*15),prog[i].joint[3]);
	 else prog[i].joint[3]=0;}

   if ((prog[i].com==4)||(prog[i].com==6)||(prog[i].com==9)){
      if (prog[i].joint[1]==0)
      outtextxy(145,50+((i-point_range.top)*15),"OFF");
      else
      outtextxy(145,50+((i-point_range.top)*15),"ON");}

   if ((prog[i].com==5)||(prog[i].com==10)||(prog[i].com==18))
      if ((prog[i].joint[0]>=0)&&(prog[i].joint[0]<26))
      outtextxy(100,50+((i-point_range.top)*15),header[prog[i].joint[0]]);

   if (prog[i].com==5){
      if (prog[i].joint[1]==0)
      outtextxy(145,50+((i-point_range.top)*15),"=");
      else
      if (prog[i].joint[1]==1)
      outtextxy(145,50+((i-point_range.top)*15),"<");
      else
      if (prog[i].joint[1]==2)
      outtextxy(145,50+((i-point_range.top)*15),">");}}

show_mouse_cursor();

return;}

int get_com(void){
                   /* allows the user to choose a command */
int i;
int com;

hide_mouse_cursor();

display_menu(0,7,15,com_range[0],com_menu,num_com_menus);

setcolor(12);

outtextxy(275,90,"<ESC>");

show_mouse_cursor();

com=get_choice(com_choice,num_com_choices,0,FALSE);

if (com==20) com=-1;

return com;}


int get_var(void){
                   /* allows the user to choose a variable */
int i;
int var;

hide_mouse_cursor();
setviewport(100,80,370,200,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(100,80,370,200);
setfillstyle(1,7);
floodfill(101,81,15);

setcolor(0);

outtextxy(110,90,"CHOOSE VARIABLE");

outtextxy(130,115,"A    F    K    P    U    Z");
outtextxy(130,130,"B    G    L    Q    V");
outtextxy(130,145,"C    H    M    R    W");
outtextxy(130,160,"D    I    N    S    X");
outtextxy(130,175,"E    J    O    T    Y");

setcolor(12);

outtextxy(310,90,"<ESC>");

setcolor(15);

show_mouse_cursor();

var=get_choice(var_choice,num_var_choices,0,FALSE);

if (var==26) var=-1;

hide_mouse_cursor();
setviewport(100,80,370,200,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();

return var;}


int program(void){

int i,j;

int x,y;
int choice_x=0;
int choice_y=0;
int label_pnt;
int num;
int num_pnt;
int num_tmp;

int prog_flag=TRUE;
int ch_flag=FALSE;
int point_flag=FALSE;
int choice_flag=FALSE;
int mark_flag1=FALSE;
int mark_flag2=FALSE;
int mark_flag3=FALSE;
int minus_flag=FALSE;
int copy_flag=FALSE;
int move_flag=FALSE;
int arrow_flag=FALSE;
int parms[20];

char *key_pnt;
char key;
char label_name[11];

char buf[3000];
char *buffer=NULL;

range choice_range[20][9];
range mark_range;
range point_range;

int inkey;

int color=prog_color;
int com;
int choice=1;

save_flag=FALSE;

mark_range.left=0;
mark_range.right=0;
mark_range.top=0;
mark_range.bottom=0;

for (i=0;i<20;i++)
   for (j=0;j<8;j++){
      choice_range[i][j].left=97+(j*45);
      choice_range[i][j].right=140+(j*45);
      choice_range[i][j].top=48+(i*15);
      choice_range[i][j].bottom=60+(i*15);}

for (i=0;i<20;i++){
      choice_range[i][8].left=10;
      choice_range[i][8].right=95;
      choice_range[i][8].top=48+(i*15);
      choice_range[i][8].bottom=60+(i*15);}

parms[0]=19;
parms[1]=19;
parms[2]=2;
parms[3]=2;
parms[4]=4;
parms[5]=5;
parms[6]=3;
parms[7]=2;
parms[8]=1;
parms[9]=3;
parms[10]=3;
parms[11]=1;
parms[12]=4;
parms[13]=4;
parms[14]=2;
parms[15]=1;
parms[16]=19;
parms[17]=1;
parms[18]=3;
parms[19]=1;

hide_mouse_cursor();
setviewport(1,26,469,348,1);
clearviewport();
setviewport(0,0,H,V,0);
display_menu(15,color,15,program_range[0],program_menu,num_program_menus);
show_mouse_cursor();

for (i=0;i<Max_Program_Lines;i++){
   prog[i].com=-1;
   for (j=0;j<Max_Joints;j++)
      prog[i].joint[j]=0;}

p_num=0;
point_num=0;
point_range.top=0;
point_range.left=0;
point_range.right=8;
point_range.bottom=0;
display_program(point_range,mark_range,mark_flag3);

input_program_commands:

x=mouse_x_position();
y=mouse_y_position();

inkey=0;

while ((x<470)&&(y>25)&&(inkey!=17408)){
   if (new_mouse_position()||arrow_flag){
      arrow_flag=FALSE;
      x=mouse_x_position();
      y=mouse_y_position();
	 if  (((mark_flag3==FALSE)||(copy_flag==TRUE)
       ||(move_flag==TRUE))&&(choice_flag==TRUE)){
       if (!((x>=choice_range[choice_y][choice_x].left)
       &&(x<=choice_range[choice_y][choice_x].right)
       &&(y>=choice_range[choice_y][choice_x].top)
       &&(y<=choice_range[choice_y][choice_x].bottom))){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;}}

      if (((mark_flag3==FALSE)||(copy_flag==TRUE)||(move_flag==TRUE))
      &&(choice_flag==FALSE)){
      for (i=0;i<point_range.bottom-point_range.top;i++)
         for (j=0;j<9;j++)
          if ((x>=choice_range[i][j].left)
             &&(x<=choice_range[i][j].right)
             &&(y>=choice_range[i][j].top)
             &&(y<=choice_range[i][j].bottom)
	     &&(point_flag||(j==8)||(prog_flag
	     &&((j+1)<parms[prog[i+point_range.top].com])))
	     &&(choice_flag==FALSE)&&((mark_flag3==FALSE)
	     ||(copy_flag==TRUE)||(move_flag==TRUE))){
             buffer=buf;
             hide_mouse_cursor();
             getimage(choice_range[i][j].left,
                   choice_range[i][j].top,
                   choice_range[i][j].right,
                   choice_range[i][j].bottom,buffer);
              putimage(choice_range[i][j].left,
                   choice_range[i][j].top,
                   buffer,NOT_PUT);
             show_mouse_cursor();
             choice_flag=TRUE;
             choice_x=j;
             choice_y=i;}}}

       if ((prog_flag==TRUE)&&(choice_flag==TRUE)&&(choice_x==8)&&
          (mark_flag1==FALSE)&&(mark_flag2==FALSE)&&(mark_flag3==FALSE)
          &&(mouse_left_button()||(inkey==7181))){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;
          com=get_com();
          if (com!=-1) prog[choice_y+point_range.top].com=com;
		for (j=0;j<Max_Joints;j++)
		   prog[choice_y+point_range.top].joint[j]=0;
		display_program(point_range,mark_range,mark_flag3);}

       if ((mouse_left_button()||(inkey==7181))
       &&(mark_flag1==FALSE)&&(mark_flag2==FALSE)
       &&((point_flag==TRUE)||((prog_flag==TRUE)&&(choice_x<8)
       &&(prog[choice_y+point_range.top].com>=0)
       &&(prog[choice_y+point_range.top].com<2))
       ||((prog[choice_y+point_range.top].com==3)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==4)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==4)&&(choice_x==2))
       ||((prog[choice_y+point_range.top].com==5)&&(choice_x==2))
       ||((prog[choice_y+point_range.top].com==5)&&(choice_x==3))
       ||((prog[choice_y+point_range.top].com==6)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==7)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==9)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==10)&&(choice_x==1))
       ||((prog[choice_y+point_range.top].com==12)&&(choice_x<3))
       ||((prog[choice_y+point_range.top].com==13)&&(choice_x<3))
       ||((prog[choice_y+point_range.top].com==14)&&(choice_x==0))
       ||((prog[choice_y+point_range.top].com==18)&&(choice_x==1)))
       &&(copy_flag==FALSE)&&(move_flag==FALSE)){

          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;
          hide_mouse_cursor();
          setviewport(140,100,350,150,1);
          clearviewport();
          setviewport(0,0,H,V,0);
          setcolor(9);
          rectangle(140,100,350,150);
          setfillstyle(1,14);
          floodfill(141,101,9);
          setcolor(0);
          if (choice_x==8)
          outtextxy(150,110,"ENTER POINT NAME:");
          else
          if ((prog[point_range.top+choice_y].com==3)
          ||((prog[point_range.top+choice_y].com==4)&&(choice_x==2))
          ||((prog[point_range.top+choice_y].com==5)&&(choice_x==3))
          ||(prog[point_range.top+choice_y].com==7))
             outtextxy(150,110,"ENTER LINE NUMBER:");
          else
          if (((prog[point_range.top+choice_y].com==4)
		||(prog[point_range.top+choice_y].com== 9))
          &&(choice_x==0))
		   outtextxy(150,110,"ENTER INPUT #:");
          else
          if (prog[point_range.top+choice_y].com==6)
		outtextxy(150,110,"ENTER OUTPUT #:");
          else
          if (((prog[point_range.top+choice_y].com==12)
          ||(prog[point_range.top+choice_y].com==13))&&(choice_x==0))
             outtextxy(150,110,"ENTER X VALUE");
          else
          if (((prog[point_range.top+choice_y].com==12)
          ||(prog[point_range.top+choice_y].com==13))&&(choice_x==1))
             outtextxy(150,110,"ENTER Y VALUE");
          else
          if (((prog[point_range.top+choice_y].com==12)
          ||(prog[point_range.top+choice_y].com==13))&&(choice_x==2))
             outtextxy(150,110,"ENTER Z VALUE");
          else
          if (prog[point_range.top+choice_y].com==14)
		outtextxy(150,110,"ENTER DELAY TIME:");
          else
             outtextxy(150,110,"ENTER VALUE:");
          setcolor(4);
          outtextxy(300,110,"<ESC>");
          setcolor(0);
          show_mouse_cursor();
          if (choice_x==8){
          strcpy(label_name,point[point_range.top+choice_y].label);
          label_pnt=strlen(label_name);
          for (i=label_pnt+1;i<11;i++)
             label_name[i]='\0';}
          else{
           if (point_flag==TRUE)
              num=point[point_range.top+choice_y]
                .joint[point_range.left+choice_x];
           if (prog_flag==TRUE)
              num=prog[point_range.top+choice_y]
                 .joint[point_range.left+choice_x];
           num_tmp=num;
           if (num<0) minus_flag=TRUE;
           else minus_flag=FALSE;
           num_pnt=0;
           for (i=1;i<6;i++){
              num=num/10;
              if ((num<1)&&(num>-1)&&(num_pnt==0)) num_pnt=i;}
           num=num_tmp;}
		if (num==0) num_pnt--;
		ch_flag=FALSE;
          inkey=0;
          while ((inkey!=7181)&&(inkey!=283)){
          hide_mouse_cursor();
          if (choice_x==8)
             outtextxy(150,130,label_name);
		else{
		   if (!((num==0)&&(num_pnt==0))) display_int(150,130,num);
		   if ((minus_flag)&&(num_pnt==0)) outtextxy(150,130,"-");}
		show_mouse_cursor();
          while ((bioskey(1)==0)&&(!new_mouse_position())
		 &&(inkey!=283))
	  if ((mouse_left_button()||mouse_right_button())
              &&(ch_flag==TRUE)){
          hide_mouse_cursor();
          putimage(295,105,buffer,COPY_PUT);
          show_mouse_cursor();
	  inkey=283;
	  while (mouse_left_button()||mouse_right_button());}
	  if ((bioskey(1)!=0)&&(inkey!=283)){
          while (bioskey(1)) inkey=bioskey(0);
          key=inkey;
          setcolor(14);
          hide_mouse_cursor();
          if (choice_x==8) outtextxy(150,130,label_name);
		else{
		   if (!((num==0)&&(num_pnt==0))) display_int(150,130,num);
		   if ((minus_flag)&&(num_pnt==0)) outtextxy(150,130,"-");}
		show_mouse_cursor();
          setcolor(0);
          if (inkey==3592){
          if ((choice_x==8)&&(label_pnt>0)){
             label_name[label_pnt-1]='\0';
             label_pnt--;}
          else if(num_pnt>0){
             num=num/10;
             if ((num<1)&&(num>-1)) num=0;
		   num_pnt--;}
		else if (minus_flag) minus_flag=FALSE;}
		if (((key>='A')&&(key<='z'))||((key>='0')&&(key<='9'))
		  ||((key=='-')&&(num_pnt==0))){
		if ((choice_x==8)&&(label_pnt<5)&&(key!='-')){
             label_name[label_pnt]=inkey;
             label_pnt++;}
          if ((choice_x<8)&&(((key>='0')&&(key<='9'))
             ||(key=='-'))){
		   if ((key=='-')&&(num_pnt==0)){
                minus_flag=1-minus_flag;
                num=num*-1;
                key=0;}
             else
                if (num_pnt<4){
                key=key-48;
                if (minus_flag==FALSE) num=num*10+key;
                else num=num*10-key;
                num_pnt++;}}}}
            else{
          x=mouse_x_position();
          y=mouse_y_position();
          if ((x>=295)&&(x<=345)&&(y>=105)&&(y<=120)){
              if (ch_flag==FALSE){
                buffer=buf;
                hide_mouse_cursor();
                getimage(295,105,345,120,buffer);
                putimage(295,105,buffer,NOT_PUT);
                show_mouse_cursor();
                ch_flag=TRUE;}}
          else{
              if ((ch_flag==TRUE)&&(inkey!=283)){
                hide_mouse_cursor();
                putimage(295,105,buffer,COPY_PUT);
                show_mouse_cursor();
                ch_flag=FALSE;}}}}

       if (inkey==7181){
           if (point_flag==TRUE){
           if (choice_x==8){
		   for (i=0;i<Max_Label_Char;i++)
                point[choice_y+point_range.top].label[i]='\0';
             strcpy(point[choice_y+point_range.top].label,label_name);}
           else point[point_range.top+choice_y]
                .joint[point_range.left+choice_x]=num;}
            if (prog_flag==TRUE){
            prog[choice_y+point_range.top].joint[point_range.left
                 +choice_x]=num;}}
       if (point_flag==TRUE)
          display_points(point_range,mark_range,mark_flag3);
       if (prog_flag==TRUE)
          display_program(point_range,mark_range,mark_flag3);
       inkey=0;}

      if ((mouse_left_button()||(inkey==7181))
       &&(mark_flag1==FALSE)&&(mark_flag2==FALSE)
       &&(prog_flag==TRUE)&&(choice_x==0)&&(point_num>0)
       &&(prog[choice_y+point_range.top].com==2)
       &&(copy_flag==FALSE)&&(move_flag==FALSE)){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;
          j=0;
          get_more_labels:

          hide_mouse_cursor();
          setviewport(100,50,375,220,1);
          clearviewport();
          setviewport(0,0,H,V,0);
          setcolor(15);
          rectangle(100,50,375,220);
          setfillstyle(1,7);
          floodfill(101,51,15);
          setcolor(0);
          outtextxy(115,60,"CHOOSE POINT NAME: ");
          i=0;
		while ((i<16)&&(i+j*16<point_num)){
		   if (i<8)
			 outtextxy(115,80+i*15,point[i+j*16].label);
		   else
			 outtextxy(250,80+(i-8)*15,point[i+j*16].label);
		   i++;}
          setcolor(12);
		if (point_num>j){
		   outtextxy(115,205,"<MORE CHOICES>       <ESC>");
		   i=17;}
		else outtextxy(115,205,"                     <ESC>");
		show_mouse_cursor();
		choice=get_choice(directory_choice,i+1,1,FALSE);
		if (((choice==-2)||(choice==17))&&(point_num>i+j*16)){
		   j++;
		   goto get_more_labels;}
		if (((choice==-2)||(choice==17))&&(point_num<=i+j*16))
		   choice=get_choice(directory_choice,i,0,FALSE);
          if ((choice>0)&&(choice<17))
		   prog[choice_y+point_range.top].joint[0]=choice+(j*16)-1;
          hide_mouse_cursor();
          setviewport(100,50,375,220,1);
          clearviewport();
          setviewport(0,0,H,V,0);
          show_mouse_cursor();
          display_program(point_range,mark_range,mark_flag3);}

      if ((mouse_left_button()||(inkey==7181))
       &&(mark_flag1==FALSE)&&(mark_flag2==FALSE)
       &&(prog_flag==TRUE)&&(choice_x==1)&&(choice_flag==TRUE)
       &&((prog[choice_y+point_range.top].com==4)
         ||(prog[choice_y+point_range.top].com==6)
         ||(prog[choice_y+point_range.top].com==9))
       &&(copy_flag==FALSE)&&(move_flag==FALSE)){

          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;

          if (prog[choice_y+point_range.top].joint[1]==0)
          prog[choice_y+point_range.top].joint[1]=1;
          else
          prog[choice_y+point_range.top].joint[1]=0;
          display_program(point_range,mark_range,mark_flag3);}

      if ((mouse_left_button()||(inkey==7181))
       &&(mark_flag1==FALSE)&&(mark_flag2==FALSE)
       &&(prog_flag==TRUE)&&(choice_x==1)&&(choice_flag==TRUE)
       &&(prog[choice_y+point_range.top].com==5)
       &&(copy_flag==FALSE)&&(move_flag==FALSE)){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;
          if (prog[choice_y+point_range.top].joint[1]==0)
          prog[choice_y+point_range.top].joint[1]=1;
          else
          if (prog[choice_y+point_range.top].joint[1]==1)
          prog[choice_y+point_range.top].joint[1]=2;
          else
          if (prog[choice_y+point_range.top].joint[1]==2)
          prog[choice_y+point_range.top].joint[1]=0;
          display_program(point_range,mark_range,mark_flag3);}

      if ((mouse_left_button()||(inkey==7181))
       &&(mark_flag1==FALSE)&&(mark_flag2==FALSE)
       &&(prog_flag==TRUE)&&(choice_x==0)&&(choice_flag==TRUE)
       &&((prog[choice_y+point_range.top].com==5)
         ||(prog[choice_y+point_range.top].com==10)
         ||(prog[choice_y+point_range.top].com==18))
       &&(copy_flag==FALSE)&&(move_flag==FALSE)){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();
          choice_flag=FALSE;
          prog[choice_y+point_range.top].joint[0]=get_var();
          display_program(point_range,mark_range,mark_flag3);}

      if (mouse_left_button()&&(mark_flag1==TRUE)){
        mark_range.top=choice_y+point_range.top;
        mark_flag1=FALSE;
        mark_flag2=TRUE;
        while (mouse_left_button());}

      if (mouse_left_button()&&(mark_flag2==TRUE)){
        if (choice_y+point_range.top>=mark_range.top)
           mark_range.bottom=choice_y+point_range.top;
        else{
            mark_range.bottom=mark_range.top;
            mark_range.top=choice_y+point_range.top;}
        mark_flag2=FALSE;
        mark_flag3=TRUE;
        if (choice_flag==TRUE){
           hide_mouse_cursor();
           putimage(choice_range[choice_y][choice_x].left,
                 choice_range[choice_y][choice_x].top,
                 buffer,COPY_PUT);
           show_mouse_cursor();
           choice_flag=FALSE;}
        if (point_flag==TRUE)
           display_points(point_range,mark_range,mark_flag3);
        if (prog_flag==TRUE)
           display_program(point_range,mark_range,mark_flag3);}

    if (mouse_left_button()&&(copy_flag==TRUE)&&(point_flag==TRUE)
    &&(!((choice_y+point_range.top>=mark_range.top)
    &&(choice_y+point_range.top<=mark_range.bottom)))
    &&((point_num+mark_range.bottom-mark_range.top+1)<Max_Points)){
       if (choice_flag==TRUE){
        hide_mouse_cursor();
        putimage(choice_range[choice_y][choice_x].left,
           choice_range[choice_y][choice_x].top,
           buffer,COPY_PUT);
        show_mouse_cursor();
        choice_flag=FALSE;}
       point_num=point_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=point_num;i>=choice_y+point_range.top;i--){
        strcpy(point[i].label,point[i-mark_range.bottom
                           +mark_range.top-1].label);
        for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=point[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=choice_y+point_range.top;i<=choice_y+point_range.top
        +mark_range.bottom-mark_range.top;i++){
         if (mark_range.top>=choice_y){
		  for (j=0;j<Max_Label_Char;j++)
            point[i].label[j]=point[i-choice_y-point_range.top
                     +mark_range.bottom+1].label[j];
            for (j=0;j<Max_Joints;j++)
            point[i].joint[j]=point[i-choice_y-point_range.top
                     +mark_range.bottom+1].joint[j];}
          else{
		  for (j=0;j<Max_Label_Char;j++)
            point[i].label[j]=point[i-choice_y-point_range.top
                     +mark_range.top].label[j];
            for (j=0;j<Max_Joints;j++)
            point[i].joint[j]=point[i-choice_y-point_range.top
                     +mark_range.top].joint[j];}}

       mark_flag3=FALSE;
       copy_flag=FALSE;
       point_range.bottom=point_range.bottom+mark_range.bottom
                 -mark_range.top+1;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_points(point_range,mark_range,mark_flag3);}

    if (mouse_left_button()&&(copy_flag==TRUE)&&(prog_flag==TRUE)
    &&(!((choice_y+point_range.top>=mark_range.top)
    &&(choice_y+point_range.top<=mark_range.bottom)))
    &&((point_num+mark_range.bottom-mark_range.top+1)<Max_Program_Lines)){
       if (choice_flag==TRUE){
        hide_mouse_cursor();
        putimage(choice_range[choice_y][choice_x].left,
           choice_range[choice_y][choice_x].top,
           buffer,COPY_PUT);
        show_mouse_cursor();
        choice_flag=FALSE;}
       p_num=p_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=p_num;i>=choice_y+point_range.top;i--){
        prog[i].com=prog[i-mark_range.bottom+mark_range.top-1].com;
        for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=prog[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=choice_y+point_range.top;i<=choice_y+point_range.top
        +mark_range.bottom-mark_range.top;i++){
         if (mark_range.top>=choice_y){
            prog[i].com=prog[i-choice_y-point_range.top
                +mark_range.bottom+1].com;
            for (j=0;j<Max_Joints;j++)
            prog[i].joint[j]=prog[i-choice_y-point_range.top
                     +mark_range.bottom+1].joint[j];}
          else{
            prog[i].com=prog[i-choice_y-point_range.top
                     +mark_range.top].com;
            for (j=0;j<Max_Joints;j++)
            prog[i].joint[j]=prog[i-choice_y-point_range.top
                     +mark_range.top].joint[j];}}

       mark_flag3=FALSE;
       copy_flag=FALSE;
       point_range.bottom=point_range.bottom+mark_range.bottom
                 -mark_range.top+1;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_program(point_range,mark_range,mark_flag3);}

    if (mouse_left_button()&&(move_flag==TRUE)&&(point_flag==TRUE)
    &&(!((choice_y+point_range.top>=mark_range.top)
    &&(choice_y+point_range.top<=mark_range.bottom)))
    &&((point_num+mark_range.bottom-mark_range.top+1)<Max_Points)){
       if (choice_flag==TRUE){
        hide_mouse_cursor();
        putimage(choice_range[choice_y][choice_x].left,
           choice_range[choice_y][choice_x].top,
           buffer,COPY_PUT);
        show_mouse_cursor();
        choice_flag=FALSE;}
       point_num=point_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=point_num;i>=choice_y+point_range.top;i--){
        strcpy(point[i].label,point[i-mark_range.bottom
                           +mark_range.top-1].label);
        for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=point[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=choice_y+point_range.top;i<=choice_y+point_range.top
        +mark_range.bottom-mark_range.top;i++){
         if (mark_range.top>=choice_y){
		  for (j=0;j<Max_Label_Char;j++)
            point[i].label[j]=point[i-choice_y-point_range.top
                     +mark_range.bottom+1].label[j];
            for (j=0;j<Max_Joints;j++)
            point[i].joint[j]=point[i-choice_y-point_range.top
                     +mark_range.bottom+1].joint[j];}
          else{
		  for (j=0;j<Max_Label_Char;j++)
            point[i].label[j]=point[i-choice_y-point_range.top
                     +mark_range.top].label[j];
            for (j=0;j<Max_Joints;j++)
            point[i].joint[j]=point[i-choice_y-point_range.top
                     +mark_range.top].joint[j];}}

       if (mark_range.top>=choice_y){

       for (i=mark_range.bottom+point_range.top+1;i<point_num;i++){
       strcpy(point[i].label,
           point[mark_range.bottom+i-mark_range.top+1].label);
       for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=
           point[mark_range.bottom+i-mark_range.top+1].joint[j];}}

       else{

       for (i=mark_range.top+point_range.top;i<point_num;i++){
       strcpy(point[i].label,
           point[mark_range.bottom+1+i-mark_range.top].label);
       for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=
           point[mark_range.bottom+1+i-mark_range.top].joint[j];}}

       mark_flag3=FALSE;
       move_flag=FALSE;
       point_num=point_num+mark_range.top-mark_range.bottom-1;
       save_flag=TRUE;
       point_range.bottom=point_range.bottom+mark_range.top
                -mark_range.bottom-1;
       if (point_range.bottom-point_range.top<20)
       point_range.bottom=point_range.top+20;
       if (point_range.bottom>point_num) point_range.bottom=point_num;
       display_points(point_range,mark_range,mark_flag3);}

    if (mouse_left_button()&&(move_flag==TRUE)&&(prog_flag==TRUE)
    &&(!((choice_y+point_range.top>=mark_range.top)
    &&(choice_y+point_range.top<=mark_range.bottom)))
    &&((p_num+mark_range.bottom-mark_range.top+1)<Max_Program_Lines)){
       if (choice_flag==TRUE){
        hide_mouse_cursor();
        putimage(choice_range[choice_y][choice_x].left,
           choice_range[choice_y][choice_x].top,
           buffer,COPY_PUT);
        show_mouse_cursor();
        choice_flag=FALSE;}
       p_num=p_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=p_num;i>=choice_y+point_range.top;i--){
        prog[i].com=prog[i-mark_range.bottom+mark_range.top-1].com;
        for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=prog[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=choice_y+point_range.top;i<=choice_y+point_range.top
        +mark_range.bottom-mark_range.top;i++){
         if (mark_range.top>=choice_y){
            prog[i].com=prog[i-choice_y-point_range.top
                 +mark_range.bottom+1].com;
            for (j=0;j<Max_Joints;j++)
            prog[i].joint[j]=prog[i-choice_y-point_range.top
                     +mark_range.bottom+1].joint[j];}
          else{
            prog[i].com=prog[i-choice_y-point_range.top
                    +mark_range.top].com;
            for (j=0;j<Max_Joints;j++)
            prog[i].joint[j]=prog[i-choice_y-point_range.top
                     +mark_range.top].joint[j];}}
       if (mark_range.top>=choice_y){

       for (i=mark_range.bottom+point_range.top+1;i<p_num;i++){
       prog[i].com=prog[mark_range.bottom+1-mark_range.top+1].com;
       for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=
           prog[mark_range.bottom+i-mark_range.top+1].joint[j];}}

       else{

       for (i=mark_range.top+point_range.top;i<p_num;i++){
       prog[i].com=prog[mark_range.bottom+1+i-mark_range.top].com;
       for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=
           prog[mark_range.bottom+1+i-mark_range.top].joint[j];}}

       mark_flag3=FALSE;
       move_flag=FALSE;
       p_num=p_num+mark_range.top-mark_range.bottom-1;
       save_flag=TRUE;
       point_range.bottom=point_range.bottom+mark_range.top
                -mark_range.bottom-1;
       if (point_range.bottom-point_range.top<20)
       point_range.bottom=point_range.top+20;
	  if (point_range.bottom>p_num) point_range.bottom=p_num;
       display_program(point_range,mark_range,mark_flag3);}

   if (bioskey(1)!=0) while (bioskey(1)) inkey=bioskey(0);
   else inkey=0;
   if (inkey==283)
      if (exit_check()){
          if (choice_flag==TRUE){
          hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
          show_mouse_cursor();}
         return -1;}
      else{
      if (point_flag==TRUE)
           display_points(point_range,mark_range,mark_flag3);
      if (prog_flag==TRUE)
           display_program(point_range,mark_range,mark_flag3);}

  if ((choice_flag==TRUE)&&((inkey==19712)||(inkey==19200)||
			    (inkey==20480)||(inkey==18432))){
	  hide_mouse_cursor();
          putimage(choice_range[choice_y][choice_x].left,
                choice_range[choice_y][choice_x].top,
                buffer,COPY_PUT);
	  show_mouse_cursor();
	  arrow_flag=TRUE;
	  choice_flag=FALSE;}

  if (inkey==19712)
	 if (point_range.right<18){
       point_range.left++;
       point_range.right++;
       if (point_flag==TRUE)
          display_points(point_range,mark_range,mark_flag3);
       if (prog_flag==TRUE)
          display_program(point_range,mark_range,mark_flag3);}

   if (inkey==19200)
      if (point_range.left>0){
       point_range.left--;
       point_range.right--;
       if (point_flag==TRUE)
          display_points(point_range,mark_range,mark_flag3);
       if (prog_flag==TRUE)
          display_program(point_range,mark_range,mark_flag3);}

   if  (inkey==20480)
       if (((point_flag==TRUE)&&(point_range.bottom<point_num))
       ||((prog_flag==TRUE)&&(point_range.bottom<p_num))){
       point_range.top++;
       point_range.bottom++;
       if (point_flag==TRUE)
          display_points(point_range,mark_range,mark_flag3);
       if (prog_flag==TRUE)
          display_program(point_range,mark_range,mark_flag3);}

   if  (inkey==18432)
       if (point_range.top>0){
          if (point_range.bottom==point_range.top+20)
             point_range.bottom--;
          point_range.top--;
          if (point_flag==TRUE)
             display_points(point_range,mark_range,mark_flag3);
          if (prog_flag==TRUE)
             display_program(point_range,mark_range,mark_flag3);}}

choice=get_choice(program_choice,num_program_choices,choice,TRUE);

if ((choice>=0)&&(choice<3)){
   if (save_flag){
      enter_file_name("*.PRG");
      write_file_data(3);
      save_flag=FALSE;}
   return choice;}

if (choice==3){
    display_options();
    if (color!=prog_color){
       color=prog_color;
       display_menu(15,color,15,program_range[0],
          program_menu,num_program_menus);}
    if (point_flag==TRUE)
     display_points(point_range,mark_range,mark_flag3);
    if (prog_flag==TRUE)
     display_program(point_range,mark_range,mark_flag3);}

if (choice==4){

    display_help(3);
    if (point_flag==TRUE)
       display_points(point_range,mark_range,mark_flag3);
    if (prog_flag==TRUE)
       display_program(point_range,mark_range,mark_flag3);}

if (choice==5){
   if (save_flag){
      enter_file_name("*.PRG");
      write_file_data(3);
      save_flag=FALSE;}
   display_directory("*.PRG");
   if (filename[0]!='\0'){
      read_file_data(3,0);
      save_flag=FALSE;
      point_range.top=0;
      point_range.left=0;
      point_range.right=8;
      if (prog_flag==TRUE)
      if (p_num<20)
         point_range.bottom=p_num; else point_range.bottom=20;
      if (point_flag==TRUE)
      if (point_num<20)
         point_range.bottom=point_num; else point_range.bottom=20;}
   if (prog_flag==TRUE)
      display_program(point_range,mark_range,mark_flag3);
   if (point_flag==TRUE)
      display_points(point_range,mark_range,mark_flag3);}

if (choice==6){
   enter_file_name("*.PRG");
   write_file_data(3);
   save_flag=FALSE;
   if (prog_flag==TRUE)
      display_program(point_range,mark_range,mark_flag3);
   if (point_flag==TRUE)
      display_points(point_range,mark_range,mark_flag3);}

if (choice==7){
   if (prog_flag==TRUE){
      hide_mouse_cursor();
      setcolor(color);
      outtextxy(485,105,"EDIT PROGRAM");
      setcolor(15);
      outtextxy(485,105,"EDIT POINTS");
      show_mouse_cursor();
      prog_flag=FALSE;
      point_flag=TRUE;
      point_range.top=0;
      point_range.left=0;
      point_range.right=8;
      if (point_num<20)
      point_range.bottom=point_num; else point_range.bottom=20;
      display_points(point_range,mark_range,mark_flag3);}

   else{
      hide_mouse_cursor();
      setcolor(color);
      outtextxy(485,105,"EDIT POINTS");
      setcolor(15);
      outtextxy(485,105,"EDIT PROGRAM");
      show_mouse_cursor();
      prog_flag=TRUE;
      point_flag=FALSE;
      point_range.top=0;
      point_range.left=0;
      point_range.right=8;
      if (p_num<20)
      point_range.bottom=p_num; else point_range.bottom=20;
      display_program(point_range,mark_range,mark_flag3);}}

if (choice==8){
   if (save_flag){
      enter_file_name("*.PRG");
      write_file_data(3);
      save_flag=FALSE;}
   point_num=0;
   p_num=0;
   point_range.top=0;
   if (point_flag==TRUE){
      point_range.bottom=0;
      display_points(point_range,mark_range,mark_flag3);}
   if (prog_flag==TRUE){
      for (i=0;i<Max_Program_Lines;i++){
         prog[i].com=-1;
         for (j=0;j<Max_Joints;j++) prog[i].joint[j]=0;}
      point_range.bottom=0;
      display_program(point_range,mark_range,mark_flag3);}}

if ((choice==9)&&(point_num<Max_Points)&&(point_flag==TRUE)){
	  for (i=0;i<Max_Label_Char;i++)
       point[point_num].label[i]='\0';
       for (i=0;i<Max_Joints;i++)
       point[point_num].joint[i]=0;
	  point_num++;
	  point_range.bottom++;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_points(point_range,mark_range,mark_flag3);}

if ((choice==9)&&(p_num<Max_Program_Lines-1)&&(prog_flag==TRUE)){
	  prog[p_num].com=-1;
	  p_num++;
       save_flag=TRUE;
       prog[p_num].com=-1;
       for (j=0;j<Max_Joints;j++)
       prog[p_num].joint[j]=0;
       point_range.bottom++;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_program(point_range,mark_range,mark_flag3);}

if (choice==10){
       if (mark_flag1==FALSE) mark_flag1=TRUE;
       if (mark_flag2==TRUE){
          mark_flag1=FALSE;
          mark_flag2=FALSE;}
       if (mark_flag3==TRUE){
          mark_flag1=FALSE;
          mark_flag2=FALSE;
          mark_flag3=FALSE;
          if (point_flag==TRUE)
          display_points(point_range,mark_range,mark_flag3);
          if (prog_flag==TRUE)
          display_program(point_range,mark_range,mark_flag3);}}

if ((choice==11)&&(mark_flag3==TRUE))
      copy_flag=TRUE;

if ((choice==12)&&(mark_flag3==TRUE))
      move_flag=TRUE;

if ((choice==13)&&(point_flag==TRUE)&&(mark_flag3==TRUE)
    &&((point_num+mark_range.bottom-mark_range.top+1)<Max_Points)){
       point_num=point_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=point_num;i>mark_range.top;i--){
        strcpy(point[i].label,point[i-mark_range.bottom
                           +mark_range.top-1].label);
        for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=point[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=mark_range.top;i<=mark_range.bottom;i++){
	    for (j=0;j<Max_Label_Char;j++)
            point[i].label[j]='\0';
         for (j=0;j<Max_Joints;j++)
            point[i].joint[j]=0;}
       mark_flag3=FALSE;
       point_range.bottom=point_range.bottom+mark_range.bottom
                 -mark_range.top+1;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_points(point_range,mark_range,mark_flag3);}

if ((choice==13)&&(prog_flag==TRUE)&&(mark_flag3==TRUE)
    &&((p_num+mark_range.bottom-mark_range.top+1)<Max_Program_Lines)){
       p_num=p_num+mark_range.bottom-mark_range.top+1;
       save_flag=TRUE;
       for (i=p_num;i>mark_range.top;i--){
        prog[i].com=prog[i-mark_range.bottom+mark_range.top-1].com;
        if ((prog[i].com==3)||(prog[i].com==6))
           if (prog[i].joint[0]>mark_range.top)
              prog[i].joint[0]=prog[i].joint[0]
                +p_num+mark_range.bottom-mark_range.top+1;
        if (prog[i].com==4)
           if (prog[i].joint[2]>mark_range.top)
           prog[i].joint[2]=prog[i].joint[2]
             +p_num+mark_range.bottom-mark_range.top+1;
        if (prog[i].com==5)
           if (prog[i].joint[3]>mark_range.top)
           prog[i].joint[3]=prog[i].joint[3]
             +p_num+mark_range.bottom-mark_range.top+1;
        for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=prog[i-mark_range.bottom
                          +mark_range.top-1].joint[j];}
       for (i=mark_range.top;i<=mark_range.bottom;i++){
         prog[i].com=-1;
         for (j=0;j<Max_Joints;j++)
            prog[i].joint[j]=0;}
       mark_flag3=FALSE;
       point_range.bottom=point_range.bottom+mark_range.bottom
                 -mark_range.top+1;
       if (point_range.bottom-point_range.top>20)
       point_range.bottom=point_range.top+20;
       display_program(point_range,mark_range,mark_flag3);}

  if ((choice==14)&&(point_flag==TRUE)&&(mark_flag3==TRUE)){
	 for (i=mark_range.top;i<point_num;i++){
       strcpy(point[i].label,
           point[mark_range.bottom+1+i-mark_range.top].label);
       for (j=0;j<Max_Joints;j++)
           point[i].joint[j]=
           point[mark_range.bottom+1+i-mark_range.top].joint[j];}
      point_num=point_num+mark_range.top-mark_range.bottom-1;
      save_flag=TRUE;
	 if (point_range.top>point_num) point_range.top=point_num-20;
	 if (point_range.top<0) point_range.top=0;
      point_range.bottom=point_range.bottom+mark_range.top
                -mark_range.bottom-1;
      if (point_range.bottom-point_range.top<20)
      point_range.bottom=point_range.top+20;
      if (point_range.bottom>point_num) point_range.bottom=point_num;
      mark_flag3=FALSE;
      display_points(point_range,mark_range,mark_flag3);}

  if ((choice==14)&&(prog_flag==TRUE)&&(mark_flag3==TRUE)){
	 for (i=mark_range.top;i<p_num;i++){
       prog[i].com=prog[mark_range.bottom+1+i-mark_range.top].com;
       if ((prog[i].com==3)||(prog[i].com==6))
           if (prog[i].joint[0]>mark_range.top+point_range.top)
           prog[i].joint[0]=prog[i].joint[0]
             +p_num+mark_range.bottom-mark_range.top+1;
        if (prog[i].com==4)
           if (prog[i].joint[2]>mark_range.top+point_range.top)
           prog[i].joint[2]=prog[i].joint[2]
             +p_num+mark_range.bottom-mark_range.top+1;
        if (prog[i].com==5)
           if (prog[i].joint[3]>mark_range.top+point_range.top)
           prog[i].joint[3]=prog[i].joint[3]
             +p_num+mark_range.bottom-mark_range.top+1;
       for (j=0;j<Max_Joints;j++)
           prog[i].joint[j]=
           prog[mark_range.bottom+1+i-mark_range.top].joint[j];}
      p_num=p_num+mark_range.top-mark_range.bottom-1;
      save_flag=TRUE;
	 if (point_range.top>p_num) point_range.top=p_num-20;
	 if (point_range.top<0) point_range.top=0;
	 point_range.bottom=point_range.bottom+mark_range.top
                -mark_range.bottom-1;
      if (point_range.bottom-point_range.top<20)
      point_range.bottom=point_range.top+20;
	 if (point_range.bottom>p_num) point_range.bottom=p_num;
      mark_flag3=FALSE;
      display_program(point_range,mark_range,mark_flag3);}

if ((choice==15)&&(point_range.top>0)){
      if (point_range.top-20<0)
         point_range.top=0;
      else
         point_range.top=point_range.top-20;
      point_range.bottom=point_range.top+20;
	 if (point_flag==TRUE)
         display_points(point_range,mark_range,mark_flag3);
      if (prog_flag==TRUE)
         display_program(point_range,mark_range,mark_flag3);}

if ((choice==16)&&(point_flag==TRUE)&&(point_range.bottom<point_num)){
      if (point_num<point_range.bottom+20) point_range.bottom=point_num;
      else point_range.bottom=point_range.bottom+20;
      point_range.top=point_range.top+20;
	 display_points(point_range,mark_range,mark_flag3);}

if ((choice==16)&&(prog_flag==TRUE)&&(point_range.bottom<p_num)){
      if (p_num<point_range.bottom+20) point_range.bottom=p_num;
      else point_range.bottom=point_range.bottom+20;
      point_range.top=point_range.top+20;
	 display_program(point_range,mark_range,mark_flag3);}

if ((choice==17)&&(point_range.left!=0)){
   point_range.left=0;
   point_range.right=8;
   if (point_flag==TRUE)
      display_points(point_range,mark_range,mark_flag3);
   if (prog_flag==TRUE)
      display_program(point_range,mark_range,mark_flag3);}

if ((choice==18)&&(point_range.right!=16)){
   point_range.left=8;
   point_range.right=16;
   if (point_flag==TRUE)
      display_points(point_range,mark_range,mark_flag3);
   if (prog_flag==TRUE)
      display_program(point_range,mark_range,mark_flag3);}

if (choice==19) if (exit_check()) return -1;

goto input_program_commands;}