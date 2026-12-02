/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.

    DESIGN MODULE PART 1: This module includes functions related to
                          the design of objects, links, grippers,
                          workcells and robots.                    */

/*-----------------------INCLUDE FILES-----------------------------*/

# include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS------------------------*/

int design(void);

/*----------------------------FUNCTIONS----------------------------*/

/* DESIGN FUNCTIONS: */

int design(void){

/* Inputs all commands and performs all actions related to the
   design of objects, links, grippers, robots, and workcells.      */

int choice=5;
int inkey=0;

int mark_flag1=FALSE;
int mark_flag2=FALSE;
int mark_flag3=FALSE;
int sens_flag=FALSE;
int place_flag=FALSE;
int axes_flag=FALSE;
int copy_flag=FALSE;
int move_flag=FALSE;

int mouse_x;
int mouse_y;

int x;
int y;
int z=0;

int dx,dy,dz;

float rot_angle=0.0628318530;

vertex_3 vertex;

range mark;
range mark_world;

int marked_link=-1;

int line_color=15;
int l_color;
int color;

float tx,ty,tz;

int i,j,k,l;

int border_inc=100;
int z_inc=100;

int jnt_num=0;
int link_num=0;
int temp;
int r_flag;
int line_x,line_y;
int line_start,line_end;

int mark_z1;
int mark_z2;

initialize();

if (design_choice==0){

     display_menu(15,des_ob_color,15,design_object_range[0],
            design_object_menu,num_design_object_menus);
     l_num=1;
     line_flag1=TRUE;
     link[0].display=TRUE;
     color=des_ob_color;}

if (design_choice==1){

     display_menu(15,des_link_color,15,design_link_range[0],
            design_link_menu,num_design_link_menus);
     l_num=1;
     line_flag1=TRUE;
     link[0].display=TRUE;
     color=des_link_color;}

if (design_choice==2){

     display_menu(15,des_grip_color,15,design_gripper_range[0],
            design_gripper_menu,num_design_gripper_menus);
     color=des_grip_color;}

if (design_choice==3){
     display_menu(15,des_rob_color,15,design_robot_range[0],
            design_robot_menu,num_design_robot_menus);
     color=des_rob_color;}

if (design_choice==4){

     display_menu(15,des_work_color,15,design_workcell_range[0],
            design_workcell_menu,num_design_workcell_menus);
     mark.left=0;
     color=des_work_color;}

hide_mouse_cursor();

display_int(570,105,border.left);
display_int(570,120,border.right);
display_int(570,135,border.top);
display_int(570,150,border.bottom);

show_mouse_cursor();

input_design_commands:

/* MOVE MOUSE */

mouse_x=mouse_x_position();
mouse_y=mouse_y_position();
if (mouse_x==0) mouse_x=1;
if (mouse_y==349){
   mouse_y=348;
   line_x=mouse_x;
   line_y=mouse_y;}
x=(border.left+((float) mouse_x/470)*abs(border.right-border.left));
y=(border.top-(((float) mouse_y-25)/325)*abs(border.top-border.bottom));

while ((mouse_x<470)&&(mouse_y>25)&&(inkey!=17408)){

   /* LINE DRAW */

   if (new_mouse_position()){
      hide_mouse_cursor();
      if (line_flag1 && line_flag2){
         setcolor(0);
         line(line_x,line_y,mouse_x,mouse_y);}
      setcolor(color);
      display_int(540,50,x);
      display_int(540,60,y);
      display_int(540,70,z);
      mouse_x=mouse_x_position();
      mouse_y=mouse_y_position();
      if (mouse_x==0) mouse_x=1;
      if (mouse_y==349) mouse_y=348;
      x=(border.left+((float) mouse_x/470)*abs(border.right-border.left));
      y=(border.top-(((float) mouse_y-25)/325)*abs(border.top-border.bottom));
      setcolor(15);
      display_int(540,50,x);
      display_int(540,60,y);
      display_int(540,70,z);
      if (line_flag1 && line_flag2 && (mouse_x<470) && (mouse_y>25)){
         setcolor(line_color);
         line(line_x,line_y,mouse_x,mouse_y);}
      show_mouse_cursor();}

    if (mouse_left_button() && line_flag1 && !line_flag2 && !move_flag
       && (design_choice<=1)){
       vertex.x=x;
       vertex.y=y;
       vertex.z=z;
       vertex.link=FALSE;
       line_start=add_to_vertex_list(vertex);
       line_x=mouse_x_position();
       line_y=mouse_y_position();
       line_flag2=TRUE;
       while (mouse_left_button());}

    if (mouse_left_button()&& line_flag1 && !move_flag && !line_flag2
       &&((design_choice==2)||(design_choice==3))){
       if (design_choice==2){
           if (dh_flag==1){
              joint[jnt_num].o1.x=x;
              joint[jnt_num].o1.y=y;
              joint[jnt_num].o1.z=z;
              joint[jnt_num].o1.link=TRUE;}
           if (dh_flag==2){
              joint[jnt_num].o2.x=x;
              joint[jnt_num].o2.y=y;
              joint[jnt_num].o2.z=z;
              joint[jnt_num].o2.link=TRUE;}
           if ((dh_flag==3)||(dh_flag==4)){
              link[0].o.x=x;
              link[0].o.y=y;
              link[0].o.z=z;
              link[0].o.link=TRUE;}}
       if (design_choice==3){
              joint[link_num].o1.x=x;
              joint[link_num].o1.y=y;
              joint[link_num].o1.z=z;
              joint[link_num].o1.link=TRUE;
              link[link_num].o.x=x;
              link[link_num].o.y=y;
              link[link_num].o.z=z;
              link[link_num].o.link=TRUE;}
       line_x=mouse_x_position();
       line_y=mouse_y_position();
       line_flag2=TRUE;
       while (mouse_left_button());}

      if (mouse_left_button()&& line_flag2 && !move_flag
         &&(design_choice<=1)){
         vertex.x=x;
         vertex.y=y;
         vertex.z=z;
         vertex.link=0;
         line_end=add_to_vertex_list(vertex);
         add_to_edge_list(line_start,line_end,line_color);
         save_flag=TRUE;
         line_flag2=FALSE;
         device_calc(z);
         display_object(mark,mark_flag3);
         display_joint_axes(z);
         if (axes_flag) display_axes();
         while (mouse_left_button());}

   if (mouse_left_button() && line_flag2 && !move_flag
      &&((design_choice==2)||(design_choice==3))){
      if (design_choice==2){
         if (dh_flag==1){
            joint[jnt_num].z1.x=x;
            joint[jnt_num].z1.y=y;
            joint[jnt_num].z1.z=z;
            joint[jnt_num].z1.link=TRUE;}
         if (dh_flag==2){
            joint[jnt_num].z2.x=x;
            joint[jnt_num].z2.y=y;
            joint[jnt_num].z2.z=z;
            joint[jnt_num].z2.link=TRUE;}
         if (dh_flag==3){
            link[0].x.x=x;
            link[0].x.y=y;
            link[0].x.z=z;
            link[0].x.link=TRUE;}
         if (dh_flag==4){
            link[0].z.x=x;
            link[0].z.y=y;
            link[0].z.z=z;
            link[0].z.link=TRUE;}}
      if (design_choice==3){
         if (dh_flag==1){
            link[link_num].x.x=x;
            link[link_num].x.y=y;
            link[link_num].x.z=z;
            link[link_num].x.link=TRUE;
            calculate_parameters(link_num);}
         if (dh_flag==2){
            joint[link_num].z1.x=x;
            joint[link_num].z1.y=y;
            joint[link_num].z1.z=z;
            joint[link_num].z1.link=TRUE;
            link[link_num].z.x=x;
            link[link_num].z.y=y;
            link[link_num].z.z=z;
            link[link_num].z.link=TRUE;
            calculate_parameters(link_num);}}
      save_flag=TRUE;
      line_flag1=FALSE;
      line_flag2=FALSE;
      device_calc(z);
      display_object(mark,mark_flag3);
      display_joint_axes(z);
      if (axes_flag) display_axes();
      while (mouse_left_button());
      if (design_choice==2){
         dh_flag=FALSE;
         input_gripper_info(z);}
      else{
         dh_flag=FALSE;
         link_num=input_link_info(link_num,z);}
      device_calc(z);
      display_object(mark,mark_flag3);
      display_joint_axes(z);
      if (axes_flag) display_axes();}

   /* MARK */

   if (mouse_left_button() && mark_flag1){

      mark.left=mouse_x;
      mark.top=mouse_y;
      mark_world.left=x;
      mark_world.top=y;
      mark_z1=z;
      mark_flag1=FALSE;
      mark_flag2=TRUE;
      while (mouse_left_button());}

   if (mouse_left_button() && mark_flag2){

      if (mouse_x>=mark.left){
         mark.right=mouse_x;
         mark_world.right=x;
         mark_z2=z;}
      else{
         mark.right=mark.left;
         mark_world.right=mark_world.left;
         mark.left=mouse_x;
         mark_world.left=x;
         mark_z2=z;}
      if (mouse_y>=mark.top){
         mark.bottom=mouse_y;
         mark_world.bottom=y;
         mark_z2=z;}
      else{
         mark.bottom=mark.top;
         mark_world.bottom=mark_world.top;
         mark.top=mouse_y;
         mark_world.top=y;
         mark_z2=z;}
     if (mark_z1>mark_z2){
           mark_z2=mark_z1;
           mark_z1=z;}
     mark_flag2=FALSE;
     mark_flag3=TRUE;
     device_calc(z);
     display_object(mark,mark_flag3);
     display_joint_axes(z);
     if (axes_flag) display_axes();
     while (mouse_left_button());}

    /* COPY */

    if (mouse_left_button()&&(design_choice<=1)&&copy_flag){

       j=e_num;

       for (i=0;i<j;i++){
       if (inside_mark(v_world[E[i].v1],mark_world)
           &&inside_mark(v_world[E[i].v2],mark_world)
           &&((mark_z1==mark_z2)
           ||((v_world[E[i].v1].z>=mark_z1)
           &&(v_world[E[i].v2].z<=mark_z2)))){
          vertex.x=v_world[E[i].v1].x+x-mark_world.left;
          vertex.y=v_world[E[i].v1].y+y-mark_world.top;
          vertex.z=v_world[E[i].v1].z+z+mark_z1;
          vertex.link=0;
          line_start=add_to_vertex_list(vertex);
          vertex.x=v_world[E[i].v2].x+x-mark_world.left;
          vertex.y=v_world[E[i].v2].y+y-mark_world.top;
          vertex.z=v_world[E[i].v2].z+z+mark_z1;
          vertex.link=0;
          line_end=add_to_vertex_list(vertex);
          add_to_edge_list(line_start,line_end,E[i].color);}}

       copy_flag=FALSE;
       save_flag=TRUE;
       line_flag1=TRUE;
       mark_flag1=FALSE;
       mark_flag2=FALSE;
       mark_flag3=FALSE;
       device_calc(z);
       display_object(mark,mark_flag3);
       display_joint_axes(z);
       if (axes_flag) display_axes();
       while (mouse_left_button());}

    /* MOVE */

    if (mouse_left_button()&&(design_choice<=1) && move_flag ){

       j=v_num;

       for (i=0;i<j;i++){
          if (inside_mark(v_world[i],mark_world)){
             v_world[i].x=v_world[i].x+x-mark_world.left;
             v_world[i].y=v_world[i].y+y-mark_world.top;
             v_world[i].z=v_world[i].z+z+mark_z1;}}

       move_flag=FALSE;
       save_flag=TRUE;
       line_flag1=TRUE;
       mark_flag1=FALSE;
       mark_flag2=FALSE;
       mark_flag3=FALSE;
       for (i=0;i<l_num;i++)
          link[i].display=TRUE;
       device_calc(z);
       display_object(mark,mark_flag3);
       display_joint_axes(z);
       if (axes_flag) display_axes();
       while (mouse_left_button());}

    /* PLACE */

    if (mouse_left_button() && place_flag){

     if (place_flag==1) place_robot(x,y,z);
     if (place_flag==2) place_object(x,y,z);

     save_flag=TRUE;
     place_flag=FALSE;
     device_calc(z);
     display_object(mark,mark_flag3);
     display_joint_axes(z);
     if (axes_flag) display_axes();
     while (mouse_left_button());}

    /* MOUSE SENSITIVITY */

    if (mouse_right_button()&&!sens_flag){
        adjust_mouse_sensitivity(50*mouse_sens);
        sens_flag=TRUE;
        while (mouse_right_button());}

    if (mouse_right_button()&&sens_flag){
        adjust_mouse_sensitivity(mouse_sens);
        sens_flag=FALSE;
        while (mouse_right_button());}

    if (bioskey(1)==283){
       inkey=bioskey(0);
       if (exit_check()){
          save_check(design_choice,save_flag);
          return -1;}
    else{
       device_calc(z);
       display_object(mark,mark_flag3);
       display_joint_axes(z);
       if (axes_flag) display_axes();}}}

adjust_mouse_sensitivity(mouse_sens);
sens_flag=FALSE;
hide_mouse_cursor();
setcolor(color);
display_int(540,50,x);
display_int(540,60,y);
display_int(540,70,z);
setcolor(15);
outtextxy(540,50,"       ");
outtextxy(540,60,"       ");
display_int(540,70,z);

if (design_choice==0){
    if (inkey==17408){
        choice=get_choice(design_object_choice,
                 num_design_object_choices,choice,FALSE);}
    else{
        choice=get_choice(design_object_choice,
                 num_design_object_choices,choice,TRUE);}}

if (design_choice==1){
    if (inkey==17408){
        choice=get_choice(design_link_choice,
                 num_design_link_choices,choice,FALSE);}
    else{
        choice=get_choice(design_link_choice,
                 num_design_link_choices,choice,TRUE);}}

if (design_choice==2){
     if (inkey==17408){
         choice=get_choice(design_gripper_choice,
                num_design_gripper_choices,choice,FALSE);}
     else{
         choice=get_choice(design_gripper_choice,
                num_design_gripper_choices,choice,TRUE);}}

if (design_choice==3){
     if (inkey==17408){
         choice=get_choice(design_robot_choice,
                num_design_robot_choices,choice,FALSE);}
     else{
         choice=get_choice(design_robot_choice,
                num_design_robot_choices,choice,TRUE);}}

if (design_choice==4){
     if (inkey==17408){
        choice=get_choice(design_workcell_choice,
                num_design_workcell_choices,choice,FALSE);}
     else{
   choice=get_choice(design_workcell_choice,
                num_design_workcell_choices,choice,TRUE);}}

if ((choice>=0)&&(choice<3)){

    save_check(design_choice,save_flag);

    hide_mouse_cursor();
    setviewport(1,26,469,348,1);
    clearviewport();
    setviewport(0,0,H,V,0);
    show_mouse_cursor();
    design_choice=0;
    return choice;}

if (choice==3){

   display_options();

   if ((design_choice==0)&&(color!=des_ob_color)){
     display_menu(15,des_ob_color,15,design_object_range[0],
            design_object_menu,num_design_object_menus);
     color=des_ob_color;}

   if ((design_choice==1)&&(color!=des_link_color)){
     color=des_link_color;
     display_menu(15,des_link_color,15,design_link_range[0],
            design_link_menu,num_design_link_menus);
     color=des_link_color;}

   if ((design_choice==2)&&(color!=des_grip_color)){
     display_menu(15,des_grip_color,15,design_gripper_range[0],
            design_gripper_menu,num_design_gripper_menus);
     color=des_grip_color;}

   if ((design_choice==3)&&(color!=des_rob_color)){
     display_menu(15,des_rob_color,15,design_robot_range[0],
            design_robot_menu,num_design_robot_menus);
     color=des_rob_color;}

   if ((design_choice==4)&&(color!=des_work_color)){
     display_menu(15,des_work_color,15,design_workcell_range[0],
            design_workcell_menu,num_design_workcell_menus);
     color=des_work_color;}}

if (choice==4){

   if (design_choice<=1) display_help(7);
   if (design_choice==2) display_help(8);
   if (design_choice==3) display_help(9);
   if (design_choice==4) display_help(10);}

/*------------------------------ EXIT ------------------------------*/

if (((design_choice<2)&&(choice==28))
   ||((design_choice==2)&&(choice==29))
   ||((design_choice>2)&&(choice==26))){
       if (exit_check()){
          save_check(design_choice,save_flag);
          return -1;}}

/*--------------------------BORDER COMMANDS--------------------------*/

if (choice==5){

      hide_mouse_cursor();
      setcolor(color);
      display_int(570,105,border.left);
      display_int(570,120,border.right);
      display_int(570,135,border.top);
      display_int(570,150,border.bottom);

      if (mouse_right_button()){

        if ((border.left-border_inc>-Max_Border)
          &&(border.right+border_inc<Max_Border)
          &&(border.top+border_inc<Max_Border)
          &&(border.bottom-border_inc>-Max_Border)){
             border.left=border.left-border_inc;
             border.right=border.right+border_inc;
             border.top=border.top+border_inc;
             border.bottom=border.bottom-border_inc;}}

      if (mouse_left_button()){

        if ((border.left+border_inc<border.right-border_inc)
          &&(border.right-border_inc>border.left+border_inc)
          &&(border.top-border_inc>border.bottom+border_inc)
          &&(border.bottom+border_inc<border.top-border_inc)){
             border.left=border.left+border_inc;
             border.right=border.right-border_inc;
             border.top=border.top-border_inc;
             border.bottom=border.bottom+border_inc;}}

      setcolor(15);
      display_int(570,105,border.left);
      display_int(570,120,border.right);
      display_int(570,135,border.top);
      display_int(570,150,border.bottom);
      show_mouse_cursor();}

if (choice==6){
   temp=input_int(border_inc,22,FALSE);
   if (temp>0){
       hide_mouse_cursor();
       setcolor(color);
       display_int(597,90,border_inc);
       setcolor(15);
       border_inc=temp;
       display_int(597,90,border_inc);
       show_mouse_cursor();}
    else if (temp!=ESC_FLAG) display_error(4);}

if (choice==7){

   if (mouse_left_button()){
     setcolor(color);
     hide_mouse_cursor();
     display_int(570,105,border.left);
     if (border.left+border_inc<border.right-border_inc)
        border.left=border.left+border_inc;
     setcolor(15);
     display_int(570,105,border.left);
     show_mouse_cursor();}

   if (mouse_right_button()){
     setcolor(color);
     hide_mouse_cursor();
     display_int(570,105,border.left);
     if (border.left-border_inc>-Max_Border)
        border.left=border.left-border_inc;
     setcolor(15);
     display_int(570,105,border.left);
     show_mouse_cursor();}}

if (choice==8){

   if (mouse_left_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,120,border.right);
       if (border.right+border_inc<Max_Border)
       border.right=border.right+border_inc;
       setcolor(15);
       display_int(570,120,border.right);
       show_mouse_cursor();}

   if (mouse_right_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,120,border.right);
       if (border.right-border_inc>border.left+border_inc)
       border.right=border.right-border_inc;
       setcolor(15);
       display_int(570,120,border.right);
       show_mouse_cursor();}}

