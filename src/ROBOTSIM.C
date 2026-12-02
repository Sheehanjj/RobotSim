/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    MAIN MODULE:  This module includes the main routine, all global
                  declarations and all menu related functions.     */

/*-----------------------INCLUDE FILES-----------------------------*/

#include <dos.h>
#include <dir.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <graphics.h>

/*---------------------CONSTANT DECLARATIONS-----------------------*/

#define Max_Joints 18
#define Max_Links 25
#define Max_Vertices 500
#define Max_Edges 500
#define Max_Program_Lines 200
#define Max_Label_Char 6
#define Max_Points 100
#define Max_Border 10000

#define TRUE 1
#define FALSE 0
#define ON 1
#define OFF 0
#define ESC_FLAG -10005

/*-----------------------TYPE DECLARATIONS-------------------------*/

typedef struct {         /* used to define a menu size or */
     int left;           /* a rectangular range of device coordinates */
     int right;
     int top;
     int bottom;}
     range;

typedef struct {         /* command names and locations for each */
     float left;         /* menu choice */
     float bottom;
     char name[30];}
     menu;

typedef struct{          /* world coordinate structure */
     float x;
     float y;
     float z;
     int link;}
     vertex_3;

typedef struct{          /* device coordinate structure */
     float x;
     float y;}
     vertex_int_2;

typedef struct{          /* edge structure */
     int v1;
     int v2;
     int color;}
     edge;

typedef struct{          /* joint structure */
     int type;
     int j_let;
     double precision;
     int min_enc;
     int max_enc;
     int c_flag;
     int rot_l[Max_Links];
     int rot_j[Max_Joints];
     vertex_3 o1;
     vertex_3 z1;
     vertex_3 o2;
     vertex_3 z2;
     int a;
     int d;
     int theta;
     int alpha;}
     joint_info;

typedef struct{            /* link structure */
     int display;
     int object;
     vertex_3 o;
     vertex_3 x;
     vertex_3 z;}
     link_info;

typedef struct{          /* program line structure */
     int com;
     int joint[Max_Joints];}
     program_line;

typedef struct{          /* taught_point structure */
     int joint[Max_Joints];
     char label[Max_Label_Char];}
     taught_point;


/*------------------- GLOBAL VARIABLES ----------------------------*/

/* Menu Variables: */

range main_range[1];
range pull_down_range[5];
range design_object_range[1];
range design_link_range[1];
range design_gripper_range[1];
range design_robot_range[1];
range design_workcell_range[1];
range color_range[1];
range workcell_range[1];
range program_range[1];
range com_range[1];

range main_choice[6];
range exit_choice[2];
range pull_down_choice[5][10];
range directory_choice[18];
range design_object_choice[29];
range design_link_choice[29];
range design_gripper_choice[30];
range design_robot_choice[27];
range design_workcell_choice[27];
range color_choice[17];
range edit_choice[133];
range workcell_choice[54];
range program_choice[20];
range com_choice[21];
range var_choice[27];
range joint_choice[8];
range link_choice[17];
range gripper_choice[33];
range matrix_choice[21];
range mem_choice[2];
range options_choice[15];
range help_choice[3];

menu main_menu[6];
menu pull_down_menu[5][10];
menu design_object_menu[17];
menu design_link_menu[17];
menu design_gripper_menu[17];
menu design_robot_menu[17];
menu design_workcell_menu[17];
menu color_menu[9];
menu workcell_menu[13];
menu program_menu[15];
menu com_menu[11];

int num_main;
int num_exit_choices;
int num_pull_down[5];
int num_directory;
int num_design_object_menus;
int num_design_object_choices;
int num_design_link_menus;
int num_design_link_choices;
int num_design_gripper_menus;
int num_design_gripper_choices;
int num_design_robot_menus;
int num_design_robot_choices;
int num_design_workcell_menus;
int num_design_workcell_choices;
int num_color_menus;
int num_color_choices;
int num_edit_choices;
int num_workcell_menus;
int num_workcell_choices;
int num_program_menus;
int num_program_choices;
int num_com_menus;
int num_com_choices;
int num_var_choices;
int num_joint_choices;
int num_link_choices;
int num_gripper_choices;
int num_matrix_choices;
int num_mem_choices;
int num_options_choices;
int num_help_choices;

char header[1722];

/* Image Variables: */

int H,V;     /* maximum horizontal and vertical device coordinates */

int j_num;   /* number of joints, links, verticies and edges       */
int l_num;
int v_num;
int e_num;

int j_num_temp;
int l_num_temp;
int v_num_temp;
int e_num_temp;

vertex_3        v_world[Max_Vertices];
vertex_3        v_world_temp[Max_Vertices];
vertex_int_2    v_device[Max_Vertices];

edge E[Max_Edges];
edge E_temp[Max_Edges];

int ref_vertex[Max_Links];
int ref;

joint_info joint[Max_Joints];
joint_info joint_temp[Max_Joints];

link_info link[Max_Links];
link_info link_temp[Max_Links];

int object_list[Max_Links];
int object_joints[Max_Joints];
int object_type[Max_Links];
int object_num;
int marked_object;

int encoder[Max_Joints];
int old_encoder[Max_Joints];
int encoder_temp[Max_Joints];

program_line prog[Max_Program_Lines];
int p_num;

taught_point point[Max_Points];
int point_num;

range border;
range border_temp;

int work_color;
int prog_color;
int des_ob_color;
int des_link_color;
int des_grip_color;
int des_rob_color;
int des_work_color;

int page_number=0;
int design_choice;

int sound_flag;
int save_flag;
int com_flag;
int line_flag1;
int line_flag2;
int drive_flag=FALSE;
int dh_flag;
float d=20000.01;
int anim_inc;
int mouse_sens;

