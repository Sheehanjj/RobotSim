/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
            AND WORKCELL DESIGN.


    WORKCELL MODULE PART 2: This module includes all functions used
                            to display a workcell, teach points and
                            execute robot programs.                 */


/*-----------------------INCLUDE FILES-----------------------------*/

#include <dos.h>
#include <stdio.h>
#include <graphics.h>
#include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS------------------------*/

void initialize_serial_com(void);
void serial_motor_move(int joint_num,int enc);
void serial_output_set(int output_num,int val);
int serial_input_read(int input_num);
void update_encoders(int color);
void display_joint_letters(int color);
int inside_gripper(int ob_num,int joint_num);
void compute_object_types(void);
int stop_check(char *choice_buffer,int *ch_flag);

/*----------------------------FUNCTIONS----------------------------*/

/* WORKCELL FUNCTIONS:                                 */

void initialize_serial_com(void){

/* initializes serial communication */

FILE *comfile;

comfile=fopen(comport,"wt");
if (!comfile){
   display_error(2);
   return;}

fprintf(comfile,"\n");

fclose(comfile);

return;}


void serial_motor_move(int joint_num,int enc){

/* Outputs control strings through the serial communication port to move
   actual robot motors. */

int i;
int max_enc=95;
char in_char;
int cur_enc;
int error;
char letter;
char motor[8];
FILE *comfile;

if (!com_flag) return;

letter='A';

for (i=0;i<7;i++){
   motor[i]=letter;
   letter++;}

comfile=fopen(comport,"r+t");
if (!comfile) display_error(2);
else if (joint[joint_num].j_let<8){
   while (enc>max_enc){
      fprintf(comfile,"%c%d",motor[joint[joint_num].j_let],max_enc);
      enc=enc-max_enc;
      fprintf(comfile,"%c?",motor[joint[joint_num].j_let]);
      fscanf(comfile,"%c",&in_char);
      cur_enc=(int) in_char;
      cur_enc=cur_enc-32;
      max_enc=95-cur_enc;}
   fprintf(comfile,"%c%d",motor[joint[joint_num].j_let],enc);
   fclose(comfile);}

return;}

void serial_output_set(int output_num,int val){

/* Outputs control strings through the serial communication port to move
   actual robot motors */

FILE *comfile;

if (!com_flag) return;

comfile=fopen(comport,"wt");
if (!comfile){
   display_error(2);
   return;}

if (val==ON) fprintf(comfile,"R%d",output_num);

if (val==OFF) fprintf(comfile,"P%d",output_num);

fclose(comfile);

return;}

int serial_input_read(int input_num){

/* Returns the value of input_num by reading from the controller */

char in_char;
char mask;
FILE *comfile;

comfile=fopen(comport,"rt");
if (!comfile){
   display_error(2);
   return ESC_FLAG;}

if (input_num<=4) fscanf(comfile,"J",&in_char);
if (input_num>4) fscanf(comfile,"K",&in_char);

if ((input_num==1)||(input_num==5)) mask=0x1;
if ((input_num==2)||(input_num==6)) mask=0x2;
if ((input_num==3)||(input_num==7)) mask=0x4;
if ((input_num==4)||(input_num==8)) mask=0x8;

in_char=in_char & mask;

fclose(comfile);

if (in_char) return ON;
else return OFF;}

void display_joint_letters(int color){

/* Displays a joint letter for each active joint on the workcell menu. */

int i;
char letter='A';
char joint_letter[26][2];

for (i=0;i<26;i++){
   joint_letter[i][0]=letter;
   joint_letter[i][1]='\0';
   letter++;}

setcolor(color);
hide_mouse_cursor();

for (i=0;i<j_num;i++){
  if (i<(Max_Joints/2)){
     setactivepage(1-page_number);
     outtextxy(485,150+(i*15),joint_letter[joint[i].j_let]);
     setactivepage(page_number);
     outtextxy(485,150+(i*15),joint_letter[joint[i].j_let]);}
  else{
     setactivepage(1-page_number);
     outtextxy(565,150+((i-(Max_Joints/2))*15),joint_letter[joint[i].j_let]);
     setactivepage(page_number);
     outtextxy(565,150+((i-(Max_Joints/2))*15),joint_letter[joint[i].j_let]);}}

show_mouse_cursor();

return;}