if (choice==9){

   if (mouse_left_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,135,border.top);
       if (border.top+border_inc<Max_Border)
       border.top=border.top+border_inc;
       setcolor(15);
       display_int(570,135,border.top);
       show_mouse_cursor();}

   if (mouse_right_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,135,border.top);
       if (border.top-border_inc>border.bottom+border_inc)
       border.top=border.top-border_inc;
       setcolor(15);
       display_int(570,135,border.top);
       show_mouse_cursor();}}

if (choice==10){

   if (mouse_left_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,150,border.bottom);
       if (border.bottom-border_inc>-Max_Border)
       border.bottom=border.bottom-border_inc;
       setcolor(15);
       display_int(570,150,border.bottom);
       show_mouse_cursor();}

   if (mouse_right_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(570,150,border.bottom);
       if (border.bottom+border_inc<border.top-border_inc)
       border.bottom=border.bottom+border_inc;
       setcolor(15);
       display_int(570,150,border.bottom);
       show_mouse_cursor();}}

/* ------------------------------- Z POS ------------------------ */

if (choice==11){

  if (mouse_left_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(540,70,z);
       if (z+z_inc<Max_Border)
          z=z+z_inc;
       setcolor(15);
       display_int(540,70,z);
       show_mouse_cursor();}

  if (mouse_right_button()){
       setcolor(color);
       hide_mouse_cursor();
       display_int(540,70,z);
       if (z-z_inc>-Max_Border)
          z=z-z_inc;
       setcolor(15);
       display_int(540,70,z);
       show_mouse_cursor();}}