char comport[5];

char theta_sym[94];
char alpha_sym[94];

/* File Variables: */

int file_pnt=0;              /* File name and size */
char filename[30];
char o_name[30];
char l_name[30];
char g_name[30];
char r_name[30];
char w_name[30];
char p_name[30];

/*------------------------ FUNCTION PROTOTYPES ------------------------*/

/* Main Functions: */

void graphics_setup(void);
void display_menu(int for_color,int back_color,int border_color,
            range range,menu *menu,int choice_num);
void display_int(int x,int y,int num);
void display_float(int x,int y,double num);
int input_int(int num,int mess_num,int flag);
double input_float(double number,int mess_num);
int input_string(char *string,int mess_num,int num_chars);
int inside_mark(vertex_3 vertex,range mark);
int pul_down_menu(int menu_number);
void initialize_menus(void);
void display_main_screen(void);
int get_choice(range *choice_location,int num_ch,int prev_choice,int flag);
void display_options(void);
void display_help(int page_number);
void input_commands(void);
void display_error(int error_num);
int exit_check(void);
void interrupt doserror(unsigned bp, unsigned di, unsigned si,
                        unsigned ds, unsigned es, unsigned dx,
                        unsigned cx, unsigned bx, unsigned ax);
void install(void interrupt (*faddr) (), int inum);

/* -------------------------- MAIN ROUTINE ----------------------- */

main(){

   graphics_setup();
   initialize_mouse();
   initialize_menus();
   initialize_filenames();
   install(doserror,36);
   display_main_screen();
   input_commands();
   closegraph();}


/*--------------------------- FUNCTIONS ----------------------------*/

void graphics_setup(void){       /* establishes EGAHI graphics mode */

int graphics_adapter,graphics_mode;

registerfarbgidriver(EGAVGA_driver_far);

detectgraph(&graphics_adapter,&graphics_mode);
if ((graphics_adapter==3)||(graphics_adapter==9)){
   if (graphics_adapter==9) graphics_mode=1;
   initgraph(&graphics_adapter,&graphics_mode,"");
   H=getmaxx();
   V=getmaxy();}
else{
   puts("ROBOTSIM Requires an EGA or VGA Color Graphics system");
   puts("with a 640x350 16 color mode.");
   exit(0);}

return;}