void update_encoders(int color){

int k;

hide_mouse_cursor();

for (k=0;k<j_num;k++){
   if (k<(Max_Joints/2)){
       if ((joint[k].type==1)
       &&((old_encoder[k]==joint[k].min_enc)
       ||(old_encoder[k]==joint[k].max_enc))){
          if (old_encoder[k]==joint[k].min_enc){
          setactivepage(1-page_number);
          setcolor(color);
          outtextxy(510,150+(k*15),"OPEN");
          setactivepage(page_number);
          outtextxy(510,150+(k*15),"OPEN");}
          else{
          setactivepage(1-page_number);
          setcolor(color);
          outtextxy(510,150+(k*15),"CLOSED");
          setactivepage(page_number);
          outtextxy(510,150+(k*15),"CLOSED");}}
       else{
       setcolor(color);
       display_int(510,150+(k*15),old_encoder[k]);}
       old_encoder[k]=encoder[k];
       if ((joint[k].type==1)
       &&((encoder[k]==joint[k].min_enc)
       ||(encoder[k]==joint[k].max_enc))){
          if (encoder[k]==joint[k].min_enc){
          setactivepage(1-page_number);
          setcolor(15);
          outtextxy(510,150+(k*15),"OPEN");
          setactivepage(page_number);
          outtextxy(510,150+(k*15),"OPEN");}
          else{
          setactivepage(1-page_number);
          setcolor(15);
          outtextxy(510,150+(k*15),"CLOSED");
          setactivepage(page_number);
          outtextxy(510,150+(k*15),"CLOSED");}}
       else{
       setcolor(15);
       display_int(510,150+(k*15),encoder[k]);}}
   else{
       if ((joint[k].type==1)
       &&((old_encoder[k]==joint[k].min_enc)
       ||(old_encoder[k]==joint[k].max_enc))){
          if (old_encoder[k]==joint[k].min_enc){
          setactivepage(1-page_number);
          setcolor(color);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"OPEN");
          setactivepage(page_number);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"OPEN");}
          else{
          setactivepage(1-page_number);
          setcolor(color);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"CLOSED");
          setactivepage(page_number);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"CLOSED");}}
       else{
       setcolor(color);
       display_int(590,150+((k-(Max_Joints/2))*15),old_encoder[k]);}
       old_encoder[k]=encoder[k];
       if ((joint[k].type==1)
       &&((encoder[k]==joint[k].min_enc)
       ||(encoder[k]==joint[k].max_enc))){
          if (encoder[k]==joint[k].min_enc){
          setactivepage(1-page_number);
          setcolor(15);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"OPEN");
          setactivepage(page_number);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"OPEN");}
          else{
          setactivepage(1-page_number);
          setcolor(15);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"CLOSED");
          setactivepage(page_number);
          outtextxy(590,150+((k-(Max_Joints/2))*15),"CLOSED");}}
       else{
       setcolor(15);
       display_int(590,150+((k-(Max_Joints/2))*15),encoder[k]);}}}

show_mouse_cursor();
return;}