/* -------------------------------- Z INC ------------------------ */

if (choice==12){
   temp=input_int(z_inc,22,FALSE);
   if (temp>0){
       hide_mouse_cursor();
       setcolor(color);
       display_int(597,177,z_inc);
       setcolor(15);
       z_inc=temp;
       display_int(597,177,z_inc);
       show_mouse_cursor();}
    else if (temp!=ESC_FLAG) display_error(4);}

/*-------------------------------LOAD-------------------------------*/

if ((choice==13)&&(place_flag==FALSE)){

    hide_mouse_cursor();
    setcolor(color);
    display_int(570,105,border.left);
    display_int(570,120,border.right);
    display_int(570,135,border.top);
    display_int(570,150,border.bottom);
    show_mouse_cursor();

    save_check(design_choice,save_flag);

    if (design_choice==0){
       display_directory("*.OB");
       read_file_data(0,0);}

    if (design_choice==1){
       display_directory("*.LNK");
       read_file_data(0,0);}

    if (design_choice==2){
       display_directory("*.GRP");
       read_file_data(1,0);}

    if (design_choice==3){
       display_directory("*.ROB");
       read_file_data(1,0);
       if (l_num==j_num+1) j_num++;}

    if (design_choice==4){
       display_directory("*.WRK");
       read_file_data(2,0);}

    save_flag=FALSE;
    setcolor(15);
    hide_mouse_cursor();
    display_int(570,105,border.left);
    display_int(570,120,border.right);
    display_int(570,135,border.top);
    display_int(570,150,border.bottom);
    show_mouse_cursor();}