void display_menu(int for_color,int back_color,int border_color,
            range range,menu *menu,int choice_num){

int i,j;               /* displays a menu with the specified colors,
                          size and choice names */
hide_mouse_cursor();

for (i=0;i<2;i++){

   page_number=1-page_number;
   setactivepage(page_number);
   setviewport(range.left,range.top,range.right,range.bottom,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   setcolor(border_color);
   rectangle(range.left,range.top,range.right,range.bottom);
   setfillstyle(1,back_color);
   floodfill(range.left+1,range.top+1,border_color);
   setcolor(for_color);
   for (j=0;j<choice_num;j++)
      outtextxy(menu[j].left,menu[j].bottom,menu[j].name);}

show_mouse_cursor();

return;}

void display_int(int x,int y,int num){

/* displays an integer at the device coordinates x,y */

char int_str[8];
char *int_pnt=int_str;

if (num>=0) x=x+8;

itoa(num,int_pnt,10);

page_number=1-page_number;
setactivepage(page_number);
outtextxy(x,y,int_str);
page_number=1-page_number;
setactivepage(page_number);
outtextxy(x,y,int_str);

return;}

void display_float(int x,int y,double num){

/* displays a floating point number at the device coordinates x,y */

int dot_flag=FALSE;
int minus_flag=FALSE;
int zero_flag=FALSE;
char float_str[10];
int i;
int last_char;
float diff;

diff=num - (int) num;
if (((diff<0.5)&&(diff>0))||((diff<-0.5)&&(diff>-1)))
     num=(floor(num*100000))/100000;
else num=(ceil (num*100000))/100000;

for (i=0;i<10;i++)
  float_str[i]='\0';

gcvt(num,4,float_str);

if (float_str[0]=='-') minus_flag=TRUE;

last_char=0;
while (float_str[last_char]!='\0'){
   if (float_str[last_char]=='.') dot_flag=TRUE;
   last_char++;}

if ((!dot_flag)&&(last_char<4+minus_flag)){
   float_str[last_char]='.';
   dot_flag=TRUE;
   last_char++;}
for (i=last_char;i<6+minus_flag;i++)
   if (dot_flag) float_str[i]='0';
float_str[6+minus_flag]='\0';

if ((minus_flag)&&(float_str[1]=='0')&&(float_str[2]=='.')){
   zero_flag=TRUE;
   for (i=3;i<7;i++)
      if (float_str[i]!='0') zero_flag=FALSE;}

if (zero_flag){
   minus_flag=FALSE;
   float_str[0]='0';
   float_str[1]='.';
   for (i=2;i<6;i++)
      float_str[i]='0';
   float_str[6]='\0';}

if (!minus_flag) x=x+8;

page_number=1-page_number;
setactivepage(page_number);
outtextxy(x,y,float_str);
page_number=1-page_number;
setactivepage(page_number);
outtextxy(x,y,float_str);

return;}

int input_int(int number,int mess_num,int flag){

/* displays a window prompting the user to input an integer */

int i,x,y;
int t1,t2;
int num_pnt;
int inkey=0;
int minus_flag=FALSE;
int ch_flag=FALSE;
char key;
char buf[1500];
char *buffer=NULL;
char int_str[16];
char *int_pnt=int_str;

hide_mouse_cursor();
setviewport(140,100,350,150,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(9);
rectangle(140,100,350,150);
setfillstyle(1,14);
floodfill(141,101,9);
setcolor(0);

if (mess_num==1) outtextxy(150,110,"ENTER MIN ENC:");
if (mess_num==2) outtextxy(150,110,"ENTER MAX ENC:");
if (mess_num==3) outtextxy(150,110,"ENTER JOINT #:");
if (mess_num==4) outtextxy(150,110,"ENTER X EDGE #1:");
if (mess_num==5) outtextxy(150,110,"ENTER X EDGE #2:");
if (mess_num==6) outtextxy(150,110,"ENTER Y EDGE #1:");
if (mess_num==7) outtextxy(150,110,"ENTER Y EDGE #2:");
if (mess_num==8) outtextxy(150,110,"ENTER Z EDGE #1:");
if (mess_num==9) outtextxy(150,110,"ENTER Z EDGE #2:");
if (mess_num==10) outtextxy(150,110,"ENTER X VALUE:");
if (mess_num==11) outtextxy(150,110,"ENTER Y VALUE:");
if (mess_num==12) outtextxy(150,110,"ENTER Z VALUE:");
if (mess_num==13) outtextxy(150,110,"ENTER LINK #:");
if (mess_num==14) outtextxy(150,110,"ENTER X DISTANCE:");
if (mess_num==15) outtextxy(150,110,"ENTER Y DISTANCE:");
if (mess_num==16) outtextxy(150,110,"ENTER Z DISTANCE:");
if (mess_num==17) outtextxy(150,110,"ENTER THETA:");
if (mess_num==18) outtextxy(150,110,"ENTER D:");
if (mess_num==19) outtextxy(150,110,"ENTER ANIM RATE:");
if (mess_num==20) outtextxy(150,110,"ENTER SENSITIVITY:");
if (mess_num==21) outtextxy(150,110,"ENTER MOTOR INC:");
if (mess_num==22) outtextxy(150,110,"ENTER BORDER INC:");
setcolor(4);
outtextxy(300,110,"<ESC>");
setcolor(0);
show_mouse_cursor();
for (i=0;i<16;i++)
     int_str[i]='\0';
itoa(number,int_pnt,10);
if (int_str[0]=='-') minus_flag=TRUE;
i=0;
num_pnt=0;
while ((i<16)&&(int_str[i]!='\0')){
   i++;
   num_pnt++;}
for(i=num_pnt;i<16;i++)
   int_str[i]='\0';
if ((flag)&&(number==0)){
   for (i=0;i<16;i++)
      int_str[i]='\0';
   num_pnt=0;}
num_pnt--;
ch_flag=FALSE;
while (bioskey(1)) bioskey(0);
while ((inkey!=7181)&&(inkey!=283)){
   hide_mouse_cursor();
   outtextxy(150,130,int_str);
   show_mouse_cursor();
   while ((bioskey(1)==0)&&(!new_mouse_position())&&(inkey!=283))
     if ((mouse_left_button()||mouse_right_button())&&(ch_flag==TRUE)){
          hide_mouse_cursor();
          putimage(295,105,buffer,COPY_PUT);
          show_mouse_cursor();
          inkey=283;}
   if (bioskey(1)){
       while (bioskey(1)) inkey=bioskey(0);
       key=inkey;
       setcolor(14);
       hide_mouse_cursor();
       outtextxy(150,130,int_str);
       show_mouse_cursor();
       setcolor(0);}
   if ((inkey==3592)&&(num_pnt>=0)){
       if (int_str[num_pnt]=='-') minus_flag=FALSE;
       int_str[num_pnt]='\0';
       num_pnt--;
       inkey=0;
       key='';}
   if ((key=='-')&&(num_pnt==-1)){
       minus_flag=TRUE;
       num_pnt++;
       int_str[num_pnt]='-';
       inkey=0;
       key='';}
   if ((key>='0')&&(key<='9')&&((num_pnt-minus_flag)<3)){
       num_pnt++;
       int_str[num_pnt]=key;
       inkey=0;
       key='';}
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
          ch_flag=FALSE;}}}

if (inkey==283) number=ESC_FLAG;
else number=atoi(int_str);
return number;}


double input_float(double number,int mess_num){

/* prompts user to input a floating point number */

int i,x,y;
int num_pnt;
int inkey=0;
int minus_flag=FALSE;
int dot_flag=FALSE;
int ch_flag=FALSE;
char key;
char buf[1500];
char *buffer=NULL;
char int_str[16];
char *int_pnt=int_str;

hide_mouse_cursor();
setviewport(140,100,350,150,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(9);
rectangle(140,100,350,150);
setfillstyle(1,14);
floodfill(141,101,9);
setcolor(0);
if (mess_num==1) outtextxy(150,110,"ENTER PRECISION:");
setcolor(4);
outtextxy(300,110,"<ESC>");
setcolor(0);
show_mouse_cursor();
for (i=0;i<16;i++)
     int_str[i]='\0';
gcvt(number,10,int_pnt);
if (number<0) minus_flag=TRUE;
i=0;
num_pnt=0;
while ((i<16)&&(int_str[i]!='\0')){
   i++;
   if (int_str[i]=='.') dot_flag=TRUE;
   num_pnt++;}
for(i=num_pnt;i<16;i++)
   int_str[i]='\0';
num_pnt--;
ch_flag=FALSE;
while ((inkey!=7181)&&(inkey!=283)){
   hide_mouse_cursor();
   outtextxy(150,130,int_str);
   show_mouse_cursor();
   while ((bioskey(1)==0)&&(!new_mouse_position())&&(inkey!=283))
     if ((mouse_left_button()||mouse_right_button())&&(ch_flag==TRUE)){
          hide_mouse_cursor();
          putimage(295,105,buffer,COPY_PUT);
          show_mouse_cursor();
          inkey=283;}
     if (bioskey(1)!=0){
          while (bioskey(1)) inkey=bioskey(0);
          key=inkey;
          setcolor(14);
          hide_mouse_cursor();
          outtextxy(150,130,int_str);
          show_mouse_cursor();
          setcolor(0);}
     if ((inkey==3592)&&(num_pnt>=0)){
          if (int_str[num_pnt]=='-') minus_flag=FALSE;
          if (int_str[num_pnt]=='.') dot_flag=FALSE;
          int_str[num_pnt]='\0';
          num_pnt--;
          inkey=0;
          key='';}
     if ((key=='-')&&(num_pnt==-1)){
          num_pnt++;
          minus_flag=TRUE;
          int_str[num_pnt]='-';
          inkey=0;
          key='';}
     if ((key>='0')&&(key<='9')&&(num_pnt<5+minus_flag)){
          num_pnt++;
          int_str[num_pnt]=key;
          inkey=0;
          key='';}
     if ((key=='.')&&(dot_flag==FALSE)&&(num_pnt<5+minus_flag)){
          num_pnt++;
          int_str[num_pnt]=key;
          dot_flag=TRUE;
          inkey=0;
          key='';}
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
           ch_flag=FALSE;}}}

