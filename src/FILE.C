/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    FILE MODULE: This module includes all functions which are
                 which are involve loading and storing files.      */


/*-----------------------INCLUDE FILES-----------------------------*/

#include <dir.h>
#include <stdio.h>
#include <string.h>
#include <graphics.h>
#include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS--------------------------*/
/* File Functions                                                    */

void initialize_filenames(void);
void store_filenames(char ext[5]);
void enter_file_name(char ext[5]);
void file_name_copy(char *name1,char *name2);
void display_file_directory(char dir[25]);
void read_file_data(int file_type,int read_type);
void save_file_data(int file_type);

/*----------------------------FUNCTIONS----------------------------*/

/* FILE FUNCTIONS:                                                 */

void initialize_filenames(void){

int i;

for (i=0;i<30;i++){

   filename[i]='\0';
   o_name[i]='\0';
   l_name[i]='\0';
   g_name[i]='\0';
   r_name[i]='\0';
   w_name[i]='\0';
   p_name[i]='\0';}

return;}

void store_filenames(char ext[5]){

if ((ext[2]=='O')&&(ext[3]=='B'))
   file_name_copy(o_name,filename);
if ((ext[2]=='L')&&(ext[3]=='N')&&(ext[4]=='K'))
   file_name_copy(l_name,filename);
if ((ext[2]=='G')&&(ext[3]=='R')&&(ext[4]=='P'))
    file_name_copy(g_name,filename);
if ((ext[2]=='W')&&(ext[3]=='R')&&(ext[4]=='K'))
    file_name_copy(w_name,filename);
if ((ext[2]=='R')&&(ext[3]=='O')&&(ext[4]=='B'))
    file_name_copy(r_name,filename);
if ((ext[2]=='P')&&(ext[3]=='R')&&(ext[4]=='G'))
    file_name_copy(p_name,filename);

return;}

void file_name_copy(char name1[30],char name2[30]){

int i=0;

while (name2[i]!='\0'){
   name1[i]=name2[i];
   i++;}

while (i<30){
   name1[i]='\0';
   name2[i]='\0';
   i++;}

return;}