/*---------------------------------SAVE-----------------------------*/

if (choice==14&&!place_flag){

       if (design_choice==0){
          enter_file_name("*.OB ");
          ref=find_ref_vertex();
          write_file_data(0);}

       if (design_choice==1){
          enter_file_name("*.LNK ");
          ref=find_ref_vertex();
          write_file_data(0);}

       if (design_choice==2){
          if ((l_num==3)&&(j_num==1)){
             enter_file_name("*.GRP");
             ref=find_ref_vertex();
             write_file_data(1);}
          else{
             if (l_num==3) display_error(12);
             else display_error(17);}}

       if (design_choice==3){
          enter_file_name("*.ROB");
          ref=find_ref_vertex();
          if ((j_num==l_num)&&(j_num>0)) j_num--;
	  write_file_data(1);}

       if (design_choice==4){
          enter_file_name("*.WRK");
          write_file_data(2);}

   save_flag=FALSE;}


/*---------------------------------GET-----------------------------*/

if (choice==15&&!place_flag){

   if (design_choice<=1){

       if (design_choice==0) display_directory("*.OB");
       if (design_choice==1) display_directory("*.LNK");
       read_file_data(0,1);
       if (filename[0]!='\0'){
          save_flag=TRUE;
          if (mark_flag3==TRUE){
             for (i=0;i<v_num_temp;i++){
                v_world_temp[i].x=(((mark_world.right-mark_world.left)*
                     (v_world_temp[i].x-border_temp.left))
                    /(border_temp.right-border_temp.left)
                    +mark_world.left);
                v_world_temp[i].y=(((v_world_temp[i].y-border_temp.bottom)
                    *(mark_world.top-mark_world.bottom))
                    /(border_temp.top-border_temp.bottom)
                    +mark_world.bottom);
                v_world_temp[i].z=(((mark_world.right-mark_world.left)*
                     (v_world_temp[i].z-border_temp.left))
                    /(border_temp.right-border_temp.left)
                    +mark_world.left);}
                mark_flag3=FALSE;}
             for (i=0;i<e_num_temp;i++){
		line_start=add_to_vertex_list(v_world_temp[E_temp[i].v1]);
                line_end=add_to_vertex_list(v_world_temp[E_temp[i].v2]);
                add_to_edge_list(line_start,line_end,E_temp[i].color);}}}

/*-------------------------------JOINT---------------------------------*/

   if (design_choice==2){
      if (l_num==3) input_gripper_info(z);
      else display_error(12);}

   if (design_choice==3){
      if (l_num>0) jnt_num=input_joint_info(jnt_num);
      else display_error(13);}}

