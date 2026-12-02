/*  ROBOTSIM:      COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
			    AND WORKCELL DESIGN.

    MENU PROGRAM:  THIS PROGRAM CALCULATES THE LOCATION OF ALL
			    MENU CHOICES AND STORES THEN IN A FILE NAMED
			    ROBOTSIM.DAT.                                   */


/*-----------------------INCLUDE FILES-----------------------------*/


# include <stdio.h>
# include <dos.h>


/*---------------------CONSTANT DECLARATIONS-----------------------*/

#define TRUE 1
#define FALSE 0

#define H 639
#define V 349

/*-----------------------TYPE DECLARATIONS-------------------------*/


typedef struct {       /* used to define a menu size or */
	int left;         /* a rectangular range of device coordinates */
	int right;
	int top;
	int bottom;}
	range;

typedef struct {      /* command names and locations for each */
	float left;      /* menu choice */
	float bottom;
	char name[30];}
	menu;

/*--------------------VARIABLE DECLARATIONS------------------------*/

char header[1722];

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
int num_directory_choices;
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

/*--------------------FUNCTION DECLARATIONS------------------------*/

void calculate_menu_choices(void);
void calculate_design_choices(void);
void save_menu_data(void);


/*--------------------------MAIN ROUTINE---------------------------*/

main(){

   calculate_menu_choices();
   calculate_design_choices();
   save_menu_data();}


/*----------------------------FUNCTIONS----------------------------*/


