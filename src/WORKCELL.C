/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    WORKCELL MODULE PART 1: This module includes all functions used
                            to display a workcell, teach points and
                            execute robot programs.                 */


/*-----------------------INCLUDE FILES-----------------------------*/

#include <stdio.h>
#include <graphics.h>
#include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS------------------------*/

int workcell(void);

/*----------------------------FUNCTIONS----------------------------*/

/* WORKCELL FUNCTIONS:                                 */

int workcell (void){

int i,j,k,l,m,n;
int x,y;
int temp;
int inkey;
int choice=0;
int prev_choice=0;
int motor_inc=100;
int loc;
int color=work_color;
int stop_flag=FALSE;
int last_line=0;
int view_flag=FALSE;
int ch_flag;
int anim_flag;
int diff;
int label_pnt;
int ret[10];
int ret_num=0;
int old_j_num;

int last_rotx=0;
int last_roty=0;
int last_rotz=0;
int last_borx=0;
int last_bory=0;
int last_borz=0;
int last_delay=0;

int axes_e[Max_Joints][2];
int axes_v[Max_Joints][4];

int in[8];
int out[8];
int var[26];
int soft[Max_Joints];

int in_gripper[Max_Links];

int axes_flag;
int line_start;
int line_end;

int p_num_temp1=0;
int p_num_temp2;
int p_num_temp3;

program_line prog_temp;

vertex_3 vertex;

char ch_buffer[3000];
char *choice_buffer=ch_buffer;

char key;
char label_name[11];
char fil_nam[25];

l_num=0;
j_num=0;

for (i=0;i<24;i++)
   fil_nam[i]='\0';

for (i=0;i<Max_Points;i++)
   point[i].label[0]='\0';

for (i=0;i<Max_Joints;i++){
   encoder[i]=0;
   old_encoder[i]=0;
   encoder_temp[i]=0;}

for (i=0;i<10;i++)
   ret[i]=0;

v_num=0;
e_num=0;
j_num=0;
l_num=0;
p_num=0;
point_num=0;
prog[0].com=-1;

for (i=0;i<8;i++){
    if (com_flag){
       temp=serial_input_read(i+1);
       if (temp!=ESC_FLAG) in[i]=temp;}
    else in[i]=FALSE;
    out[i]=FALSE;}

for (i=0;i<Max_Links;i++)
   in_gripper[i]=-1;

axes_flag=FALSE;
save_flag=FALSE;

hide_mouse_cursor();
setviewport(1,26,469,348,1);
clearviewport();
setviewport(0,0,H,V,0);
display_menu(15,color,15,workcell_range[0],workcell_menu,num_workcell_menus);
show_mouse_cursor();

input_workcell_commands:

if (choice==-1) choice=prev_choice; else prev_choice=choice;
choice=get_choice(workcell_choice,num_workcell_choices,choice,FALSE);

if ((choice==-1)||(choice==53))
   if (exit_check()){
     if (save_flag){
        enter_file_name("*.PRG");
        write_file_data(3);
        save_flag=FALSE;}
     return -1;}

if ((choice>=0)&&(choice<3)){
   if (save_flag){
      enter_file_name("*.PRG");
      write_file_data(3);
      save_flag=FALSE;}
   return choice;}

if (choice==3){

display_options();
hide_mouse_cursor();
device_calc(0);
display_object(border,0);
if (axes_flag==TRUE) display_joint_axes(0);
show_mouse_cursor();

if (work_color!=color){
   color=work_color;
   display_menu(15,color,15,workcell_range[0],
      workcell_menu,num_workcell_menus);
   display_joint_letters(15);
   update_encoders(color);}}

if (choice==4) display_help(1);

if (choice==5){
   if (save_flag){
      enter_file_name("*.PRG");
      write_file_data(3);
      save_flag=FALSE;}
   display_directory("*.WRK");
   if (filename[0]!='\0')
      strcpy(fil_nam,filename);
   old_j_num=j_num;
   display_joint_letters(color);
   read_file_data(2,0);
   compute_object_types();
   save_flag=FALSE;
   if (j_num<old_j_num)
      display_menu(15,color,15,workcell_range[0],
      workcell_menu,num_workcell_menus);
   display_joint_letters(15);
   for (i=0;i<j_num;i++)
      encoder[i]=0;
   update_encoders(color);}

if (choice==6){
    strcpy(filename,fil_nam);
    read_file_data(2,0);
    compute_object_types();
    for (i=0;i<j_num;i++)
       encoder[i]=0;
    update_encoders(color);
    hide_mouse_cursor();
    setactivepage(1-page_number);
    setcolor(color);
    outtextxy(605,75,"ON");
    setcolor(15);
    outtextxy(605,75,"OFF");
    setactivepage(page_number);
    setcolor(color);
    outtextxy(605,75,"ON");
    setcolor(15);
    outtextxy(605,75,"OFF");
    show_mouse_cursor();
    axes_flag=FALSE;
    stop_flag=FALSE;
    last_rotx=0;
    last_roty=0;
    last_rotz=0;
    last_borx=0;
    last_bory=0;
    last_borz=0;
    last_delay=0;}

if (choice==7){
   if (point_num==Max_Points) display_error(0);
   else if (input_string(point[point_num].label,1,5)){
      for (i=0;i<j_num;i++)
         point[point_num].joint[i]=encoder[i];
      for (i=j_num;i<Max_Joints;i++)
         point[point_num].joint[i]=0;
         point_num++;
         save_flag=TRUE;}}

if (choice==8){
   enter_file_name("*.PRG");
   p_num_temp3=p_num;
   p_num=p_num_temp1;
   write_file_data(3);
   p_num=p_num_temp3;
   save_flag=FALSE;}

if (choice==10){
   if (axes_flag==FALSE){
      link[Max_Links-1].display=TRUE;
      hide_mouse_cursor();
      setactivepage(1-page_number);
      setcolor(color);
      outtextxy(605,75,"OFF");
      setcolor(15);
      outtextxy(605,75,"ON");
      setactivepage(page_number);
      setcolor(color);
      outtextxy(605,75,"OFF");
      setcolor(15);
      outtextxy(605,75,"ON");
      show_mouse_cursor();
      axes_flag=TRUE;}

   else{
      link[Max_Links-1].display=FALSE;
      hide_mouse_cursor();
      setactivepage(1-page_number);
      setcolor(color);
      outtextxy(605,75,"ON");
      setcolor(15);
      outtextxy(605,75,"OFF");
      setactivepage(page_number);
      setcolor(color);
      outtextxy(605,75,"ON");
      setcolor(15);
      outtextxy(605,75,"OFF");
      show_mouse_cursor();
      axes_flag=FALSE;}}


if (choice==11){
   display_directory("*.PRG");
   read_file_data(3,0);
   p_num_temp1=p_num;}


if ((choice==9)||(choice==12)){
    if (choice==9){
       stop_flag=FALSE;
       prog_temp.com=prog[0].com;
       for (i=0;i<Max_Joints;i++)
       prog_temp.joint[i]=prog[0].joint[i];
       p_num_temp2=p_num;
       p_num=1;
       prog[0].com=1;
       for (i=0;i<Max_Joints;i++)
       prog[0].joint[i]=0;}
    if (stop_flag==FALSE){
       for (i=0;i<26;i++)
          var[i]=0;
       for (i=0;i<Max_Joints;i++)
          soft[i]=0;
       ret_num=0;}
    if (stop_flag==TRUE){
       i=last_line;
       stop_flag=FALSE;}
    else i=0;
    ch_flag=FALSE;
    while ((i<p_num)&&(i>=0)){
     if (prog[i].com==0)
       for (j=0;j<j_num;j++)
         encoder_temp[j]=0;
     if ((prog[i].com==1)||(prog[i].com==2)
       ||(prog[i].com==15)||(prog[i].com==17))
       for(j=0;j<j_num;j++)
      encoder_temp[j]=encoder[j];
     if (prog[i].com==17)
       for(j=0;j<j_num;j++)
       prog[i].joint[j]=soft[j];
     if (((prog[i].com>=0)&&(prog[i].com<3))
       ||(prog[i].com==15)||(prog[i].com==17)){
       anim_flag=TRUE;
       while (anim_flag==TRUE){
       if (stop_check(choice_buffer,&ch_flag)) goto stop_program;
       if (sound_flag==TRUE) sound(50);
       anim_flag=FALSE;
       for (j=j_num-1;j>=0;j--){
          if ((prog[i].com==0)||(prog[i].com==1)
          ||(prog[i].com==15)||(prog[i].com==17))
          diff=prog[i].joint[j]-encoder_temp[j];
          if (prog[i].com==2)
          diff=point[prog[i].joint[0]].joint[j]-encoder_temp[j];
          if ((diff>anim_inc)&&(encoder[j]+anim_inc<=joint[j].max_enc)){
           rotate_object(j,joint[j].precision*anim_inc);
           serial_motor_move(j,anim_inc);
           encoder_temp[j]=encoder_temp[j]+anim_inc;
           encoder[j]=encoder[j]+anim_inc;
           if (joint[j].type==1)
              for (k=0;k<l_num;k++){
              if (link[k].display && inside_gripper(k,j)){
                in_gripper[k]=j;
                for (l=0;l<j_num;l++)
                  if (joint[l].rot_j[j]>0)
                     joint[l].rot_l[k]=joint[l].rot_j[j];}}
           anim_flag=TRUE;}
          if ((diff<-anim_inc)&&(encoder[j]-anim_inc>=joint[j].min_enc)){
           rotate_object(j,-joint[j].precision*anim_inc);
           serial_motor_move(j,-anim_inc);
           encoder_temp[j]=encoder_temp[j]-anim_inc;
           encoder[j]=encoder[j]-anim_inc;
           anim_flag=TRUE;
           if (joint[j].type==1)
              for (k=0;k<l_num;k++){
                 if ((in_gripper[k]==j)
                 &&((encoder[j]==joint[j].min_enc)
                 ||(!inside_gripper(k,j)))){
                     in_gripper[k]=-1;
                     for (l=0;l<j_num;l++)
                        joint[l].rot_l[k]=0;}}}
          if ((diff>0)&&(diff<=anim_inc)
           &&(encoder[j]+diff<=joint[j].max_enc)){
           rotate_object(j,joint[j].precision*diff);
           serial_motor_move(j,diff);
           encoder_temp[j]=encoder_temp[j]+diff;
           encoder[j]=encoder[j]+diff;
           if (joint[j].type==1)
              for (k=0;k<l_num;k++){
              if (link[k].display && inside_gripper(k,j)){
                in_gripper[k]=j;
                for (l=0;l<j_num;l++)
                  if (joint[l].rot_j[j]>0)
                     joint[l].rot_l[k]=joint[l].rot_j[j];}}}
          if ((diff<0)&&(diff>=-anim_inc)
           &&(encoder[j]>=joint[j].min_enc)){
           rotate_object(j,joint[j].precision*diff);
           serial_motor_move(j,diff);
           encoder_temp[j]=encoder_temp[j]+diff;
           encoder[j]=encoder[j]+diff;
           if (joint[j].type==1)
              for (k=0;k<l_num;k++){
                 if ((in_gripper[k]==j)&&((encoder[j]==joint[j].min_enc)
                 ||(!inside_gripper(k,j)))){
                     in_gripper[k]=-1;
                     for (l=0;l<j_num;l++)
                        joint[l].rot_l[k]=0;}}}}
       device_calc(0);
       display_object(border,0);
       if (axes_flag==TRUE) display_joint_axes(0);
       update_encoders(color);
       nosound();}}

    if (prog[i].com==3){
     j=prog[i].joint[0];
     if (j>0) i=j-2;
     goto next_statement;}

    if (prog[i].com==4){
       if ((prog[i].joint[0]>0)&&(prog[i].joint[0]<=8)
       &&(in[prog[i].joint[0]-1]==prog[i].joint[1])){
          j=prog[i].joint[2];
          if (j>0) i=j-2;
          goto next_statement;}}

    if (prog[i].com==5){
       if ((prog[i].joint[0]>=0)&&(prog[i].joint[0]<26)){
       if (prog[i].joint[1]==0)
          if (var[prog[i].joint[0]]==prog[i].joint[2]){
          j=prog[i].joint[3];
          if (j>0) i=j-2;
          goto next_statement;}
       if (prog[i].joint[1]==1)
          if (var[prog[i].joint[0]]<prog[i].joint[2]){
          j=prog[i].joint[3];
          if (j>0) i=j-2;
          goto next_statement;}
       if (prog[i].joint[1]==2)
          if (var[prog[i].joint[0]]>prog[i].joint[2]){
          j=prog[i].joint[3];
          if (j>0) i=j-2;
          goto next_statement;}}}

    if ((prog[i].com==6)&&(prog[i].joint[0]>0)&&(prog[i].joint[0]<9)){

      if ((prog[i].joint[1]==TRUE)&&(out[prog[i].joint[0]-1]==FALSE)){
      out[prog[i].joint[0]-1]=TRUE;
      serial_output_set(prog[i].joint[0],ON);
      hide_mouse_cursor();
      if(prog[i].joint[0]<5){
         setcolor(15);
         circle(585,298+15*(prog[i].joint[0]-1),4);
         setfillstyle(1,4);
         floodfill(585,298+15*(prog[i].joint[0]-1),15);
         setactivepage(1-page_number);
         circle(585,298+15*(prog[i].joint[0]-1),4);
         floodfill(585,298+15*(prog[i].joint[0]-1),15);
         setactivepage(page_number);}
      if(prog[i].joint[0]>4){
         setcolor(15);
         circle(615,298+15*(prog[i].joint[0]-5),4);
         setfillstyle(1,4);
         floodfill(615,298+15*(prog[i].joint[0]-5),15);
         setactivepage(1-page_number);
         circle(615,298+15*(prog[i].joint[0]-5),4);
         floodfill(615,298+15*(prog[i].joint[0]-5),15);
         setactivepage(page_number);}
      show_mouse_cursor();}

      else

      if ((prog[i].joint[1]==FALSE)&&(out[prog[i].joint[0]-1]==TRUE)){
      out[prog[i].joint[0]-1]=FALSE;
      serial_output_set(prog[i].joint[0],OFF);
      hide_mouse_cursor();
      if (prog[i].joint[0]<5){
         setcolor(color);
         circle(585,298+15*(prog[i].joint[0]-1),4);
         setfillstyle(1,color);
         floodfill(585,298+15*(prog[i].joint[0]-1),color);
         setactivepage(1-page_number);
         circle(585,298+15*(prog[i].joint[0]-1),4);
         setfillstyle(1,color);
         floodfill(585,298+15*(prog[i].joint[0]-1),color);
         setactivepage(page_number);}
      if (prog[i].joint[0]>4){
         setcolor(color);
         circle(615,298+15*(prog[i].joint[0]-5),4);
         setfillstyle(1,color);
         floodfill(615,298+15*(prog[i].joint[0]-5),color);
         setactivepage(1-page_number);
         circle(615,298+15*(prog[i].joint[0]-5),4);
         setfillstyle(1,color);
         floodfill(615,298+15*(prog[i].joint[0]-5),color);
         setactivepage(page_number);}
      show_mouse_cursor();}}

    if (prog[i].com==7){
     j=prog[i].joint[0];
     if ((j>0)&&(i<=p_num)){
        if (ret_num==9){
           display_error(0);
           stop_flag=TRUE;}
        else{
           ret[ret_num]=i;
           ret_num++;
           i=j-2;}
        goto next_statement;}}

    if (prog[i].com==8){
       if (ret_num>0){
          ret_num--;
          i=ret[ret_num];}
       goto next_statement;}

    if (prog[i].com==9){
       if ((prog[i].joint[0]>0)&&(prog[i].joint[0]<9)
       &&(in[prog[i].joint[0]-1]!=prog[i].joint[1])){

          new_input:

          hide_mouse_cursor();
          setcolor(4);
          rectangle(workcell_choice[prog[i].joint[0]+36].left,
                    workcell_choice[prog[i].joint[0]+36].bottom,
                    workcell_choice[prog[i].joint[0]+36].right,
                    workcell_choice[prog[i].joint[0]+36].top);
          setfillstyle(1,4);
          floodfill(workcell_choice[prog[i].joint[0]+36].left+1,
                    workcell_choice[prog[i].joint[0]+36].top+1,
                    4);
          setcolor(15);
          display_int(workcell_choice[prog[i].joint[0]+36].left-5,
                      workcell_choice[prog[i].joint[0]+36].top+3,
                      prog[i].joint[0]);
          show_mouse_cursor();

          choice=0;
          while (((choice>=0)&&(choice<37))||(choice>44))
             choice=get_choice(workcell_choice,num_workcell_choices,
                         prog[i].joint[0]+36,FALSE);

          if (choice==-1){
              in[prog[i].joint[0]-1]=prog[i].joint[1];
              choice=prog[i].joint[0]+37;}

	  if ((choice>=37)&&(choice<45)&&(!com_flag)){
             if (in[choice-37]==FALSE){
	     in[choice-37]=TRUE;
             hide_mouse_cursor();
             if (choice<41){
                setcolor(15);
                circle(505,298+15*(choice-37),4);
                setfillstyle(1,4);
                floodfill(505,298+15*(choice-37),15);
                setactivepage(1-page_number);
                circle(505,298+15*(choice-37),4);
                floodfill(505,298+15*(choice-37),15);
                setactivepage(page_number);}
             if (choice>40){
                setcolor(15);
                circle(535,298+15*(choice-41),4);
                setfillstyle(1,4);
                floodfill(535,298+15*(choice-41),15);
                setactivepage(1-page_number);
                circle(535,298+15*(choice-41),4);
                floodfill(535,298+15*(choice-41),15);
                setactivepage(page_number);}
             show_mouse_cursor();
             while (mouse_left_button()||mouse_right_button());}
	   else if (!com_flag){
             in[choice-37]=FALSE;
             hide_mouse_cursor();
                if (choice<41){
                   setcolor(color);
                   circle(505,298+15*(choice-37),4);
                   setfillstyle(1,color);
                   floodfill(505,298+15*(choice-37),color);
                   setactivepage(1-page_number);
                   circle(505,298+15*(choice-37),4);
                   setfillstyle(1,color);
                   floodfill(505,298+15*(choice-37),color);
                   setactivepage(page_number);}
                if (choice>40){
                   setcolor(color);
                   circle(535,298+15*(choice-41),4);
                   setfillstyle(1,color);
                   floodfill(535,298+15*(choice-41),color);
                   setactivepage(1-page_number);
                   circle(535,298+15*(choice-41),4);
                   setfillstyle(1,color);
                   floodfill(535,298+15*(choice-41),color);
                   setactivepage(page_number);}
             show_mouse_cursor();
             while (mouse_left_button()||mouse_right_button());}}

       if (com_flag)
	  for (m=0;m<8;m++){
	     temp=serial_input_read(m+1);
	     if (temp!=ESC_FLAG) in[m]=temp;}

       if (in[prog[i].joint[0]-1]!=prog[i].joint[1])
          goto new_input;
       else{
          hide_mouse_cursor();
          setcolor(color);
          rectangle(workcell_choice[prog[i].joint[0]+36].left,
                    workcell_choice[prog[i].joint[0]+36].bottom,
                    workcell_choice[prog[i].joint[0]+36].right,
                    workcell_choice[prog[i].joint[0]+36].top);
          setfillstyle(1,color);
          floodfill(workcell_choice[prog[i].joint[0]+36].left+1,
                    workcell_choice[prog[i].joint[0]+36].top+1,
                    color);
          setcolor(15);
          display_int(workcell_choice[prog[i].joint[0]+36].left-5,
                      workcell_choice[prog[i].joint[0]+36].top+3,
                      prog[i].joint[0]);
          show_mouse_cursor();
          choice=0;}}}

    if (prog[i].com==10){
       if ((prog[i].joint[0]>=0)&&(prog[i].joint[0]<26))
       var[prog[i].joint[0]]=var[prog[i].joint[0]]
          +prog[i].joint[1];}

    if (prog[i].com==11){
       strcpy(filename,fil_nam);
       read_file_data(2,0);
       compute_object_types();
       for (m=0;m<j_num;m++)
	  encoder[m]=0;
       update_encoders(color);
       hide_mouse_cursor();
       setactivepage(1-page_number);
       setcolor(color);
       outtextxy(605,75,"ON");
       setcolor(15);
       outtextxy(605,75,"OFF");
       setactivepage(page_number);
       setcolor(color);
       outtextxy(605,75,"ON");
       setcolor(15);
       outtextxy(605,75,"OFF");
       show_mouse_cursor();
       axes_flag=FALSE;
       stop_flag=FALSE;
       last_rotx=0;
       last_roty=0;
       last_rotz=0;
       last_borx=0;
       last_bory=0;
       last_borz=0;
       last_delay=0;}

    if (prog[i].com==12){

       if (prog[i].joint[0]>0){
       for (k=last_borx;k<prog[i].joint[0];k++)
          if ((border.left+100<Max_Border)&&(border.right+100<Max_Border)){
          border.left=border.left+100;
          border.right=border.right+100;
          device_calc(0);
          display_object(border,0);
          if (axes_flag==TRUE) display_joint_axes(0);
          if (stop_check(choice_buffer,&ch_flag)){
             last_borx=k;
             goto stop_program;}}}

       if (prog[i].joint[0]<0){
       for (k=last_borx;k<-prog[i].joint[0];k++)
          if ((border.left-100>-Max_Border)
          &&(border.right-100>-Max_Border)){
          border.left=border.left-100;
          border.right=border.right-100;
          device_calc(0);
          display_object(border,0);
          if (axes_flag==TRUE) display_joint_axes(0);
          if (stop_check(choice_buffer,&ch_flag)){
             last_borx=k;
             goto stop_program;}}}

       if (prog[i].joint[1]>0){
       for (k=last_bory;k<prog[i].joint[1];k++)
          if ((border.top+100<Max_Border)&&(border.bottom+100<Max_Border)){
          border.top=border.top+100;
          border.bottom=border.bottom+100;
          device_calc(0);
          display_object(border,0);
          if (axes_flag==TRUE) display_joint_axes(0);
          if (stop_check(choice_buffer,&ch_flag)){
             last_bory=k;
             goto stop_program;}}}

       if (prog[i].joint[1]<0){
       for (k=last_bory;k<-prog[i].joint[1];k++)
          if ((border.top-100>-Max_Border)
          &&(border.bottom-100>-Max_Border)){
          border.top=border.top-100;
          border.bottom=border.bottom-100;
                device_calc(0);
          display_object(border,0);
          if (axes_flag==TRUE) display_joint_axes(0);
          if (stop_check(choice_buffer,&ch_flag)){
             last_bory=k;
             goto stop_program;}}}

       if (prog[i].joint[2]>0){
       for (k=last_borz;k<prog[i].joint[2];k++)
          if ((border.top+100<Max_Border)&&(border.bottom-100>-Max_Border)
          &&(border.left-100>-Max_Border)&&(border.right+100<Max_Border)){
             border.top=border.top+100;
             border.bottom=border.bottom-100;
             border.left=border.left-100;
             border.right=border.right+100;
                   device_calc(0);
             display_object(border,0);
             if (axes_flag==TRUE) display_joint_axes(0);
             if (stop_check(choice_buffer,&ch_flag)){
                last_borz=k;
                goto stop_program;}}}

        if (prog[i].joint[2]<0){
       for (k=last_borz;k<-prog[i].joint[2];k++)
          if ((border.top-100>-Max_Border)
          &&(border.top-100>border.bottom+100)
          &&(border.bottom+100<Max_Border)
          &&(border.left+100<border.right-100)
          &&(border.left+100<Max_Border)
          &&(border.right-100>-Max_Border)){
          border.left=border.left+100;
          border.right=border.right-100;
          border.top=border.top-100;
          border.bottom=border.bottom+100;
          device_calc(0);
          display_object(border,0);
          if (axes_flag==TRUE) display_joint_axes(0);
          if (stop_check(choice_buffer,&ch_flag)){
             last_borz=k;
             goto stop_program;}}}}

   if (prog[i].com==13){

      if (prog[i].joint[0]>0)
      for (k=last_rotx;k<prog[i].joint[0];k++){
         rotate_object_x(0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_rotx=k;
            goto stop_program;}}

     if (prog[i].joint[0]<0)
      for (k=last_rotx;k<-prog[i].joint[0];k++){
         rotate_object_x(-0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_rotx=k;
            goto stop_program;}}

     if (prog[i].joint[1]>0)
      for (k=last_roty;k<prog[i].joint[1];k++){
         rotate_object_y(0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_roty=k;
            goto stop_program;}}

     if (prog[i].joint[1]<0)
      for (k=last_roty;k<-prog[i].joint[1];k++){
         rotate_object_y(-0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_roty=k;
            goto stop_program;}}

     if (prog[i].joint[2]>0)
      for (k=last_rotz;k<prog[i].joint[2];k++){
         rotate_object_z(0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_rotz=k;
            goto stop_program;}}

     if (prog[i].joint[2]<0)
      for (k=last_rotz;k<-prog[i].joint[2];k++){
         rotate_object_z(-0.0628318530,FALSE);
         device_calc(0);
         display_object(border,0);
         if (axes_flag==TRUE) display_joint_axes(0);
         if (stop_check(choice_buffer,&ch_flag)){
            last_rotz=k;
            goto stop_program;}}}

   if (prog[i].com==14){
         for (k=last_delay;k<1000;k++){
            delay(prog[i].joint[0]);
            if (stop_check(choice_buffer,&ch_flag)){
               last_delay=k;
               goto stop_program;}}}

   if (prog[i].com==16)
      for (k=0;k<Max_Joints;k++)
      soft[k]=encoder[k];

   if (prog[i].com==18){
       if ((prog[i].joint[0]>=0)&&(prog[i].joint[0]<26))
       var[prog[i].joint[0]]=prog[i].joint[1];}

   if (prog[i].com==19) i=-2;

next_statement:

   if (com_flag){
      for (m=0;m<8;m++){
	 temp=serial_input_read(m+1);
	 if (temp!=ESC_FLAG) in[m]=temp;}
      for (m=0;m<4;m++)
	 if (in[m]){
	    hide_mouse_cursor();
	    setcolor(15);
	    circle(505,298+15*m,4);
	    setfillstyle(1,4);
	    floodfill(505,298+15*m,15);
	    setactivepage(1-page_number);
	    circle(505,298+15*m,4);
	    floodfill(505,298+15*m,15);
	    setactivepage(page_number);
	    show_mouse_cursor();}
	 else{
	    hide_mouse_cursor();
	    setcolor(color);
	    circle(505,298+15*m,4);
	    setfillstyle(1,color);
	    floodfill(505,298+15*m,color);
	    setactivepage(1-page_number);
	    circle(505,298+15*m,4);
	    setfillstyle(1,color);
	    floodfill(505,298+15*m,color);
	    setactivepage(page_number);
	    show_mouse_cursor();}

      for (m=4;m<8;m++)
	 if (in[m]){
	    hide_mouse_cursor();
	    setcolor(15);
	    circle(535,298+15*(m-4),4);
	    setfillstyle(1,4);
	    floodfill(535,298+15*(m-4),15);
	    setactivepage(1-page_number);
	    circle(535,298+15*(m-4),4);
	    floodfill(535,298+15*(m-4),15);
	    setactivepage(page_number);
	    show_mouse_cursor();}
	 else{
	    hide_mouse_cursor();
	    setcolor(color);
	    circle(535,298+15*(m-4),4);
	    setfillstyle(1,color);
	    floodfill(535,298+15*(m-4),color);
	    setactivepage(1-page_number);
	    circle(535,298+15*(m-4),4);
	    setfillstyle(1,color);
	    floodfill(535,298+15*(m-4),color);
	    setactivepage(page_number);
	    show_mouse_cursor();}}

  last_rotx=0;
  last_roty=0;
  last_rotz=0;
  last_borx=0;
  last_bory=0;
  last_borz=0;
  last_delay=0;

  if (stop_check(choice_buffer,&ch_flag)) goto stop_program;

  i++;

  if (ch_flag==TRUE){
     hide_mouse_cursor();
     putimage(workcell_choice[13].left,
           workcell_choice[13].top,choice_buffer,COPY_PUT);
     setactivepage(1-page_number);
     putimage(workcell_choice[13].left,
           workcell_choice[13].top,choice_buffer,COPY_PUT);
     setactivepage(page_number);
     show_mouse_cursor();
     ch_flag=FALSE;}

   continue;

stop_program:

   last_line=i;
   stop_flag=TRUE;
   i=-2;
   if (ch_flag==TRUE){
     hide_mouse_cursor();
     putimage(workcell_choice[13].left,
           workcell_choice[13].top,choice_buffer,COPY_PUT);
     setactivepage(1-page_number);
     putimage(workcell_choice[13].left,
           workcell_choice[13].top,choice_buffer,COPY_PUT);
     setactivepage(page_number);
     show_mouse_cursor();
     ch_flag=FALSE;}}

   if (choice==9){
      p_num=p_num_temp2;
      prog[0].com=prog_temp.com;
      for (i=0;i<Max_Joints;i++)
      prog[0].joint[i]=prog_temp.joint[i];}}

if (choice==14){

     if (mouse_left_button()&&(view_flag==FALSE)){
      view_flag=TRUE;
      hide_mouse_cursor();
      for (i=0;i<2;i++){
         page_number=1-page_number;
         setactivepage(page_number);
         setcolor(color);
         outtextxy(485,120,"WINDOW");
         setcolor(15);
         outtextxy(485,120,"VIEWPOINT");}
      show_mouse_cursor();
      while (mouse_left_button());}

     if (mouse_left_button()&&(view_flag==TRUE)){
      view_flag=FALSE;
      hide_mouse_cursor();
      for (i=0;i<2;i++){
         page_number=1-page_number;
         setactivepage(page_number);
         setcolor(color);
         outtextxy(485,120,"VIEWPOINT");
         setcolor(15);
         outtextxy(485,120,"WINDOW");}
      show_mouse_cursor();
      while (mouse_left_button());}}

if (choice==15){

    if (mouse_left_button()&&(view_flag==FALSE)){
       border.left=border.left+100;
       border.right=border.right+100;}

    if (mouse_right_button()&&(view_flag==FALSE)&&
       (border.left-100>-Max_Border)&&(border.right-100>-Max_Border)){
       border.left=border.left-100;
       border.right=border.right-100;}

    if (mouse_left_button()&&(view_flag==TRUE)){
      rotate_object_x(0.0628318530,FALSE);}

    if (mouse_right_button()&&(view_flag==TRUE)){
      rotate_object_x(-0.0628318530,FALSE);}}

if (choice==16){

     if (mouse_left_button()&&(view_flag==FALSE)){
        border.top=border.top+100;
        border.bottom=border.bottom+100;}

     if (mouse_right_button()&&(view_flag==FALSE)&&
        (border.top-100>-Max_Border)&&(border.bottom-100>-Max_Border)){
        border.top=border.top-100;
        border.bottom=border.bottom-100;}

     if (mouse_left_button()&&(view_flag==TRUE)){
       rotate_object_y(0.0628318530,FALSE);}

     if (mouse_right_button()&&(view_flag==TRUE)){
       rotate_object_y(-0.0628318530,FALSE);}}

if (choice==17){

     if (mouse_left_button()&&(view_flag==FALSE)){
        border.top=border.top+100;
        border.bottom=border.bottom-100;
        border.left=border.left-100;
        border.right=border.right+100;}

     if (mouse_right_button()&&(view_flag==FALSE)
        &&(border.top-100>-Max_Border)
        &&(border.top-100>border.bottom+100)
        &&(border.bottom+100<Max_Border)
        &&(border.left+100<border.right-100)
        &&(border.left+100<Max_Border)
        &&(border.right-100>-Max_Border)){
           border.top=border.top-100;
           border.bottom=border.bottom+100;
           border.left=border.left+100;
           border.right=border.right-100;}

     if (mouse_left_button()&&(view_flag==TRUE)){
        rotate_object_z(0.0628318530,FALSE);}

     if (mouse_right_button()&&(view_flag==TRUE)){
        rotate_object_z(-0.0628318530,FALSE);}}

if (choice==18){

    temp=input_int(motor_inc,21,FALSE);
    if (temp>0){
       setcolor(color);
       hide_mouse_cursor();
       display_int(573,135,motor_inc);
       motor_inc=temp;
       setcolor(15);
       display_int(573,135,motor_inc);
       show_mouse_cursor();}
    else if (temp!=ESC_FLAG) display_error(4);
    while (mouse_right_button());}

if ((choice>=19)&&(choice<37)){

   if (choice<j_num+19){

   loc=choice-19;

   if (mouse_left_button())
      if (joint[loc].max_enc>encoder[loc]){
	 if (joint[loc].max_enc>=encoder[loc]+motor_inc)
	    diff=motor_inc;
	 else diff=joint[loc].max_enc-encoder[loc];
	 rotate_object(loc,joint[loc].precision*diff);
	 serial_motor_move(loc,diff);
	 encoder[loc]=encoder[loc]+diff;
         if (joint[loc].type==1)
            for (i=0;i<l_num;i++)
               if (link[i].display && inside_gripper(i,loc)){
                  in_gripper[i]=loc;
                  for (j=0;j<j_num;j++)
                     if (joint[j].rot_j[loc]>0)
                        joint[j].rot_l[i]=joint[j].rot_j[loc];}
	 diff=0;
	 update_encoders(color);
	 if (sound_flag==TRUE) sound(50);}
      else display_error(7);

   if (mouse_right_button())
      if (joint[loc].min_enc<encoder[loc]){
	 if (joint[loc].min_enc<=encoder[loc]-motor_inc)
	    diff=motor_inc;
	 else diff=encoder[loc]-joint[loc].min_enc;
	 if (joint[loc].type==1)
            for (i=0;i<l_num;i++)
               if ((in_gripper[i]==loc)
		  &&((encoder[loc]-diff==joint[loc].min_enc)
                  ||(!inside_gripper(i,loc)))){
                  in_gripper[i]=-1;
                  for (j=0;j<j_num;j++)
                     joint[j].rot_l[i]=0;}
	 rotate_object(loc,joint[loc].precision*-diff);
	 serial_motor_move(loc,-diff);
	 encoder[loc]=encoder[loc]-diff;
         update_encoders(color);
	 diff=0;
	 if (sound_flag==TRUE) sound(50);}
    else display_error(7);}}

if ((choice>=37)&&(choice<41)&&(!com_flag)){

   if (in[choice-37]==FALSE){
      in[choice-37]=TRUE;
      hide_mouse_cursor();
      setcolor(15);
      circle(505,298+15*(choice-37),4);
      setfillstyle(1,4);
      floodfill(505,298+15*(choice-37),15);
      setactivepage(1-page_number);
      circle(505,298+15*(choice-37),4);
      floodfill(505,298+15*(choice-37),15);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}

   else if (!com_flag){
      in[choice-37]=FALSE;
      hide_mouse_cursor();
      setcolor(color);
      circle(505,298+15*(choice-37),4);
      setfillstyle(1,color);
      floodfill(505,298+15*(choice-37),color);
      setactivepage(1-page_number);
      circle(505,298+15*(choice-37),4);
      setfillstyle(1,color);
      floodfill(505,298+15*(choice-37),color);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}}

if ((choice>=41)&&(choice<45)&&(!com_flag)){

   if (in[choice-37]==FALSE){
      in[choice-37]=TRUE;
      hide_mouse_cursor();
      setcolor(15);
      circle(535,298+15*(choice-41),4);
      setfillstyle(1,4);
      floodfill(535,298+15*(choice-41),15);
      setactivepage(1-page_number);
      circle(535,298+15*(choice-41),4);
      floodfill(535,298+15*(choice-41),15);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}

   else if (!com_flag){
      in[choice-37]=FALSE;
      hide_mouse_cursor();
      setcolor(color);
      circle(535,298+15*(choice-41),4);
      setfillstyle(1,color);
      floodfill(535,298+15*(choice-41),color);
      setactivepage(1-page_number);
      circle(535,298+15*(choice-41),4);
      setfillstyle(1,color);
      floodfill(535,298+15*(choice-41),color);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}}

if ((choice>=45)&&(choice<49)){

   if (out[choice-45]==FALSE){
      out[choice-45]=TRUE;
      serial_output_set(choice-44,ON);
      hide_mouse_cursor();
      setcolor(15);
      circle(585,298+15*(choice-45),4);
      setfillstyle(1,4);
      floodfill(585,298+15*(choice-45),15);
      setactivepage(1-page_number);
      circle(585,298+15*(choice-45),4);
      floodfill(585,298+15*(choice-45),15);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}

   else{
      out[choice-45]=FALSE;
      serial_output_set(choice-44,OFF);
      hide_mouse_cursor();
      setcolor(color);
      circle(585,298+15*(choice-45),4);
      setfillstyle(1,color);
      floodfill(585,298+15*(choice-45),color);
      setactivepage(1-page_number);
      circle(585,298+15*(choice-45),4);
      setfillstyle(1,color);
      floodfill(585,298+15*(choice-45),color);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}}

if ((choice>=49)&&(choice<53)){

   if (out[choice-45]==FALSE){
      out[choice-45]=TRUE;
      serial_output_set(choice-44,ON);
      hide_mouse_cursor();
      setcolor(15);
      circle(615,298+15*(choice-49),4);
      setfillstyle(1,4);
      floodfill(615,298+15*(choice-49),15);
      setactivepage(1-page_number);
      circle(615,298+15*(choice-49),4);
      floodfill(615,298+15*(choice-49),15);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}

   else{
      out[choice-45]=FALSE;
      serial_output_set(choice-44,OFF);
      hide_mouse_cursor();
      setcolor(color);
      circle(615,298+15*(choice-49),4);
      setfillstyle(1,color);
      floodfill(615,298+15*(choice-49),color);
      setactivepage(1-page_number);
      circle(615,298+15*(choice-49),4);
      setfillstyle(1,color);
      floodfill(615,298+15*(choice-49),color);
      setactivepage(page_number);
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}}

if (com_flag){
   for (m=0;m<8;m++){
      temp=serial_input_read(m+1);
      if (temp!=ESC_FLAG) in[m]=temp;}
   for (m=0;m<4;m++)
      if (in[m]){
	 hide_mouse_cursor();
	 setcolor(15);
	 circle(505,298+15*m,4);
	 setfillstyle(1,4);
	 floodfill(505,298+15*m,15);
	 setactivepage(1-page_number);
	 circle(505,298+15*m,4);
	 floodfill(505,298+15*m,15);
	 setactivepage(page_number);
	 show_mouse_cursor();}
      else{
	 hide_mouse_cursor();
	 setcolor(color);
	 circle(505,298+15*m,4);
	 setfillstyle(1,color);
	 floodfill(505,298+15*m,color);
	 setactivepage(1-page_number);
	 circle(505,298+15*m,4);
	 setfillstyle(1,color);
	 floodfill(505,298+15*m,color);
	 setactivepage(page_number);
	 show_mouse_cursor();}

   for (m=4;m<8;m++)
      if (in[m]){
	 hide_mouse_cursor();
	 setcolor(15);
	 circle(535,298+15*(m-4),4);
	 setfillstyle(1,4);
	 floodfill(535,298+15*(m-4),15);
	 setactivepage(1-page_number);
	 circle(535,298+15*(m-4),4);
	 floodfill(535,298+15*(m-4),15);
	 setactivepage(page_number);
	 show_mouse_cursor();}
      else{
	 hide_mouse_cursor();
	 setcolor(color);
	 circle(535,298+15*(m-4),4);
	 setfillstyle(1,color);
	 floodfill(535,298+15*(m-4),color);
	 setactivepage(1-page_number);
	 circle(535,298+15*(m-4),4);
	 setfillstyle(1,color);
	 floodfill(535,298+15*(m-4),color);
	 setactivepage(page_number);
	 show_mouse_cursor();}}

device_calc(0);
display_object(border,0);
if (axes_flag==TRUE) display_joint_axes(0);
show_mouse_cursor();
nosound();

goto input_workcell_commands;}