/*--------------------------ROBOT AND GRIPPER--------------------------*/

if ((((choice==15)&&(design_choice==4))
   ||((choice==17)&&(design_choice==3)&&(l_num>0)
   &&(joint[j_num-1].type!=1))) && !place_flag){
       if (design_choice==4) display_directory("*.ROB");
       if (design_choice==3) display_directory("*.GRP");
       read_file_data(1,1);
       if ((l_num+l_num_temp>=Max_Links-2)
          ||((v_num+v_num_temp)>=Max_Vertices)
          ||((j_num+j_num_temp)>=Max_Joints)
          ||((e_num+e_num_temp)>=Max_Edges)){
             display_error(0);
             l_num_temp=0;}
       else if (filename[0]!='\0'){
          if (design_choice==4){
             add_robot_links();
             add_robot_joints();
             place_flag=1;
             save_flag=TRUE;}
          else{
             add_robot_links();
             add_gripper_joint();
             add_edges();
             l_num=l_num+l_num_temp;
             l_num_temp=0;
             save_flag=TRUE;}}}

/*----------------------------MARK (OBJECT)------------------------*/

   if ((choice==16)&&!place_flag){

    if (design_choice<=1){

       if (mark_flag3)
          mark_flag3=FALSE;
       else{
          mark_flag1=TRUE;
          mark_flag2=FALSE;
          mark_flag3=FALSE;
          line_flag1=FALSE;}}

/*------------------------------LINK------------------------------*/
     if ((design_choice==3)&&!place_flag)
        link_num=input_link_info(link_num,z);

     if (((design_choice==2)||(design_choice==4))&&!place_flag){
       if (design_choice==2)
          if (l_num<3) display_directory("*.LNK ");
          else{ display_error(14);
                filename[0]='\0';}
       if (design_choice==4) display_directory("*.OB");
       read_file_data(0,1);
       if ((l_num+l_num_temp>=Max_Links-2)
          ||((v_num+v_num_temp)>=Max_Vertices)
          ||((e_num+e_num_temp)>=Max_Edges)) display_error(0);
       else if (filename[0]!='\0'){
          ref_vertex[l_num]=ref+v_num;
          object_list[l_num]=object_num;
          link[l_num].object=object_num;
          object_num++;
          for (i=0;i<v_num_temp;i++)
             v_world_temp[i].link=l_num;
          link[l_num].display=TRUE;
          for (i=0;i<Max_Joints;i++)
             joint[i].rot_l[l_num]=0;
          l_num++;
          if (design_choice==4) place_flag=2;
          if (design_choice==2){
             add_edges();
             save_flag=TRUE;
             device_calc(z);
             display_object(mark,mark_flag3);
             display_joint_axes(z);
             if (axes_flag==TRUE) display_axes();}}}}