int inside_gripper(int ob_num,int joint_num){

/* returns TRUE if object is inside the gripper's range */

int i;

float x_max,x_min;
float y_max,y_min;
float z_max,z_min;

int gr_links[Max_Links];

vertex_3 v1;
vertex_3 v2;

if (object_type[link[ob_num].object]!=1) return FALSE;

if (link[ob_num].object==object_joints[joint_num]) return FALSE;

for (i=0;i<Max_Links;i++)
   gr_links[i]=0;

x_max=-Max_Border-1;
x_min=Max_Border+1;
y_max=-Max_Border-1;
y_min=Max_Border+1;
z_max=-Max_Border-1;
z_min=Max_Border+1;

for (i=0;i<l_num;i++)
   if (joint[joint_num].rot_l[i]>0) gr_links[i]=TRUE;

for (i=0;i<v_num;i++)
   if (gr_links[v_world[i].link]==TRUE){
      v1.x=v_world[i].x;
      v1.y=v_world[i].y;
      v1.z=v_world[i].z;
      if (v1.x>x_max) x_max=v1.x;
      if (v1.x<x_min) x_min=v1.x;
      if (v1.y>y_max) y_max=v1.y;
      if (v1.y<y_min) y_min=v1.y;
      if (v1.z>z_max) z_max=v1.z;
      if (v1.z<z_min) z_min=v1.z;}

for (i=0;i<v_num;i++){
   if (v_world[i].link==ob_num){
      v1.x=v_world[i].x;
      v1.y=v_world[i].y;
      v1.z=v_world[i].z;
      if ((v1.x<=x_max)&&(v1.x>=x_min)
      &&(v1.y<=y_max)&&(v1.y>=y_min)
      &&(v1.z<=z_max)&&(v1.z>=z_min))
          return TRUE;}}

for (i=0;i<e_num;i++){
    if ((v_world[E[i].v1].link==ob_num)
       &&(v_world[E[i].v2].link==ob_num)){
       v1.x=v_world[E[i].v1].x;
       v1.y=v_world[E[i].v1].y;
       v1.z=v_world[E[i].v1].z;
       v2.x=v_world[E[i].v2].x;
       v2.y=v_world[E[i].v2].y;
       v2.z=v_world[E[i].v2].z;
       if ((v1.x>x_max)&&(v2.x<x_min)
       &&(((v1.y>y_min)&&(v2.y<y_max))||((v2.y>y_min)&&(v1.y<y_max)))
       &&(((v1.z>z_min)&&(v2.z<z_max))||((v2.z>z_min)&&(v1.z<z_max))))
       return TRUE;
       if ((v1.y>y_max)&&(v2.y<y_min)
       &&(((v1.x>x_min)&&(v2.x<x_max))||((v2.x>x_min)&&(v1.x<x_max)))
       &&(((v1.z>z_min)&&(v2.z<z_max))||((v2.z>z_min)&&(v1.z<z_max))))
       return TRUE;
       if ((v1.z>z_max)&&(v2.z<z_min)
       &&(((v1.x>x_min)&&(v2.x<x_max))||((v2.x>x_min)&&(v1.x<x_max)))
       &&(((v1.y>y_min)&&(v2.y<y_max))||((v2.y>y_min)&&(v1.y<y_max))))
       return TRUE;}}

return FALSE;}


void compute_object_types(void){

int i;

for (i=0;i<object_num;i++)
   object_type[i]=1;

for (i=0;i<j_num;i++)
  object_type[object_joints[i]]=2;

return;}


int stop_check(char *choice_buffer,int *ch_flag){

int x,y;

if (bioskey(1))
   if (bioskey(0)==283) return TRUE;

if (!new_mouse_position()&&!mouse_left_button()&&!mouse_right_button())
   return FALSE;

x=mouse_x_position();
y=mouse_y_position();
if ((x>=workcell_choice[13].left)&&(x<=workcell_choice[13].right)
     &&(y>=workcell_choice[13].top)&&(y<=workcell_choice[13].bottom)
     &&(*ch_flag==FALSE)){
       hide_mouse_cursor();
       getimage(workcell_choice[13].left,
                workcell_choice[13].top,
                workcell_choice[13].right,
                workcell_choice[13].bottom,choice_buffer);
       putimage(workcell_choice[13].left,
                workcell_choice[13].top,choice_buffer,NOT_PUT);
       setactivepage(1-page_number);
       putimage(workcell_choice[13].left,
                workcell_choice[13].top,choice_buffer,NOT_PUT);
       setactivepage(page_number);
       show_mouse_cursor();
       *ch_flag=TRUE;}

if ((!(x>=workcell_choice[13].left)&&(x<=workcell_choice[13].right)
     &&(y>=workcell_choice[13].top)&&(y<=workcell_choice[13].bottom))
     &&(*ch_flag==TRUE)){
       hide_mouse_cursor();
       putimage(workcell_choice[13].left,
                workcell_choice[13].top,choice_buffer,COPY_PUT);
       setactivepage(1-page_number);
       putimage(workcell_choice[13].left,
                workcell_choice[13].top,choice_buffer,COPY_PUT);
       setactivepage(page_number);
       show_mouse_cursor();
       *ch_flag=FALSE;}

if ((x>=workcell_choice[13].left)&&(x<=workcell_choice[13].right)
     &&(y>=workcell_choice[13].top)&&(y<=workcell_choice[13].bottom)
     &&(*ch_flag==TRUE)&&mouse_left_button())
     return TRUE;

else return FALSE;}