number=atof(int_str);
return number;}


int input_string(char *string,int mess_num,int num_chars){

/* prompts the user to input a string */

int i;
int x,y;
int s_pnt;
int ch_flag;
int inkey;
char s[25];
char key;
char buf[1500];
char *buffer=NULL;

hide_mouse_cursor();
setviewport(140,100,350,150,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(9);
rectangle(140,100,350,150);
setfillstyle(1,14);
floodfill(141,101,9);
setcolor(0);
if (mess_num==1) outtextxy(150,110,"ENTER POINT NAME:");
if (mess_num==2) outtextxy(150,110,"ENTER DIRECTORY:");
setcolor(4);
outtextxy(300,110,"<ESC>");
setcolor(0);
show_mouse_cursor();
strcpy(s,string);
for (i=strlen(s);i<25;i++)
   s[i]='\0';
s_pnt=strlen(s);
ch_flag=FALSE;
inkey=0;
while ((inkey!=7181)&&(inkey!=283)){
     hide_mouse_cursor();
     outtextxy(150,130,s);
     show_mouse_cursor();
     while ((bioskey(1)==0)&&(!new_mouse_position())&&(inkey!=283))
        if ((mouse_left_button()||mouse_right_button())&&(ch_flag==TRUE)){
           hide_mouse_cursor();
           putimage(295,105,buffer,COPY_PUT);
           show_mouse_cursor();
           inkey=283;}
        if (bioskey(1)!=0){
           while (bioskey(1)) inkey=bioskey(0);
           key=inkey;
           setcolor(14);
           hide_mouse_cursor();
           outtextxy(150,130,s);
           show_mouse_cursor();
           setcolor(0);
           if ((inkey==3592)&&(s_pnt>0)){
           s[s_pnt-1]='\0';
           s_pnt--;}
           if ((((key>='A')&&(key<='z'))||((key>='0')&&(key<='9'))
              ||(key=='.')||(key==':'))&&(s_pnt<num_chars)){
                 s[s_pnt]=inkey;
                 s_pnt++;
                 inkey=0;
                 key='';}}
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
   strcpy(string,s);
   return TRUE;}
else return FALSE;}


int inside_mark(vertex_3 vertex,range mark){

   if ((vertex.x>=mark.left)&&(vertex.x<=mark.right)
      &&(vertex.y<=mark.top)&&(vertex.y>=mark.bottom))

     return TRUE; else return FALSE;}

int pul_down_menu(int menu_number){

int i;

int choice;

if (num_pull_down[menu_number]==0) return -1;

hide_mouse_cursor();

display_menu(0,14,1,pull_down_range[menu_number],
          pull_down_menu[menu_number],num_pull_down[menu_number]);

choice=get_choice(pull_down_choice[menu_number],num_pull_down[menu_number],
            0,FALSE);

hide_mouse_cursor();

setviewport(1,26,469,348,1);
clearviewport();
setviewport(0,0,H,V,0);

show_mouse_cursor();

return choice;}


void initialize_menus(void){

/* inputs all menu items and locations from file robotsim.dat */

FILE *fp;

int i,j;

fp=fopen("ROBOTSIM.DAT","rb");

if (!fp){
   closegraph();
   printf("ERROR: UNABLE TO FIND FILE ROBOTSIM.DAT\n");
   exit(0);}

for (i=10;i<=100;i=i+10)
   fread(header,sizeof(header),1,fp);

fread(theta_sym,sizeof(theta_sym),1,fp);
fread(alpha_sym,sizeof(alpha_sym),1,fp);

num_main=getw(fp);
num_exit_choices=getw(fp);
fread(num_pull_down,sizeof(num_pull_down),1,fp);
num_directory=getw(fp);
num_design_object_choices=getw(fp);
num_design_object_menus=getw(fp);
num_design_link_choices=getw(fp);
num_design_link_menus=getw(fp);
num_design_gripper_choices=getw(fp);
num_design_gripper_menus=getw(fp);
num_design_robot_choices=getw(fp);
num_design_robot_menus=getw(fp);
num_design_workcell_choices=getw(fp);
num_design_workcell_menus=getw(fp);
num_color_choices=getw(fp);
num_color_menus=getw(fp);
num_edit_choices=getw(fp);
num_workcell_choices=getw(fp);
num_workcell_menus=getw(fp);
num_program_choices=getw(fp);
num_program_menus=getw(fp);
num_com_choices=getw(fp);
num_com_menus=getw(fp);
num_var_choices=getw(fp);
num_joint_choices=getw(fp);
num_link_choices=getw(fp);
num_gripper_choices=getw(fp);
num_matrix_choices=getw(fp);
num_mem_choices=getw(fp);
num_options_choices=getw(fp);
num_help_choices=getw(fp);

fread(main_range,sizeof(main_range),1,fp);
fread(pull_down_range,sizeof(pull_down_range),1,fp);
fread(design_object_range,sizeof(design_object_range),1,fp);
fread(design_link_range,sizeof(design_link_range),1,fp);
fread(design_gripper_range,sizeof(design_gripper_range),1,fp);
fread(design_robot_range,sizeof(design_robot_range),1,fp);
fread(design_workcell_range,sizeof(design_workcell_range),1,fp);
fread(color_range,sizeof(color_range),1,fp);
fread(workcell_range,sizeof(workcell_range),1,fp);
fread(program_range,sizeof(program_range),1,fp);
fread(com_range,sizeof(com_range),1,fp);

fread(main_choice,sizeof(main_choice),1,fp);
fread(exit_choice,sizeof(exit_choice),1,fp);
fread(pull_down_choice,sizeof(pull_down_choice),1,fp);
fread(directory_choice,sizeof(directory_choice),1,fp);
fread(design_object_choice,sizeof(design_object_choice),1,fp);
fread(design_link_choice,sizeof(design_link_choice),1,fp);
fread(design_gripper_choice,sizeof(design_gripper_choice),1,fp);
fread(design_robot_choice,sizeof(design_robot_choice),1,fp);
fread(design_workcell_choice,sizeof(design_workcell_choice),1,fp);
fread(color_choice,sizeof(color_choice),1,fp);
fread(edit_choice,sizeof(edit_choice),1,fp);
fread(workcell_choice,sizeof(workcell_choice),1,fp);
fread(program_choice,sizeof(program_choice),1,fp);
fread(com_choice,sizeof(com_choice),1,fp);
fread(var_choice,sizeof(var_choice),1,fp);
fread(joint_choice,sizeof(joint_choice),1,fp);
fread(link_choice,sizeof(link_choice),1,fp);
fread(gripper_choice,sizeof(gripper_choice),1,fp);
fread(matrix_choice,sizeof(matrix_choice),1,fp);
fread(mem_choice,sizeof(mem_choice),1,fp);
fread(options_choice,sizeof(options_choice),1,fp);
fread(help_choice,sizeof(help_choice),1,fp);

fread(main_menu,sizeof(main_menu),1,fp);
fread(pull_down_menu,sizeof(pull_down_menu),1,fp);
fread(design_object_menu,sizeof(design_object_menu),1,fp);
fread(design_link_menu,sizeof(design_link_menu),1,fp);
fread(design_gripper_menu,sizeof(design_gripper_menu),1,fp);
fread(design_robot_menu,sizeof(design_robot_menu),1,fp);
fread(design_workcell_menu,sizeof(design_workcell_menu),1,fp);
fread(color_menu,sizeof(color_menu),1,fp);
fread(workcell_menu,sizeof(workcell_menu),1,fp);
fread(program_menu,sizeof(program_menu),1,fp);
fread(com_menu,sizeof(com_menu),1,fp);

fclose(fp);

fp=fopen("ROBOTSIM.OPT","rb");

if (!fp){
   closegraph();
   printf("ERROR: UNABLE TO FIND FILE ROBOTSIM.OPT\n");
   exit(0);}

sound_flag=getw(fp);
com_flag=getw(fp);
anim_inc=getw(fp);
mouse_sens=getw(fp);
work_color=getw(fp);
prog_color=getw(fp);
des_ob_color=getw(fp);
des_link_color=getw(fp);
des_grip_color=getw(fp);
des_rob_color=getw(fp);
des_work_color=getw(fp);
fread(comport,sizeof(comport),1,fp);

fclose(fp);

adjust_mouse_sensitivity(mouse_sens);

return;}

void display_main_screen(void){  /* displays the main screen */

FILE *fp;
int i;

   while (bioskey(1)!=0) bioskey(0);
   hide_mouse_cursor();
   setbkcolor(8);
   setcolor(15);
   setactivepage(1);
   cleardevice();
   setvisualpage(1);
   setactivepage(0);
   cleardevice();
   rectangle(0,0,H,V);
   fp=fopen("ROBOTSIM.DAT","rb");
   for (i=10;i<=100;i=i+10){
      fread(header,sizeof(header),1,fp);
      putimage(150,100+i,header,COPY_PUT);}
   fclose(fp);
   setactivepage(1);
   rectangle(0,0,H,V);
   display_menu(0,7,15,main_range[0],main_menu,num_main);
   setactivepage(0);
   setvisualpage(0);
   move_mouse_cursor(100,65);
   show_mouse_cursor();
   delay(3000);
   while  ((bioskey(1)==0)&&(!new_mouse_position())
         &&(!mouse_left_button())&&(!mouse_right_button()))
         show_mouse_cursor();
   while (bioskey(1)!=0) bioskey(0);
   hide_mouse_cursor();
   setviewport(1,26,469,348,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   show_mouse_cursor();

return;}


int get_choice(range *choice_location,int num_ch,int prev_choice,int flag){

/* returns the choice made on a menu with the mouse or keyboard */

int inkey=0;     /* last input key */

char choice_buffer[3000];
char *ch_buffer;           /* stored images for highlighted choices */

int i,j,x,y;
int pos,ch_loc;
int choice;
int display_flag;
int choice_flag;

show_mouse_cursor();

if (prev_choice<0) prev_choice=0;
if (prev_choice>=num_ch) prev_choice=num_ch-1;

choice=prev_choice;

while (inkey!=283){

ch_buffer=choice_buffer;

hide_mouse_cursor();

    getimage(choice_location[choice].left,choice_location[choice].top,
    choice_location[choice].right,choice_location[choice].bottom,
    ch_buffer);

    putimage(choice_location[choice].left,
      choice_location[choice].top,ch_buffer,NOT_PUT);

show_mouse_cursor();

display_flag=FALSE;

choice_flag=FALSE;

if (choice==num_ch-1) i=0; else i=choice+1;

while ((choice_flag==FALSE)&&(display_flag==FALSE)){

   if (mouse_left_button()||mouse_right_button()){

      x=mouse_x_position();
      y=mouse_y_position();

      if (  (x>=choice_location[choice].left)&&
      (x<=choice_location[choice].right)
      &&(y<=choice_location[choice].bottom)&&
      (y>=choice_location[choice].top)){
      prev_choice=choice;
      choice_flag=TRUE;}}

   while (bioskey(1)){
      while (bioskey(1)) inkey=bioskey(0);
      if (inkey==283){ choice_flag=TRUE;
                 prev_choice=choice;
                 choice=-1;}
      if (inkey==20736){ choice_flag=TRUE;
                prev_choice=choice;
                choice=-2;}
      if (inkey==7181){ prev_choice=choice;
               choice_flag=TRUE;}
      if (inkey==19200){     /* left arrow */
         pos=choice_location[choice].left-1;
         while (pos>0){
            for (j=0;j<num_ch;j++)
               if ((choice_location[j].right==pos)
                  &&(choice_location[choice].bottom
                  <=choice_location[j].bottom)
                  &&(choice_location[choice].top
                  >=choice_location[j].top)){
                     prev_choice=choice;
                     display_flag=TRUE;
                     choice=j;
                     pos=0;
                     break;}
            pos--;}}
      if (inkey==19712){    /* right arrow */
         pos=choice_location[choice].right+1;
         while (pos<H){
            for (j=0;j<num_ch;j++)
               if ((choice_location[j].left==pos)
                  &&(choice_location[choice].bottom
                  <=choice_location[j].bottom)
                  &&(choice_location[choice].top
                  >=choice_location[j].top)){
                     prev_choice=choice;
                     display_flag=TRUE;
                     choice=j;
                     pos=H;
                     break;}
            pos++;}}
      if (inkey==18432){  /* up arrow */
         pos=choice_location[choice].top-1;
         ch_loc=choice_location[choice].left+(choice_location[choice].right-
                choice_location[choice].left)/2;
         while (pos>0){
            for (j=0;j<num_ch;j++)
               if ((choice_location[j].bottom==pos)
                  &&(ch_loc<=choice_location[j].right)
                  &&(ch_loc>=choice_location[j].left)){
                     prev_choice=choice;
                     display_flag=TRUE;
                     choice=j;
                     pos=0;
                     break;}
            pos--;}}
      if (inkey==20480){  /* down arrow */
         pos=choice_location[choice].bottom+1;
         ch_loc=choice_location[choice].left+(choice_location[choice].right-
                choice_location[choice].left)/2;
         while (pos<V){
            for (j=0;j<num_ch;j++)
               if ((choice_location[j].top==pos)
                  &&(ch_loc<=choice_location[j].right)
                  &&(ch_loc>=choice_location[j].left)){
                     prev_choice=choice;
                     display_flag=TRUE;
                     choice=j;
                     pos=V;
                     break;}
            pos++;}}}

   x=mouse_x_position();
   y=mouse_y_position();

   if ((flag==TRUE)&&(x<470)&&(y>25)){
      prev_choice=choice;
      choice=-1;
      choice_flag=TRUE;}

   if (  (x>=choice_location[i].left)&&(x<=choice_location[i].right)
      &&(y<=choice_location[i].bottom)&&(y>=choice_location[i].top))
      if (!((num_ch==num_workcell_choices)&&(i>=j_num+19)&&(i<37))){
         prev_choice=choice;
         choice=i;
         display_flag=TRUE;}

   if (i==num_ch-1) i=0; else i++;
   if (i==choice){ if (i==num_ch-1) i=0; else i++;}}

hide_mouse_cursor();
putimage(choice_location[prev_choice].left,
      choice_location[prev_choice].top,ch_buffer,COPY_PUT);
show_mouse_cursor();

if (choice_flag==TRUE) return choice;}}


void input_commands(void){

int choice1=0;
int choice2;

choice1=get_choice(main_choice,num_main,0,FALSE);

while ((choice1>=0)&&(choice1<=4)){
    if (choice1==0) choice1=workcell();
    if (choice1==1) choice1=program();
    if (choice1==2){
     choice2=pul_down_menu(2);
     if ((choice2>=0)&&(choice2<5)){
         design_choice=choice2;
         choice1=design();}
     else choice1=get_choice(main_choice,num_main,0,FALSE);}
    if (choice1==3){
     display_options();
     choice1=get_choice(main_choice,num_main,0,FALSE);}
    if (choice1==4){
     display_help(0);
     choice1=get_choice(main_choice,num_main,0,FALSE);}}

return;}

void display_options(void){

FILE *fp;

int i;
int temp;
int choice;
char label[30];
int drive;
char directory[MAXPATH];
int col;
char portnum;

new_option:

hide_mouse_cursor();
setviewport(30,40,395,330,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(30,40,395,330);
setfillstyle(1,7);
floodfill(31,41,15);
setcolor(4);
outtextxy(45,50,"OPTIONS MENU");
setcolor(0);
outtextxy(45,70,"SOUND:");
setcolor(1);
if (sound_flag==TRUE) outtextxy(105,70,"ON");
if (sound_flag==FALSE) outtextxy(105,70,"OFF");
setcolor(0);
outtextxy(45,90,"MENU BACKGROUND COLORS:");
outtextxy(95,105,"WORKCELL MENU:");
outtextxy(95,120,"PROGRAM MENU:");
outtextxy(95,135,"DESIGN (OBJECT):");
outtextxy(95,150,"DESIGN (LINK):");
outtextxy(95,165,"DESIGN (GRIPPER):");
outtextxy(95,180,"DESIGN (ROBOT):");
outtextxy(95,195,"DESIGN (WORKCELL):");
setcolor(1);

if (work_color<8){
   strcpy(label,color_menu[work_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[work_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,105,label);

if (prog_color<8){
   strcpy(label,color_menu[prog_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[prog_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,120,label);

if (des_ob_color<8){
   strcpy(label,color_menu[des_ob_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[des_ob_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,135,label);

if (des_link_color<8){
   strcpy(label,color_menu[des_link_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[des_link_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,150,label);

if (des_grip_color<8){
   strcpy(label,color_menu[des_grip_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[des_grip_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,165,label);

if (des_rob_color<8){
   strcpy(label,color_menu[des_rob_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[des_rob_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,180,label);

if (des_work_color<8){
   strcpy(label,color_menu[des_work_color+1].name);
   label[15]='\0';}
else{
   strcpy(label,color_menu[des_work_color-7].name);
   for (i=0;i<15;i++)
      label[i]=label[i+15];
   label[16]='\0';}
outtextxy(260,195,label);

setcolor(0);
outtextxy(45,215,"MOUSE SENSITIVITY:");
setcolor(1);
display_int(217,215,mouse_sens);
setcolor(0);
outtextxy(45,235,"ANIMATION RATE:");
setcolor(1);
display_int(217,235,anim_inc);
setcolor(0);
outtextxy(45,255,"SERIAL COMMUNICATION:");
setcolor(1);
if (com_flag==TRUE) outtextxy(225,255,"ENABLED");
if (com_flag==FALSE) outtextxy(225,255,"DISABLED");
setcolor(0);
outtextxy(45,275,"SERIAL PORT:");
setcolor(1);
outtextxy(225,275,comport);
setcolor(0);
outtextxy(45,295,"DIRECTORY:");
strcpy(directory,"X:\\");
directory[0]='A'+getdisk();
getcurdir(0,directory+3);
directory[25]='\0';
setcolor(1);
outtextxy(225,295,directory);
setcolor(4);
outtextxy(45,315,"<SAVE OPTIONS>                   <ESC>");
show_mouse_cursor();

choice=get_choice(options_choice,num_options_choices,0,FALSE);

if (choice==0)
   if (sound_flag==TRUE) sound_flag=FALSE; else sound_flag=TRUE;

if (choice==1){
   col=get_color();
   if (col>=0) work_color=col;}

if (choice==2){
   col=get_color();
   if (col>=0) prog_color=col;}

if (choice==3){
   col=get_color();
   if (col>=0) des_ob_color=col;}

if (choice==4){
   col=get_color();
   if (col>=0) des_link_color=col;}

if (choice==5){
   col=get_color();
   if (col>=0) des_grip_color=col;}

if (choice==6){
   col=get_color();
   if (col>=0) des_rob_color=col;}

if (choice==7){
   col=get_color();
   if (col>=0) des_work_color=col;}

if (choice==8){
   temp=input_int(mouse_sens,20,FALSE);
   if (temp>0){
      mouse_sens=temp;
      adjust_mouse_sensitivity(mouse_sens);}
   else if (temp!=ESC_FLAG) display_error(4);}

if (choice==9){
   temp=input_int(anim_inc,19,FALSE);
   if (temp>0) anim_inc=temp;
   else if (temp!=ESC_FLAG) display_error(4);}

if (choice==10){
   if (com_flag==TRUE) com_flag=FALSE;
   else com_flag=TRUE;}

if (choice==11){
   portnum=comport[3];
   if (portnum=='4') portnum='1';
   else portnum++;
   comport[3]=portnum;}

if (choice==12){
   if (input_string(directory,2,20)){
      if ((((directory[0]>='A')&&(directory[0]<='Z'))
         ||((directory[0]>='a')&&(directory[0]<='z')))&&(directory[1]==':')){
            drive=directory[0]-'A';
            if (drive>=setdisk(drive)) display_error(24);
            if ((strcmp(directory+2,""))&&(chdir(directory+2)==-1))
               display_error(23);}
      else if (chdir(directory)==-1) display_error(23);}
   drive_flag=FALSE;}

if (choice==13){

   fp=fopen("ROBOTSIM.OPT","wb");

   putw(sound_flag,fp);
   putw(com_flag,fp);
   putw(anim_inc,fp);
   putw(mouse_sens,fp);
   putw(work_color,fp);
   putw(prog_color,fp);
   putw(des_ob_color,fp);
   putw(des_link_color,fp);
   putw(des_grip_color,fp);
   putw(des_rob_color,fp);
   putw(des_work_color,fp);
   fwrite(comport,sizeof(comport),1,fp);
   fclose(fp);}

hide_mouse_cursor();
setviewport(30,40,395,330,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();

if ((choice==-1)||(choice==14)){
   if (com_flag) initialize_serial_com();
   return;}

goto new_option;}


void display_help(int page){

FILE *fp;

int i,j;
int inkey;
int choice;
char line[80];

display_new_page:

fp=fopen("ROBOTSIM.HLP","r");

if (!fp){
   display_error(19);
   return;}

for (i=0;i<page;i++)
   for (j=0;j<12;j++)
      fgets(line,80,fp);

hide_mouse_cursor();
setviewport(30,60,395,305,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(30,60,395,305);
setfillstyle(1,11);
floodfill(31,61,15);
setcolor(4);
outtextxy(45,75,"HELP PAGE");
display_int(115,75,page+1);
setcolor(0);

for (i=0;i<12;i++){
   fgets(line,80,fp);
   line[43]='\0';
   outtextxy(45,95+(i*15),line);}

fclose(fp);

setcolor(4);
outtextxy(45,285,"<PAGE UP>       <PAGE DOWN>        <ESC>");
show_mouse_cursor();

choice=get_choice(help_choice,num_help_choices,1,FALSE);

hide_mouse_cursor();
setviewport(30,60,395,305,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();

if ((choice==-1)||(choice==2)) return;
if (choice==0) if (page==0) page=11; else page--;
if (choice==1) if (page==11) page=0; else page++;

goto display_new_page;}


void interrupt doserror(unsigned bp, unsigned di, unsigned si,
                        unsigned ds, unsigned es, unsigned dx,
                        unsigned cx, unsigned bx, unsigned ax){

/* Replaces DOS critical error handler routine */

if (di!=2){
  nosound();
  closegraph();
  printf("SERIAL COMMUNICATION ERROR:\n");
  printf("ROBOTSIM was unable to establish or maintain serial ");
  printf("communication with the\n");
  printf("robot controller causing ROBOTSIM to terminate.  Check all ");
  printf("connections to\n");
  printf("the controller and if necessary set the SERIAL COMMUNICATION ");
  printf("option to\n");
  printf("DISABLED in order to prevent a repeat of this error.\n\n");
  exit(0);}

else drive_flag=TRUE;

_BP=bp; /* supress compiler warnings */
_SI=si;
_DS=ds;
_ES=es;
_DX=dx;
_CX=cx;
_BX=bx;
_AX=ax;

}

void install(void interrupt (*faddr) (), int inum){

/* Installs interrupt handler routine */

setvect(inum,faddr);}


void display_error(int error_num){  /* displays error messages */

   hide_mouse_cursor();
   if (sound_flag==TRUE) sound(800);
   setviewport(110,130,365,170,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   setcolor(15);
   rectangle(110,130,365,170);
   setfillstyle(1,4);
   floodfill(111,131,15);
   setcolor(15);
   if (error_num==0) outtextxy(125,148,"       OUT OF MEMORY");
   if (error_num==1) outtextxy(125,148,"     NO JOINTS CREATED");
   if (error_num==2) outtextxy(125,148,"  SERIAL COMMUNICATION ERROR");
   if (error_num==3) outtextxy(125,148,"     INVALID JOINT NUMBER");
   if (error_num==4) outtextxy(125,148,"     NUMBER OUT OF RANGE");
   if (error_num==5) outtextxy(125,148,"     INVALID JOINT AXIS");
   if (error_num==6) outtextxy(125,148,"      NOTHING IS MARKED");
   if (error_num==7) outtextxy(125,148,"     EXCEEDS JOINT RANGE");
   if (error_num==9) outtextxy(125,148,"     INVALID LINK NUMBER");
   if (error_num==12) outtextxy(125,148,"    LOAD 3 LINKS FIRST");
   if (error_num==13) outtextxy(125,148," NO LINKS HAVE BEEN CREATED");
   if (error_num==14) outtextxy(125,148,"GRIPPER CAN ONLY HAVE 3 LINKS");
   if (error_num==15) outtextxy(125,140," INVALID FILE OR PATH NAME");
   if (error_num==15) outtextxy(125,155,"    OR DISK WRITE ERROR");
   if (error_num==16) outtextxy(125,148,"      NO FILES FOUND");
   if (error_num==17) outtextxy(125,148,"  ENTER GRIPPER INFO FIRST");
   if (error_num==18) outtextxy(125,140,"    CANNOT ADD NEW JOINTS");
   if (error_num==18) outtextxy(125,155,"    REMOVE GRIPPER FIRST");
   if (error_num==19) outtextxy(125,140,"     UNABLE TO FIND FILE");
   if (error_num==19) outtextxy(125,155,"         ROBOTSIM.HLP");
   if (error_num==20) outtextxy(125,148," LINKS HAVE UNSPECIFIED AXES");
   if (error_num==21) outtextxy(125,148," LAST JOINT CANNOT BE COUPLED");
   if (error_num==22) outtextxy(125,148,"DISK WRITE ERROR OR DISK FULL");
   if (error_num==23) outtextxy(125,148,"   INVALID DIRECTORY NAME");
   if (error_num==24) outtextxy(125,148,"    INVALID DRIVE LETTER");
   if (error_num==25) outtextxy(125,148,"       DRIVE NOT READY");
   if (error_num==26) outtextxy(125,148,"    UNABLE TO READ FILE");
   if (error_num==27) outtextxy(125,148,"NON-ROBOTSIM OR DAMAGED FILE");
   nosound();
   show_mouse_cursor();
   while ((mouse_left_button())||(mouse_right_button()));
   while ((bioskey(1)==0)&&(!mouse_left_button())&&(!mouse_right_button()));
   while (bioskey(1)) bioskey(0);
   hide_mouse_cursor();
   setviewport(110,130,365,170,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   show_mouse_cursor();
   return;}

int exit_check(void){

int choice;     /* returns TRUE if user wishes to exit program */

hide_mouse_cursor();
if (sound_flag==TRUE) sound(800);
setviewport(150,100,325,200,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(150,100,325,200);
setfillstyle(1,4);
floodfill(151,101,15);
setcolor(15);
outtextxy(175,130,"EXIT ROBOTSIM?");
outtextxy(175,160,"<NO>     <YES>");
nosound();
show_mouse_cursor();
choice=get_choice(exit_choice,num_exit_choices,0,FALSE);
if (choice==-1) choice=0;
hide_mouse_cursor();
setviewport(150,100,325,200,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();

return choice;}