/*-------------------------------COLOR--------------------------------*/

if ((choice==17)&&(design_choice<=1)){
  l_color=get_color();
  if (l_color>=0){
     line_color=l_color;
     if (mark_flag3==TRUE){
       for (i=0;i<e_num;i++){
          if (inside_mark(v_world[E[i].v1],mark_world)
           &&inside_mark(v_world[E[i].v2],mark_world))
           E[i].color=l_color;}
       line_flag1=TRUE;
       mark_flag1=FALSE;
       mark_flag2=FALSE;
       mark_flag3=FALSE;}}}

/*----------------------------MARK (ROBOT)----------------------------*/

if  ((((choice==17) && ((design_choice==2)||(design_choice==4))) ||
     ((choice==20) && (design_choice==3)))&&!place_flag){

   if ((mark_flag3==0)&&(object_num!=0)){
       for (i=0;i<l_num;i++){
       link_temp[i].display=link[i].display;
       if (object_list[i]==0) link[i].display=link_temp[i].display;
       else link[i].display=FALSE;}
       marked_object=0;
       mark_flag3=2;}

    else
       if ((mark_flag3==2)&&(object_num!=0)&&(marked_object<object_num-1)){
       for (i=0;i<l_num;i++)
          link[i].display=FALSE;
       marked_object++;
       for (i=0;i<l_num;i++)
          if (object_list[i]==marked_object)
             link[i].display=link_temp[i].display;}
    else
       if ((mark_flag3==2)&&(marked_object>=object_num-1)){
        for (i=0;i<l_num;i++)
           link[i].display=link_temp[i].display;
        mark_flag3=0;}}

/*-------------------------REMOVE (OBJECT)---------------------------*/

if ((choice==18)&&(design_choice<=1)&&!place_flag){
    if (mark_flag3==TRUE){
       for (i=0;i<e_num;i++){
          while ((i<e_num)&&(inside_mark(v_world[E[i].v1],mark_world))
          &&inside_mark(v_world[E[i].v2],mark_world))
             remove_from_edge_list(i);}

       save_flag=TRUE;
       line_flag1=TRUE;
       mark_flag1=FALSE;
       mark_flag2=FALSE;
       mark_flag3=FALSE;}
    else display_error(6);}

/*--------------------------------TABLE------------------------------*/

if ((choice==18)&&(design_choice==3)&&(j_num>0)) display_table();

/*-------------------------------REPLACE-----------------------------*/