void calculate_menu_choices(void){

int i,j;

num_main=6;

main_range[0].left=0;
main_range[0].right=H;
main_range[0].top=0;
main_range[0].bottom=25;

for (i=0;i<num_main;i++)
     main_menu[i].bottom=10;

main_menu[0].left=30;
main_menu[1].left=130;
main_menu[2].left=230;
main_menu[3].left=330;
main_menu[4].left=430;
main_menu[5].left=530;

strcpy(main_menu[0].name," WORKCELL");
strcpy(main_menu[1].name," PROGRAM");
strcpy(main_menu[2].name,"  DESIGN");
strcpy(main_menu[3].name,"  OPTIONS");
strcpy(main_menu[4].name,"   HELP");
strcpy(main_menu[5].name,"   EXIT");

for (i=0;i<num_main;i++){

   main_choice[i].left=25+(i*100);
   main_choice[i].right=115+(i*100);
   main_choice[i].top=3;
   main_choice[i].bottom=22;}

num_exit_choices=2;

exit_choice[0].left=170;
exit_choice[0].top=156;
exit_choice[0].bottom=170;
exit_choice[0].right=215;

exit_choice[1].left=242;
exit_choice[1].top=156;
exit_choice[1].bottom=170;
exit_choice[1].right=290;

num_pull_down[0]=0;
num_pull_down[1]=0;
num_pull_down[2]=5;
num_pull_down[3]=0;
num_pull_down[4]=0;

strcpy(pull_down_menu[2][0].name,"OBJECT");
strcpy(pull_down_menu[2][1].name,"LINK");
strcpy(pull_down_menu[2][2].name,"GRIPPER");
strcpy(pull_down_menu[2][3].name,"ROBOT");
strcpy(pull_down_menu[2][4].name,"WORKCELL");

for (i=0;i<5;i++){

   for (j=0;j<num_pull_down[i];j++){
	 pull_down_menu[i][j].left=25+100*i;
      pull_down_menu[i][j].bottom=35+j*15;
	 pull_down_choice[i][j].left=22+100*i;
	 pull_down_choice[i][j].right=127+100*i;
      pull_down_choice[i][j].top=32+15*j;
      pull_down_choice[i][j].bottom=45+15*j;}

   pull_down_range[i].left=20+100*i;
   pull_down_range[i].right=130+100*i;
   pull_down_range[i].top=30;
   pull_down_range[i].bottom=35+15*num_pull_down[i];}

num_directory_choices=18;

directory_choice[0].left=245;
directory_choice[0].right=370;
directory_choice[0].top=201;
directory_choice[0].bottom=215;

for (i=1;i<9;i++){
   directory_choice[i].left=105;
   directory_choice[i].right=230;
   directory_choice[i].top=76+(i-1)*15;
   directory_choice[i].bottom=90+(i-1)*15;}

for (i=9;i<17;i++){
   directory_choice[i].left=245;
   directory_choice[i].right=370;
   directory_choice[i].top=76+(i-9)*15;
   directory_choice[i].bottom=90+(i-9)*15;}

directory_choice[17].left=105;
directory_choice[17].right=230;
directory_choice[17].top=201;
directory_choice[17].bottom=215;

color_range[0].left=100;
color_range[0].right=370;
color_range[0].top=80;
color_range[0].bottom=240;

num_color_choices=17;

for (i=0;i<8;i++){
   color_choice[i].left=125;
   color_choice[i].right=215;
   color_choice[i].top=112+i*15;
   color_choice[i].bottom=125+i*15;

   color_choice[i+8].left=245;
   color_choice[i+8].right=360;
   color_choice[i+8].top=112+i*15;
   color_choice[i+8].bottom=125+i*15;}

color_choice[16].left=255;
color_choice[16].right=345;
color_choice[16].top=87;
color_choice[16].bottom=100;

num_color_menus=9;

strcpy(color_menu[0].name,"CHOOSE COLOR:");
color_menu[0].left=130;
color_menu[0].bottom=90;

strcpy(color_menu[1].name,"BLACK          DARK GRAY");
color_menu[1].left=130;
color_menu[1].bottom=115;

strcpy(color_menu[2].name,"BLUE           LIGHT BLUE");
color_menu[2].left=130;
color_menu[2].bottom=130;

strcpy(color_menu[3].name,"GREEN          LIGHT GREEN");
color_menu[3].left=130;
color_menu[3].bottom=145;

strcpy(color_menu[4].name,"CYAN           LIGHT CYAN");
color_menu[4].left=130;
color_menu[4].bottom=160;

strcpy(color_menu[5].name,"RED            LIGHT RED");
color_menu[5].left=130;
color_menu[5].bottom=175;

strcpy(color_menu[6].name,"MAGENTA        LIGHT MAGENTA");
color_menu[6].left=130;
color_menu[6].bottom=190;

strcpy(color_menu[7].name,"BROWN          YELLOW");
color_menu[7].left=130;
color_menu[7].bottom=205;

strcpy(color_menu[8].name,"LIGHT GRAY     WHITE");
color_menu[8].left=130;
color_menu[8].bottom=220;

num_edit_choices=133;

edit_choice[0].top=37;
edit_choice[0].bottom=50;
edit_choice[0].left=18;
edit_choice[0].right=60;

edit_choice[1].top=37;
edit_choice[1].bottom=50;
edit_choice[1].left=68;
edit_choice[1].right=123;

edit_choice[2].top=37;
edit_choice[2].bottom=50;
edit_choice[2].left=125;
edit_choice[2].right=190;

edit_choice[3].top=37;
edit_choice[3].bottom=50;
edit_choice[3].left=196;
edit_choice[3].right=240;

edit_choice[4].top=37;
edit_choice[4].bottom=50;
edit_choice[4].left=244;
edit_choice[4].right=310;

edit_choice[5].top=37;
edit_choice[5].bottom=50;
edit_choice[5].left=316;
edit_choice[5].right=395;

edit_choice[6].top=37;
edit_choice[6].bottom=50;
edit_choice[6].left=406;
edit_choice[6].right=452;

for (i=1;i<19;i++){
   for (j=0;j<3;j++){
	 edit_choice[i*7+j].top=57+(i*15);
	 edit_choice[i*7+j].bottom=70+(i*15);
	 edit_choice[i*7+j].left=20+j*50;
	 edit_choice[i*7+j].right=65+j*50;}
   for (j=3;j<6;j++){
	 edit_choice[i*7+j].top=57+(i*15);
	 edit_choice[i*7+j].bottom=70+(i*15);
	 edit_choice[i*7+j].left=45+j*50;
	 edit_choice[i*7+j].right=90+j*50;}
  edit_choice[i*7+6].top=57+(i*15);
  edit_choice[i*7+6].bottom=70+(i*15);
  edit_choice[i*7+6].left=348;
  edit_choice[i*7+6].right=460;}

workcell_range[0].top=25;
workcell_range[0].bottom=V;
workcell_range[0].left=470;
workcell_range[0].right=H;

num_workcell_choices=54;

for (i=0;i<5;i++){

   workcell_choice[i].left=main_choice[i].left;
   workcell_choice[i].right=main_choice[i].right;
   workcell_choice[i].top=main_choice[i].top;
   workcell_choice[i].bottom=main_choice[i].bottom;}

workcell_choice[5].left=480;
workcell_choice[5].right=535;
workcell_choice[5].top=42;
workcell_choice[5].bottom=55;

workcell_choice[6].left=560;
workcell_choice[6].right=610;
workcell_choice[6].top=42;
workcell_choice[6].bottom=55;

workcell_choice[7].left=480;
workcell_choice[7].right=535;
workcell_choice[7].top=57;
workcell_choice[7].bottom=70;

workcell_choice[8].left=560;
workcell_choice[8].right=610;
workcell_choice[8].top=57;
workcell_choice[8].bottom=70;

workcell_choice[9].left=480;
workcell_choice[9].right=555;
workcell_choice[9].top=72;
workcell_choice[9].bottom=85;

workcell_choice[10].left=560;
workcell_choice[10].right=600;
workcell_choice[10].top=72;
workcell_choice[10].bottom=85;

workcell_choice[11].left=480;
workcell_choice[11].right=520;
workcell_choice[11].top=102;
workcell_choice[11].bottom=115;

workcell_choice[12].left=535;
workcell_choice[12].right=570;
workcell_choice[12].top=102;
workcell_choice[12].bottom=115;

workcell_choice[13].left=585;
workcell_choice[13].right=625;
workcell_choice[13].top=102;
workcell_choice[13].bottom=115;

workcell_choice[14].left=480;
workcell_choice[14].right=555;
workcell_choice[14].top=117;
workcell_choice[14].bottom=130;

workcell_choice[15].left=560;
workcell_choice[15].right=575;
workcell_choice[15].top=117;
workcell_choice[15].bottom=130;

workcell_choice[16].left=585;
workcell_choice[16].right=600;
workcell_choice[16].top=117;
workcell_choice[16].bottom=130;

workcell_choice[17].left=610;
workcell_choice[17].right=625;
workcell_choice[17].top=117;
workcell_choice[17].bottom=130;

workcell_choice[18].left=480;
workcell_choice[18].right=575;
workcell_choice[18].top=132;
workcell_choice[18].bottom=145;

for (i=19;i<28;i++){

   workcell_choice[i].left=480;
   workcell_choice[i].right=498;
   workcell_choice[i].top=147+(i-19)*15;
   workcell_choice[i].bottom=159+(i-19)*15;}

for (i=28;i<37;i++){

   workcell_choice[i].left=560;
   workcell_choice[i].right=578;
   workcell_choice[i].top=147+(i-28)*15;
   workcell_choice[i].bottom=159+(i-28)*15;}

for (i=37;i<41;i++){

   workcell_choice[i].left=482;
   workcell_choice[i].right=496;
   workcell_choice[i].top=292+(i-37)*15;
   workcell_choice[i].bottom=303+(i-37)*15;}

for (i=41;i<45;i++){

   workcell_choice[i].left=514;
   workcell_choice[i].right=528;
   workcell_choice[i].top=292+(i-41)*15;
   workcell_choice[i].bottom=303+(i-41)*15;}

for (i=45;i<49;i++){

   workcell_choice[i].left=562;
   workcell_choice[i].right=576;
   workcell_choice[i].top=292+(i-45)*15;
   workcell_choice[i].bottom=303+(i-45)*15;}

for (i=49;i<53;i++){

   workcell_choice[i].left=592;
   workcell_choice[i].right=606;
   workcell_choice[i].top=292+(i-49)*15;
   workcell_choice[i].bottom=303+(i-49)*15;}

workcell_choice[53].left=520;
workcell_choice[53].right=620;
workcell_choice[53].top=3;
workcell_choice[53].bottom=22;

num_workcell_menus=13;

strcpy(workcell_menu[0].name,"    WORKCELL");
workcell_menu[0].left=485;
workcell_menu[0].bottom=30;

strcpy(workcell_menu[1].name,"LOAD      RESET");
workcell_menu[1].left=485;
workcell_menu[1].bottom=45;

strcpy(workcell_menu[2].name,"TEACH     SAVE");
workcell_menu[2].left=485;
workcell_menu[2].bottom=60;

strcpy(workcell_menu[3].name,"HARDHOME  AXES OFF");
workcell_menu[3].left=485;
workcell_menu[3].bottom=75;

strcpy(workcell_menu[4].name,"     PROGRAM");
workcell_menu[4].left=485;
workcell_menu[4].bottom=90;

strcpy(workcell_menu[5].name,"LOAD   RUN   STOP");
workcell_menu[5].left=485;
workcell_menu[5].bottom=105;

strcpy(workcell_menu[6].name,"WINDOW    X  Y  Z ");
workcell_menu[6].left=485;
workcell_menu[6].bottom=120;

strcpy(workcell_menu[7].name,"MOTOR INC = 100");
workcell_menu[7].left=485;
workcell_menu[7].bottom=135;

strcpy(workcell_menu[8].name,"INPUTS    OUTPUTS");
workcell_menu[8].left=485;
workcell_menu[8].bottom=283;

strcpy(workcell_menu[9].name,"1   5     1   5");
workcell_menu[9].left=485;
workcell_menu[9].bottom=295;

strcpy(workcell_menu[10].name,"2   6     2   6");
workcell_menu[10].left=485;
workcell_menu[10].bottom=310;

strcpy(workcell_menu[11].name,"3   7     3   7");
workcell_menu[11].left=485;
workcell_menu[11].bottom=325;

strcpy(workcell_menu[12].name,"4   8     4   8");
workcell_menu[12].left=485;
workcell_menu[12].bottom=340;

program_range[0].top=25;
program_range[0].bottom=V;
program_range[0].left=470;
program_range[0].right=H;

num_program_choices=20;

for (i=0;i<5;i++){

   program_choice[i].left=main_choice[i].left;
   program_choice[i].right=main_choice[i].right;
   program_choice[i].top=main_choice[i].top;
   program_choice[i].bottom=main_choice[i].bottom;}

for (i=5;i<19;i++){

   program_choice[i].left=480;
   program_choice[i].right=625;
   program_choice[i].top=60+(i-5)*20;
   program_choice[i].bottom=75+(i-5)*20;}

program_choice[19].left=520;
program_choice[19].right=620;
program_choice[19].top=3;
program_choice[19].bottom=22;

num_program_menus=15;

strcpy(program_menu[0].name,"     PROGRAM");
program_menu[0].left=485;
program_menu[0].bottom=35;

strcpy(program_menu[1].name,"LOAD");
program_menu[1].left=485;
program_menu[1].bottom=65;

strcpy(program_menu[2].name,"SAVE");
program_menu[2].left=485;
program_menu[2].bottom=85;

strcpy(program_menu[3].name,"EDIT PROGRAM");
program_menu[3].left=485;
program_menu[3].bottom=105;

strcpy(program_menu[4].name,"NEW");
program_menu[4].left=485;
program_menu[4].bottom=125;

strcpy(program_menu[5].name,"APPEND");
program_menu[5].left=485;
program_menu[5].bottom=145;

strcpy(program_menu[6].name,"MARK");
program_menu[6].left=485;
program_menu[6].bottom=165;

strcpy(program_menu[7].name,"COPY");
program_menu[7].left=485;
program_menu[7].bottom=185;

strcpy(program_menu[8].name,"MOVE");
program_menu[8].left=485;
program_menu[8].bottom=205;

strcpy(program_menu[9].name,"INSERT");
program_menu[9].left=485;
program_menu[9].bottom=225;

strcpy(program_menu[10].name,"DELETE");
program_menu[10].left=485;
program_menu[10].bottom=245;

strcpy(program_menu[11].name,"PAGE UP");
program_menu[11].left=485;
program_menu[11].bottom=265;

strcpy(program_menu[12].name,"PAGE DOWN");
program_menu[12].left=485;
program_menu[12].bottom=285;

strcpy(program_menu[13].name,"PAGE LEFT");
program_menu[13].left=485;
program_menu[13].bottom=305;

strcpy(program_menu[14].name,"PAGE RIGHT");
program_menu[14].left=485;
program_menu[14].bottom=325;

com_range[0].left=100;
com_range[0].right=370;
com_range[0].top=80;
com_range[0].bottom=275;

num_com_choices=21;

for (i=0;i<10;i++){
   com_choice[i].left=125;
   com_choice[i].right=215;
   com_choice[i].top=112+i*15;
   com_choice[i].bottom=125+i*15;

   com_choice[i+10].left=245;
   com_choice[i+10].right=360;
   com_choice[i+10].top=112+i*15;
   com_choice[i+10].bottom=125+i*15;}

com_choice[20].left=255;
com_choice[20].right=345;
com_choice[20].top=87;
com_choice[20].bottom=100;

num_com_menus=11;

strcpy(com_menu[0].name,"CHOOSE COMMAND:");
com_menu[0].left=130;
com_menu[0].bottom=90;

strcpy(com_menu[1].name,"MOVE           ADD");
com_menu[1].left=130;
com_menu[1].bottom=115;

strcpy(com_menu[2].name,"MOVETO         RESET");
com_menu[2].left=130;
com_menu[2].bottom=130;

strcpy(com_menu[3].name,"MOVEP          WINDOW");
com_menu[3].left=130;
com_menu[3].bottom=145;

strcpy(com_menu[4].name,"GOTO           VIEW");
com_menu[4].left=130;
com_menu[4].bottom=160;

strcpy(com_menu[5].name,"JMPIN          DELAY");
com_menu[5].left=130;
com_menu[5].bottom=175;

strcpy(com_menu[6].name,"JMPVAR         HRDHOME");
com_menu[6].left=130;
com_menu[6].bottom=190;

strcpy(com_menu[7].name,"OUTSIG         SETSOFT");
com_menu[7].left=130;
com_menu[7].bottom=205;

strcpy(com_menu[8].name,"GOSUB          GOSOFT");
com_menu[8].left=130;
com_menu[8].bottom=220;

strcpy(com_menu[9].name,"RETURN         SET");
com_menu[9].left=130;
com_menu[9].bottom=235;

strcpy(com_menu[10].name,"WAITFOR        END");
com_menu[10].left=130;
com_menu[10].bottom=250;

num_var_choices=27;

for (i=0;i<5;i++){
   var_choice[i].left=125;
   var_choice[i].right=145;
   var_choice[i].top=112+i*15;
   var_choice[i].bottom=125+i*15;

   var_choice[i+5].left=165;
   var_choice[i+5].right=185;
   var_choice[i+5].top=112+i*15;
   var_choice[i+5].bottom=125+i*15;

   var_choice[i+10].left=205;
   var_choice[i+10].right=225;
   var_choice[i+10].top=112+i*15;
   var_choice[i+10].bottom=125+i*15;

   var_choice[i+15].left=245;
   var_choice[i+15].right=265;
   var_choice[i+15].top=112+i*15;
   var_choice[i+15].bottom=125+i*15;

   var_choice[i+20].left=285;
   var_choice[i+20].right=305;
   var_choice[i+20].top=112+i*15;
   var_choice[i+20].bottom=125+i*15;}

var_choice[25].left=325;
var_choice[25].right=345;
var_choice[25].top=112;
var_choice[25].bottom=125;

var_choice[26].left=305;
var_choice[26].right=355;
var_choice[26].top=87;
var_choice[26].bottom=100;

num_joint_choices=8;

joint_choice[0].left=320;
joint_choice[0].right=370;
joint_choice[0].top=57;
joint_choice[0].bottom=69;

joint_choice[1].left=90;
joint_choice[1].right=220;
joint_choice[1].top=57;
joint_choice[1].bottom=69;

joint_choice[2].left=90;
joint_choice[2].right=200;
joint_choice[2].top=77;
joint_choice[2].bottom=89;

joint_choice[3].left=90;
joint_choice[3].right=200;
joint_choice[3].top=92;
joint_choice[3].bottom=104;

joint_choice[4].left=90;
joint_choice[4].right=200;
joint_choice[4].top=107;
joint_choice[4].bottom=119;

joint_choice[5].left=90;
joint_choice[5].right=250;
joint_choice[5].top=122;
joint_choice[5].bottom=134;

joint_choice[6].left=90;
joint_choice[6].right=250;
joint_choice[6].top=137;
joint_choice[6].bottom=149;

joint_choice[7].left=90;
joint_choice[7].right=250;
joint_choice[7].top=152;
joint_choice[7].bottom=164;

num_link_choices=17;

link_choice[0].left=320;
link_choice[0].right=370;
link_choice[0].top=57;
link_choice[0].bottom=69;

link_choice[1].left=90;
link_choice[1].right=220;
link_choice[1].top=57;
link_choice[1].bottom=69;

link_choice[2].left=90;
link_choice[2].right=160;
link_choice[2].top=97;
link_choice[2].bottom=114;

for (i=3;i<6;i++){
   link_choice[i].left=87+(i-3)*50;
   link_choice[i].right=133+(i-3)*50;
   link_choice[i].top=117;
   link_choice[i].bottom=129;}

for (i=6;i<9;i++){
   link_choice[i].left=247+(i-6)*50;
   link_choice[i].right=293+(i-6)*50;
   link_choice[i].top=117;
   link_choice[i].bottom=129;}

link_choice[9].left=90;
link_choice[9].right=160;
link_choice[9].top=142;
link_choice[9].bottom=159;

for (i=10;i<13;i++){
   link_choice[i].left=87+(i-10)*50;
   link_choice[i].right=133+(i-10)*50;
   link_choice[i].top=162;
   link_choice[i].bottom=174;}

for (i=13;i<16;i++){
   link_choice[i].left=247+(i-13)*50;
   link_choice[i].right=293+(i-13)*50;
   link_choice[i].top=162;
   link_choice[i].bottom=174;}

link_choice[16].left=90;
link_choice[16].right=240;
link_choice[16].top=77;
link_choice[16].bottom=89;

num_gripper_choices=33;

gripper_choice[0].left=320;
gripper_choice[0].right=370;
gripper_choice[0].top=57;
gripper_choice[0].bottom=69;

gripper_choice[1].left=90;
gripper_choice[1].right=200;
gripper_choice[1].top=77;
gripper_choice[1].bottom=89;

gripper_choice[2].left=90;
gripper_choice[2].right=200;
gripper_choice[2].top=92;
gripper_choice[2].bottom=104;

gripper_choice[3].left=90;
gripper_choice[3].right=250;
gripper_choice[3].top=107;
gripper_choice[3].bottom=119;

gripper_choice[4].left=90;
gripper_choice[4].right=250;
gripper_choice[4].top=122;
gripper_choice[4].bottom=134;

gripper_choice[5].left=90;
gripper_choice[5].right=163;
gripper_choice[5].top=147;
gripper_choice[5].bottom=159;

for (i=6;i<9;i++){
   gripper_choice[i].left=87+(i-6)*50;
   gripper_choice[i].right=133+(i-6)*50;
   gripper_choice[i].top=162;
   gripper_choice[i].bottom=174;}

for (i=9;i<12;i++){
   gripper_choice[i].left=247+(i-9)*50;
   gripper_choice[i].right=293+(i-9)*50;
   gripper_choice[i].top=162;
   gripper_choice[i].bottom=174;}

gripper_choice[12].left=90;
gripper_choice[12].right=163;
gripper_choice[12].top=177;
gripper_choice[12].bottom=189;

for (i=13;i<16;i++){
   gripper_choice[i].left=87+(i-13)*50;
   gripper_choice[i].right=133+(i-13)*50;
   gripper_choice[i].top=192;
   gripper_choice[i].bottom=204;}

for (i=16;i<19;i++){
   gripper_choice[i].left=247+(i-16)*50;
   gripper_choice[i].right=293+(i-16)*50;
   gripper_choice[i].top=192;
   gripper_choice[i].bottom=204;}

gripper_choice[19].left=90;
gripper_choice[19].right=143;
gripper_choice[19].top=207;
gripper_choice[19].bottom=219;

for (i=20;i<23;i++){
   gripper_choice[i].left=87+(i-20)*50;
   gripper_choice[i].right=133+(i-20)*50;
   gripper_choice[i].top=222;
   gripper_choice[i].bottom=234;}

for (i=23;i<26;i++){
   gripper_choice[i].left=247+(i-23)*50;
   gripper_choice[i].right=293+(i-23)*50;
   gripper_choice[i].top=222;
   gripper_choice[i].bottom=234;}

gripper_choice[26].left=90;
gripper_choice[26].right=163;
gripper_choice[26].top=237;
gripper_choice[26].bottom=249;

for (i=27;i<30;i++){
   gripper_choice[i].left=87+(i-27)*50;
   gripper_choice[i].right=133+(i-27)*50;
   gripper_choice[i].top=252;
   gripper_choice[i].bottom=264;}

for (i=30;i<33;i++){
   gripper_choice[i].left=247+(i-30)*50;
   gripper_choice[i].right=293+(i-30)*50;
   gripper_choice[i].top=252;
   gripper_choice[i].bottom=264;}

num_matrix_choices=21;

matrix_choice[0].left=377;
matrix_choice[0].right=422;
matrix_choice[0].top=47;
matrix_choice[0].bottom=59;

matrix_choice[1].left=58;
matrix_choice[1].right=84;
matrix_choice[1].top=127;
matrix_choice[1].bottom=139;

matrix_choice[2].left=58;
matrix_choice[2].right=84;
matrix_choice[2].top=107;
matrix_choice[2].bottom=119;

for (i=0;i<18;i++){
   matrix_choice[i+3].left=77+((i%5)*80);
   matrix_choice[i+3].right=119+((i%5)*80);
   matrix_choice[i+3].top=197+((i/5)*20);
   matrix_choice[i+3].bottom=209+((i/5)*20);}

num_mem_choices=2;

   mem_choice[0].left=280;
   mem_choice[0].right=350;
   mem_choice[0].top=143;
   mem_choice[0].bottom=160;

   mem_choice[1].left=0;
   mem_choice[1].right=0;
   mem_choice[1].top=0;
   mem_choice[1].bottom=0;

num_options_choices=15;

options_choice[0].left=40;
options_choice[0].right=100;
options_choice[0].top=67;
options_choice[0].bottom=80;

for (i=1;i<8;i++){
   options_choice[i].left=90;
   options_choice[i].right=250;
   options_choice[i].top=102+(i-1)*15;
   options_choice[i].bottom=115+(i-1)*15;}

options_choice[8].left=40;
options_choice[8].right=190;
options_choice[8].top=212;
options_choice[8].bottom=225;

options_choice[9].left=40;
options_choice[9].right=170;
options_choice[9].top=232;
options_choice[9].bottom=245;

options_choice[10].left=40;
options_choice[10].right=215;
options_choice[10].top=252;
options_choice[10].bottom=265;

options_choice[11].left=40;
options_choice[11].right=150;
options_choice[11].top=272;
options_choice[11].bottom=285;

options_choice[12].left=40;
options_choice[12].right=130;
options_choice[12].top=292;
options_choice[12].bottom=305;

options_choice[13].left=40;
options_choice[13].right=165;
options_choice[13].top=312;
options_choice[13].bottom=325;

options_choice[14].left=305;
options_choice[14].right=355;
options_choice[14].top=312;
options_choice[14].bottom=325;

num_help_choices=3;

help_choice[0].left=40;
help_choice[0].right=125;
help_choice[0].top=282;
help_choice[0].bottom=295;

help_choice[1].left=165;
help_choice[1].right=270;
help_choice[1].top=282;
help_choice[1].bottom=295;

help_choice[2].left=320;
help_choice[2].right=377;
help_choice[2].top=282;
help_choice[2].bottom=295;

return;}