void enter_file_name(char ext[5]){

int i;
int loc;
int x,y;
int inkey=0;
char key;

int ch_flag=FALSE;

char ch_buffer[3000];
char *choice_buffer=NULL;

hide_mouse_cursor();
if (sound_flag==TRUE) sound(800);
setviewport(120,100,370,150,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(120,100,370,150);
setfillstyle(1,9);
floodfill(121,101,15);
nosound();
setcolor(14);

if ((ext[2]=='O')&&(ext[3]=='B')){
   outtextxy(130,110,"SAVE OBJECT NAME:");
   file_name_copy(filename,o_name);}

if ((ext[2]=='L')&&(ext[3]=='N')&&(ext[4]=='K')){
   outtextxy(130,110,"SAVE LINK NAME:");
   file_name_copy(filename,l_name);}

if ((ext[2]=='G')&&(ext[3]=='R')&&(ext[4]=='P')){
   outtextxy(130,110,"SAVE GRIPPER NAME:");
   file_name_copy(filename,g_name);}

if ((ext[2]=='W')&&(ext[3]=='R')&&(ext[4]=='K')){
   outtextxy(130,110,"SAVE WORKCELL NAME:");
   file_name_copy(filename,w_name);}

if ((ext[2]=='R')&&(ext[3]=='O')&&(ext[4]=='B')){
   outtextxy(130,110,"SAVE ROBOT NAME:");
   file_name_copy(filename,r_name);}

if ((ext[2]=='P')&&(ext[3]=='R')&&(ext[4]=='G')){
   outtextxy(130,110,"SAVE PROGRAM NAME:");
   file_name_copy(filename,p_name);}

setcolor(4);
outtextxy(320,110,"<ESC>");
setcolor(15);
show_mouse_cursor();

file_pnt=strlen(filename);

while ((inkey!=7181)&&(inkey!=283)){
     hide_mouse_cursor();
     outtextxy(130,130,filename);
     show_mouse_cursor();
     while ((bioskey(1)==0)&&(!new_mouse_position())&&(inkey!=283))
     if ((mouse_left_button()||mouse_right_button())&&(ch_flag==TRUE)){
        hide_mouse_cursor();
        putimage(315,105,choice_buffer,COPY_PUT);
        show_mouse_cursor();
        inkey=283;}
     if (bioskey(1)!=0){
      while (bioskey(1)) inkey=bioskey(0);
      key=inkey;
      setcolor(9);
      hide_mouse_cursor();
      outtextxy(130,130,filename);
      show_mouse_cursor();
      setcolor(15);
      if ((inkey==3592)&&(file_pnt>0)){
         filename[file_pnt-1]='\0';
         file_pnt--;}
      if ((((key>='A')&&(key<='z'))||((key>='.')&&(key<=':')))
         &&(file_pnt<24)){
           filename[file_pnt]=inkey;
           file_pnt++;}}
      else{
      x=mouse_x_position();
      y=mouse_y_position();
      if ((x>=315)&&(x<=365)&&(y>=105)&&(y<=120)){
         if (ch_flag==FALSE){
            hide_mouse_cursor();
            choice_buffer=ch_buffer;
            getimage(315,105,365,120,choice_buffer);
            putimage(315,105,choice_buffer,NOT_PUT);
            show_mouse_cursor();
            ch_flag=TRUE;}}
      else{
          if ((ch_flag==TRUE)&&(inkey!=283)){
            hide_mouse_cursor();
            putimage(315,105,choice_buffer,COPY_PUT);
            show_mouse_cursor();
            ch_flag=FALSE;}}}}

if (inkey==7181){
   loc=file_pnt;
   for (i=0;i<file_pnt;i++)
      if (filename[i]=='.') loc=i;
   for (i=loc;i<loc+4;i++)
      filename[i]=ext[i-loc+1];
   file_pnt=loc+4;
   filename[file_pnt]='\0';}

if (inkey==283) filename[0]='\0';

store_filenames(ext);

return;}


void display_directory(char dir[5]){

struct ffblk ffblk;

char file_names[16][16];

int choice;
int i;
int done;
int inkey;

for (i=0;i<30;i++)
   filename[i]='\0';

drive_flag=FALSE;

done=findfirst(dir,&ffblk,0);

if (drive_flag){
   display_error(25);
   drive_flag=FALSE;
   return;}

if (done){
   display_error(16);
   return;}

for (i=0;i<9;i++)
   file_names[0][i]='\0';

get_more:

hide_mouse_cursor();

setviewport(100,50,375,220,1);
clearviewport();
setviewport(0,0,H,V,0);
setcolor(15);
rectangle(100,50,375,220);
setfillstyle(1,1);
floodfill(101,51,15);

setcolor(12);
outtextxy(115,60,"DIRECTORY: ");
outtextxy(200,60,dir);
setcolor(15);

i=0;

while ((!done)&&(i<16)){
   strcpy(file_names[i],ffblk.ff_name);
   if (i<8)
      outtextxy(115,80+i*15,file_names[i]);
   else
      outtextxy(250,80+(i-8)*15,file_names[i]);
   done=findnext(&ffblk);
   i++;}

setcolor(12);

if (!done){
   outtextxy(115,205,"<MORE CHOICES>       <ESC>");
   i=17;}

if (done){
   outtextxy(115,205,"                     <ESC>");}

show_mouse_cursor();

choice=get_choice(directory_choice,i+1,1,FALSE);

if (((choice==-2)||(choice==17))&&(!done)) goto get_more;
if (((choice==-2)||(choice==17))&&(done))
   choice=get_choice(directory_choice,i,0,FALSE);

if ((choice==-1)||(choice==0)) filename[0]='\0';
else{
   strcpy(filename,file_names[choice-1]);
   store_filenames(dir);}

while (mouse_left_button()||mouse_right_button());

return;}


void read_file_data(int file_type,int read_type){

FILE *fp;         /* opens a file specified by file_type and
               filename and stores data in known variables */

/* File Types:  0 Object or Link            2 Workcell
                1 Robot or Gripper          3 Program */

/* Read Types:  0 actual  1 temporary */

int i;
char id_tag[50];

if (filename[0]=='\0'){
   hide_mouse_cursor();
   setviewport(100,50,375,220,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   show_mouse_cursor();
   return;}

fp=fopen(filename,"rb");

if (!fp){
   display_error(26);
   return;}

if (file_type==0){
   if (!fgets(id_tag,sizeof("ROBOTSIM OBJECT-LINK FILE"),fp)){
      display_error(26);
      fclose(fp);
      return;}
   if (strcmp(id_tag,"ROBOTSIM OBJECT-LINK FILE")){
      display_error(27);
      fclose(fp);
      return;}}

   if (file_type==1){
   if (!fgets(id_tag,sizeof("ROBOTSIM ROBOT-GRIPPER FILE"),fp)){
      display_error(26);
      fclose(fp);
      return;}
   if (strcmp(id_tag,"ROBOTSIM ROBOT-GRIPPER FILE")){
      display_error(27);
      fclose(fp);
      return;}}

if (file_type==2){
   if (!fgets(id_tag,sizeof("ROBOTSIM WORKCELL FILE"),fp)){
      display_error(26);
      fclose(fp);
      return;}
   if (strcmp(id_tag,"ROBOTSIM WORKCELL FILE")){
      display_error(27);
      fclose(fp);
      return;}}

if (file_type==3){
   if (!fgets(id_tag,sizeof("ROBOTSIM PROGRAM FILE"),fp)){
      display_error(26);
      fclose(fp);
      return;}
   if (strcmp(id_tag,"ROBOTSIM PROGRAM FILE")){
      display_error(27);
      fclose(fp);
      return;}}

if (file_type<3){

   if (read_type==0){

      v_num=getw(fp);
      for (i=0;i<v_num;i++)
	 fread(&v_world[i],sizeof(v_world[i]),1,fp);

      e_num=getw(fp);
      for (i=0;i<e_num;i++)
	 fread(&E[i],sizeof(E[i]),1,fp);

      border.left=getw(fp);
      border.right=getw(fp);
      border.top=getw(fp);
      border.bottom=getw(fp);
      ref=getw(fp);

      if ((file_type==1)||(file_type==2)){
	j_num=getw(fp);
	for (i=0;i<j_num;i++)
	   fread(&joint[i],sizeof(joint[i]),1,fp);

	l_num=getw(fp);
	for (i=0;i<l_num;i++)
	   fread(&link[i],sizeof(link[i]),1,fp);

	fread(ref_vertex,sizeof(ref_vertex),1,fp);
        object_num=getw(fp);
        fread(object_list,sizeof(object_list),1,fp);
	fread(object_joints,sizeof(object_joints),1,fp);}}

   if (read_type==1){
      v_num_temp=getw(fp);
      for (i=0;i<v_num_temp;i++)
	 fread(&v_world_temp[i],sizeof(v_world_temp[i]),1,fp);

      e_num_temp=getw(fp);
      for (i=0;i<e_num_temp;i++)
	 fread(&E_temp[i],sizeof(E_temp[i]),1,fp);

      border_temp.left=getw(fp);
      border_temp.right=getw(fp);
      border_temp.top=getw(fp);
      border_temp.bottom=getw(fp);
      ref=getw(fp);

      if (file_type==1){
	j_num_temp=getw(fp);
	for (i=0;i<j_num_temp;i++)
	   fread(&joint_temp[i],sizeof(joint_temp[i]),1,fp);

	l_num_temp=getw(fp);
	for (i=0;i<l_num_temp;i++)
	   fread(&link_temp[i],sizeof(link_temp[i]),1,fp);}}}

if (file_type==3){
   p_num=getw(fp);
   for (i=0;i<p_num;i++)
      fread(&prog[i],sizeof(prog[i]),1,fp);

   point_num=getw(fp);
   for (i=0;i<point_num;i++)
      fread(&point[i],sizeof(point[i]),1,fp);}

fclose(fp);

return;}


void write_file_data(int file_type){

FILE *fp;         /* opens a file specified by file_type and */
            /* writes data from known global variables */
int choice;
int pnt=0;
int done;
int i;

char test[2];
char file_name[30];
char ext[6];
struct ffblk ffblk;

/* File Types:  0 Object or Link      2 Workcell
                1 Robot or Gripper    3 Program */

if (filename[0]=='\0'){
   hide_mouse_cursor();
   setviewport(120,100,370,150,1);
   clearviewport();
   setviewport(0,0,H,V,0);
   show_mouse_cursor();
   return;}

pnt=strlen(filename);
for (i=pnt;i<30;i++) filename[i]='\0';

ext[0]='*';
ext[1]='.';
ext[2]=filename[pnt-3];
ext[3]=filename[pnt-2];
ext[4]=filename[pnt-1];
ext[5]='\0';

if (ext[3]=='B') filename[pnt-1]='\0';

done=findfirst(ext,&ffblk,0);
while (!done){

   strcpy(file_name,ffblk.ff_name);

   if (!strcmpi(filename,file_name)){

      hide_mouse_cursor();
      if (sound_flag==TRUE) sound(800);
      setviewport(120,100,370,180,1);
      clearviewport();
      setviewport(0,0,H,V,0);
      setcolor(15);
      rectangle(125,120,350,180);
      setfillstyle(1,1);
      floodfill(126,121,15);
      setcolor(15);
      outtextxy(135,135,"OVERWRITE");
      outtextxy(215,135,file_name);
      outtextxy((215+8*pnt),135,"?");
      outtextxy(175,160,"<NO>     <YES>");
      nosound();
      show_mouse_cursor();
      choice=get_choice(exit_choice,num_exit_choices,0,FALSE);
      hide_mouse_cursor();
      setviewport(125,120,350,180,1);
      clearviewport();
      setviewport(0,0,H,V,0);
      show_mouse_cursor();
      if (choice<1) return;}

   done=findnext(&ffblk);}

fp=fopen(filename,"wb");

if (!fp){
   display_error(15);
   return;}

if (file_type==0) fputs("ROBOTSIM OBJECT-LINK FILE",fp);
if (file_type==1) fputs("ROBOTSIM ROBOT-GRIPPER FILE",fp);
if (file_type==2) fputs("ROBOTSIM WORKCELL FILE",fp);
if (file_type==3) fputs("ROBOTSIM PROGRAM FILE",fp);

if (file_type<3){

   if (putw(v_num,fp)==EOF) goto disk_error;
   for (i=0;i<v_num;i++)
      if (fwrite(&v_world[i],sizeof(v_world[i]),1,fp)!=1) goto disk_error;

   if (putw(e_num,fp)==EOF) goto disk_error;
   for (i=0;i<e_num;i++)
      if (fwrite(&E[i],sizeof(E[i]),1,fp)!=1) goto disk_error;

   if (putw(border.left,fp)==EOF) goto disk_error;
   if (putw(border.right,fp)==EOF) goto disk_error;
   if (putw(border.top,fp)==EOF) goto disk_error;
   if (putw(border.bottom,fp)==EOF) goto disk_error;
   if (putw(ref,fp)==EOF) goto disk_error;

   if ((file_type==1)||(file_type==2)){

       if (putw(j_num,fp)==EOF) goto disk_error;
       for (i=0;i<j_num;i++)
	  if (fwrite(&joint[i],sizeof(joint[i]),1,fp)!=1) goto disk_error;

       if (putw(l_num,fp)==EOF) goto disk_error;
       for (i=0;i<l_num;i++)
	  if (fwrite(&link[i],sizeof(link[i]),1,fp)!=1) goto disk_error;

       if (fwrite(ref_vertex,sizeof(ref_vertex),1,fp)!=1) goto disk_error;
       if (putw(object_num,fp)==EOF) goto disk_error;
       if (fwrite(object_list,sizeof(object_list),1,fp)!=1) goto disk_error;
       if (fwrite(object_joints,sizeof(object_joints),1,fp)!=1)
	   goto disk_error;}}

   if (file_type==3){

       if (putw(p_num,fp)==EOF) goto disk_error;
       for (i=0;i<p_num;i++)
	  if (fwrite(&prog[i],sizeof(prog[i]),1,fp)!=1) goto disk_error;

       if (putw(point_num,fp)==EOF) goto disk_error;
       for (i=0;i<point_num;i++)
	  if (fwrite(&point[i],sizeof(point[i]),1,fp)!=1) goto disk_error;}

fclose(fp);

while (mouse_left_button()||mouse_right_button());

hide_mouse_cursor();
setviewport(120,100,370,150,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();

return;

disk_error:

display_error(22);
hide_mouse_cursor();
setviewport(120,100,370,150,1);
clearviewport();
setviewport(0,0,H,V,0);
show_mouse_cursor();
return;}