if ((((choice==18)&&((design_choice==2)||(design_choice==4)))
   ||((choice==23)&&(design_choice==3)))&&!place_flag){
   if (mark_flag3==2){
       r_flag=FALSE;
       for (i=0;i<j_num;i++)
          if (object_joints[i]==marked_object){
             if ((joint[i].type==1)||(design_choice==4)) r_flag=TRUE;
             i=j_num;}
       if (r_flag){
          if (design_choice==3) display_directory("*.GRP");
          if (design_choice==4) display_directory("*.ROB");
          if (filename[0]!='\0'){
             remove_marked_joints();
             remove_marked_links();
             for (i=0;i<l_num;i++)
                link[i].display=link_temp[i].display;
             read_file_data(1,1);
             if ((l_num+l_num_temp>=Max_Links-2)
                ||((v_num+v_num_temp)>=Max_Vertices)
                ||((e_num+e_num_temp)>=Max_Edges)) display_error(0);
             else{
                if (design_choice==3){
                   add_robot_links();
                   add_gripper_joint();
                   add_edges();
                   l_num=l_num+l_num_temp;
                   l_num_temp=0;}
                if (design_choice==4){
                   add_robot_links();
                   add_robot_joints();
                   place_flag=1;}
                save_flag=TRUE;
                mark_flag3=FALSE;}}}
       else{
          if ((design_choice==2)||(design_choice==3))
             display_directory("*.LNK");
          if (design_choice==4)
             display_directory("*.OB");
          read_file_data(0,1);
          if ((l_num+l_num_temp>=Max_Links-2)
             ||((v_num+v_num_temp)>=Max_Vertices)
             ||((e_num+e_num_temp)>=Max_Edges)) display_error(0);
          else{
             if (filename[0]!='\0'){
                for (i=0;i<e_num;i++)
                   while ((i<e_num)&&(link[v_world[E[i].v1].link].display)){
                      marked_link=v_world[E[i].v1].link;
                      remove_from_edge_list(i);}
                for (i=0;i<v_num_temp;i++)
                   v_world_temp[i].link=marked_link;
                if (design_choice==4){
                   ref_vertex[marked_object]=ref+v_num;
                   place_flag=2;}
                else{
                  for (i=0;i<e_num_temp;i++){
                   line_start=add_to_vertex_list(v_world_temp[E_temp[i].v1]);
                   line_end=add_to_vertex_list(v_world_temp[E_temp[i].v2]);
                   add_to_edge_list(line_start,line_end,E_temp[i].color);}}}
            save_flag=TRUE;
            mark_flag3=FALSE;
            for (i=0;i<l_num;i++)
               link[i].display=link_temp[i].display;}}}

   else display_error(6);}

/*-----------------------------COPY (OBJECT)----------------------------*/

if ((choice==19)&&(design_choice<=1)){
       if (mark_flag3==TRUE){
          if (!copy_flag) copy_flag=TRUE;
          else copy_flag=FALSE;}
       else display_error(6);}

/*----------------------------MOVE (ROBOT)------------------------------*/

if ((((choice==19)&&((design_choice==2)||(design_choice==4)) )||
    ((choice==21)&&(design_choice==3)))&&!place_flag){
       if (mark_flag3==2){
          if (!move_flag){
             for (i=0;i<l_num;i++)
                 link[i].display=link_temp[i].display;
             dx=input_int(0,14,TRUE);
             while (((dx<=-Max_Border)||(dx>=Max_Border))&&(dx!=ESC_FLAG)){
                display_error(4);
                dx=input_int(0,14,TRUE);}
             if (dx==ESC_FLAG) goto escape;
             dy=input_int(0,15,TRUE);
             while (((dy<=-Max_Border)||(dy>=Max_Border))&&(dy!=ESC_FLAG)){
                display_error(4);
                dy=input_int(0,15,TRUE);}
             if (dy==ESC_FLAG) goto escape;
             dz=input_int(0,16,TRUE);
             while (((dz<=-Max_Border)||(dz>=Max_Border))&&(dz!=ESC_FLAG)){
                display_error(4);
                dz=input_int(0,16,TRUE);}
             if (dz==ESC_FLAG) goto escape;
             move_robot(dx,dy,dz);

escape:      mark_flag3=0;
             save_flag=TRUE;
             mark_flag3=FALSE;
             for (i=0;i<l_num;i++)
                link[i].display=link_temp[i].display;
             device_calc(z);
             display_object(mark,mark_flag3);
             display_joint_axes(z);
	     if (axes_flag) display_axes();}
       else move_flag=FALSE;}
   else display_error(6);}

/*-------------------------------MATRIX----------------------------------*/

if ((choice==19)&&(design_choice==3)) display_matrix();

/*------------------------MOVE (OBJECT AND LINK)-------------------------*/

if ((choice==20)&&(design_choice<2)){
   if (mark_flag3){
      dx=input_int(0,14,TRUE);
      while (((dx<=-Max_Border)||(dx>=Max_Border))&&(dx!=ESC_FLAG)){
	 display_error(4);
	 dx=input_int(0,14,TRUE);}
      if (dx==ESC_FLAG) goto exit_move;
      dy=input_int(0,15,TRUE);
      while (((dy<=-Max_Border)||(dy>=Max_Border))&&(dy!=ESC_FLAG)){
	 display_error(4);
	 dy=input_int(0,15,TRUE);}
      if (dy==ESC_FLAG) goto exit_move;
      dz=input_int(0,16,TRUE);
      while (((dz<=-Max_Border)||(dz>=Max_Border))&&(dz!=ESC_FLAG)){
	 display_error(4);
	 dz=input_int(0,16,TRUE);}
      if (dz==ESC_FLAG) goto exit_move;
      for (i=0;i<v_num;i++)
	 if (inside_mark(v_world[i],mark_world)){
	    v_world[i].x=v_world[i].x+dx;
	    v_world[i].y=v_world[i].y+dy;
	    v_world[i].z=v_world[i].z+dz;}
exit_move:
      save_flag=TRUE;
      mark_flag3=FALSE;
      device_calc(z);
      display_object(mark,mark_flag3);
      display_joint_axes(z);
      if (axes_flag) display_axes();
      while (mouse_left_button());}

   else display_error(6);}