void save_menu_data(void){

int i;

char buffer[94];

FILE *fp;
FILE *fp2;

fp=fopen("ROBOTSIM.DAT","wb");
fp2=fopen("ROBOTSIM.HED","rb");

for (i=10;i<=100;i=i+10){
   fread(header,sizeof(header),1,fp2);
   fwrite(header,sizeof(header),1,fp);}
fclose(fp2);

fp2=fopen("THETA.DAT","rb");
fread(buffer,sizeof(buffer),1,fp2);
fwrite(buffer,sizeof(buffer),1,fp);
fread(buffer,sizeof(buffer),1,fp2);
fwrite(buffer,sizeof(buffer),1,fp);
fclose(fp2);

putw(num_main,fp);
putw(num_exit_choices,fp);
fwrite(num_pull_down,sizeof(num_pull_down),1,fp);
putw(num_directory_choices,fp);
putw(num_design_object_choices,fp);
putw(num_design_object_menus,fp);
putw(num_design_link_choices,fp);
putw(num_design_link_menus,fp);
putw(num_design_gripper_choices,fp);
putw(num_design_gripper_menus,fp);
putw(num_design_robot_choices,fp);
putw(num_design_robot_menus,fp);
putw(num_design_workcell_choices,fp);
putw(num_design_workcell_menus,fp);
putw(num_color_choices,fp);
putw(num_color_menus,fp);
putw(num_edit_choices,fp);
putw(num_workcell_choices,fp);
putw(num_workcell_menus,fp);
putw(num_program_choices,fp);
putw(num_program_menus,fp);
putw(num_com_choices,fp);
putw(num_com_menus,fp);
putw(num_var_choices,fp);
putw(num_joint_choices,fp);
putw(num_link_choices,fp);
putw(num_gripper_choices,fp);
putw(num_matrix_choices,fp);
putw(num_mem_choices,fp);
putw(num_options_choices,fp);
putw(num_help_choices,fp);

fwrite(main_range,sizeof(main_range),1,fp);
fwrite(pull_down_range,sizeof(pull_down_range),1,fp);
fwrite(design_object_range,sizeof(design_object_range),1,fp);
fwrite(design_link_range,sizeof(design_link_range),1,fp);
fwrite(design_gripper_range,sizeof(design_gripper_range),1,fp);
fwrite(design_robot_range,sizeof(design_robot_range),1,fp);
fwrite(design_workcell_range,sizeof(design_workcell_range),1,fp);
fwrite(color_range,sizeof(color_range),1,fp);
fwrite(workcell_range,sizeof(workcell_range),1,fp);
fwrite(program_range,sizeof(program_range),1,fp);
fwrite(com_range,sizeof(com_range),1,fp);

fwrite(main_choice,sizeof(main_choice),1,fp);
fwrite(exit_choice,sizeof(exit_choice),1,fp);
fwrite(pull_down_choice,sizeof(pull_down_choice),1,fp);
fwrite(directory_choice,sizeof(directory_choice),1,fp);
fwrite(design_object_choice,sizeof(design_object_choice),1,fp);
fwrite(design_link_choice,sizeof(design_link_choice),1,fp);
fwrite(design_gripper_choice,sizeof(design_gripper_choice),1,fp);
fwrite(design_robot_choice,sizeof(design_robot_choice),1,fp);
fwrite(design_workcell_choice,sizeof(design_workcell_choice),1,fp);
fwrite(color_choice,sizeof(color_choice),1,fp);
fwrite(edit_choice,sizeof(edit_choice),1,fp);
fwrite(workcell_choice,sizeof(workcell_choice),1,fp);
fwrite(program_choice,sizeof(program_choice),1,fp);
fwrite(com_choice,sizeof(com_choice),1,fp);
fwrite(var_choice,sizeof(var_choice),1,fp);
fwrite(joint_choice,sizeof(joint_choice),1,fp);
fwrite(link_choice,sizeof(link_choice),1,fp);
fwrite(gripper_choice,sizeof(gripper_choice),1,fp);
fwrite(matrix_choice,sizeof(matrix_choice),1,fp);
fwrite(mem_choice,sizeof(mem_choice),1,fp);
fwrite(options_choice,sizeof(options_choice),1,fp);
fwrite(help_choice,sizeof(help_choice),1,fp);

fwrite(main_menu,sizeof(main_menu),1,fp);
fwrite(pull_down_menu,sizeof(pull_down_menu),1,fp);
fwrite(design_object_menu,sizeof(design_object_menu),1,fp);
fwrite(design_link_menu,sizeof(design_link_menu),1,fp);
fwrite(design_gripper_menu,sizeof(design_gripper_menu),1,fp);
fwrite(design_robot_menu,sizeof(design_robot_menu),1,fp);
fwrite(design_workcell_menu,sizeof(design_workcell_menu),1,fp);
fwrite(color_menu,sizeof(color_menu),1,fp);
fwrite(workcell_menu,sizeof(workcell_menu),1,fp);
fwrite(program_menu,sizeof(program_menu),1,fp);
fwrite(com_menu,sizeof(com_menu),1,fp);

fclose(fp);

return;}