/*--------------------------------EDIT-----------------------------------*/

if ((choice==21)&&(design_choice<2)) edit_object();

/*--------------------------------BOX------------------------------------*/

if ((choice==22)&&(design_choice<2)) input_box(line_color);

/*--------------------------REMOVE (ROBOT)-------------------------------*/

if ((((choice==20) && ((design_choice==2)  || (design_choice==4)))
   ||((choice==22) && (design_choice==3))) && !place_flag){

if (mark_flag3==2){

    if ((design_choice==3)||(design_choice==4))
       remove_marked_joints();

    remove_marked_links();

    for (i=0;i<l_num;i++)
       link[i].display=link_temp[i].display;
    save_flag=TRUE;
    mark_flag3=FALSE;}

else display_error(6);}

/*-------------------------------ROTATE-------------------------------*/

if (((choice==23)&&(design_choice<2))
   ||((choice==24)&&(design_choice==2))
   ||((choice==21)&&(design_choice==4))){
      save_flag=TRUE;
      if (mouse_left_button())
         rotate_object_cm(rot_angle,1,mark_flag3);
      if (mouse_right_button())
         rotate_object_cm(-rot_angle,1,mark_flag3);}

if (((choice==24)&&(design_choice<2))
   ||((choice==25)&&(design_choice==2))
   ||((choice==22)&&(design_choice==4))){
      save_flag=TRUE;
      if (mouse_left_button())
         rotate_object_cm(rot_angle,2,mark_flag3);
      if (mouse_right_button())
         rotate_object_cm(-rot_angle,2,mark_flag3);}

if (((choice==25)&&(design_choice<2))
   ||((choice==26)&&(design_choice==2))
   ||((choice==23)&&(design_choice==4))){
      save_flag=TRUE;
      if (mouse_left_button())
         rotate_object_cm(rot_angle,3,mark_flag3);
      if (mouse_right_button())
         rotate_object_cm(-rot_angle,3,mark_flag3);}

/*---------------------------------AXES----------------------------------*/

if (((choice==26)&&(design_choice<2))
  ||((choice==27)&&(design_choice==2))
  ||((choice==24)&&(design_choice>2))){

   if (!axes_flag){
      axes_flag=TRUE;
      hide_mouse_cursor();
      for (i=0;i<2;i++){
         page_number=1-page_number;
         setactivepage(page_number);
         setcolor(color);
         outtextxy(525,325,"OFF");
         setcolor(15);
         outtextxy(525,325,"ON");}
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}

   else{
      axes_flag=FALSE;
      hide_mouse_cursor();
      for (i=0;i<2;i++){
         page_number=1-page_number;
         setactivepage(page_number);
         setcolor(color);
         outtextxy(525,325,"ON");
         setcolor(15);
         outtextxy(525,325,"OFF");}
      show_mouse_cursor();
      while (mouse_left_button()||mouse_right_button());}}

/*---------------------------------CLEAR---------------------------------*/

if (((choice==27)&&(design_choice<2))
  ||((choice==28)&&(design_choice==2))
  ||((choice==25)&&(design_choice>2))){

       save_check(design_choice,save_flag);

       hide_mouse_cursor();
       setviewport(1,26,469,348,1);
       clearviewport();
       setviewport(0,0,H,V,0);
       setcolor(color);
       display_int(570,105,border.left);
       display_int(570,120,border.right);
       display_int(570,135,border.top);
       display_int(570,150,border.bottom);
       display_int(540,70,z);
       show_mouse_cursor();

       initialize();

       hide_mouse_cursor();
       setcolor(15);
       display_int(570,105,border.left);
       display_int(570,120,border.right);
       display_int(570,135,border.top);
       display_int(570,150,border.bottom);
       show_mouse_cursor();

       if (design_choice<=1){
          link[0].display=TRUE;
          line_flag1=TRUE;
          l_num=1;}

       if (design_choice==3){
            for (i=0;i<Max_Joints;i++){
            for (j=i+1;j<Max_Links;j++)
              joint[i].rot_l[j]=1;
            for (j=i+1;j<Max_Joints;j++)
              joint[i].rot_j[j]=1;}}

       z=0;
       line_flag2=FALSE;
       mark_flag1=FALSE;
       mark_flag2=FALSE;
       mark_flag3=FALSE;
       show_mouse_cursor();}

device_calc(z);
display_object(mark,mark_flag3);
display_joint_axes(z);
if (axes_flag==TRUE) display_axes();
inkey=0;

goto input_design_commands;}
