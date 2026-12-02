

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

extern range main_range[1];
extern range pull_down_range[5];
extern range design_object_range[1];
extern range design_link_range[1];
extern range design_gripper_range[1];
extern range design_robot_range[1];
extern range design_workcell_range[1];
extern range color_range[1];
extern range workcell_range[1];
extern range program_range[1];
extern range com_range[1];

extern range main_choice[6];
extern range exit_choice[2];
extern range pull_down_choice[5][10];
extern range directory_choice[18];
extern range design_object_choice[29];
extern range design_link_choice[29];
extern range design_gripper_choice[30];
extern range design_robot_choice[27];
extern range design_workcell_choice[27];
extern range color_choice[17];
extern range edit_choice[133];
extern range workcell_choice[54];
extern range program_choice[20];
extern range com_choice[21];
extern range var_choice[27];
extern range joint_choice[8];
extern range link_choice[17];
extern range gripper_choice[33];
extern range matrix_choice[21];
extern range mem_choice[2];
extern range options_choice[14];
extern range help_choice[3];

extern menu main_menu[6];
extern menu pull_down_menu[5][10];
extern menu design_object_menu[17];
extern menu design_link_menu[17];
extern menu design_gripper_menu[17];
extern menu design_robot_menu[17];
extern menu design_workcell_menu[17];
extern menu color_menu[9];
extern menu workcell_menu[13];
extern menu program_menu[15];
extern menu com_menu[11];

extern int num_main;
extern int num_exit_choices;
extern int num_pull_down[5];
extern int num_directory_choices;
extern int num_design_object_menus;
extern int num_design_object_choices;
extern int num_design_link_menus;
extern int num_design_link_choices;
extern int num_design_gripper_menus;
extern int num_design_gripper_choices;
extern int num_design_robot_menus;
extern int num_design_robot_choices;
extern int num_design_workcell_menus;
extern int num_design_workcell_choices;
extern int num_color_menus;
extern int num_color_choices;
extern int num_edit_choices;
extern int num_workcell_menus;
extern int num_workcell_choices;
extern int num_program_menus;
extern int num_program_choices;
extern int num_com_menus;
extern int num_com_choices;
extern int num_var_choices;
extern int num_joint_choices;
extern int num_link_choices;
extern int num_gripper_choices;
extern int num_matrix_choices;
extern int num_mem_choices;
extern int num_options_choices;
extern int num_help_choices;

void calculate_design_choices(void){

int i,j;

num_design_object_choices=29;

design_object_range[0].top=25;
design_object_range[0].bottom=V;
design_object_range[0].left=470;
design_object_range[0].right=H;

for (i=0;i<5;i++){

   design_object_choice[i].left=main_choice[i].left;
   design_object_choice[i].right=main_choice[i].right;
   design_object_choice[i].top=main_choice[i].top;
   design_object_choice[i].bottom=main_choice[i].bottom;}

   design_object_choice[5].left=475;
   design_object_choice[5].right=540;
   design_object_choice[5].top=88;
   design_object_choice[5].bottom=98;

   design_object_choice[6].left=550;
   design_object_choice[6].right=600;
   design_object_choice[6].top=88;
   design_object_choice[6].bottom=98;

for (i=7;i<11;i++){

   design_object_choice[i].left=475;
   design_object_choice[i].right=560;
   design_object_choice[i].top=103+(i-7)*15;
   design_object_choice[i].bottom=113+(i-7)*15;}

design_object_choice[11].left=475;
design_object_choice[11].right=525;
design_object_choice[11].top=173;
design_object_choice[11].bottom=187;

design_object_choice[12].left=535;
design_object_choice[12].right=600;
design_object_choice[12].top=173;
design_object_choice[12].bottom=187;

design_object_choice[13].left=475;
design_object_choice[13].right=525;
design_object_choice[13].top=203;
design_object_choice[13].bottom=212;

design_object_choice[14].left=550;
design_object_choice[14].right=615;
design_object_choice[14].top=203;
design_object_choice[14].bottom=212;

design_object_choice[15].left=475;
design_object_choice[15].right=525;
design_object_choice[15].top=223;
design_object_choice[15].bottom=232;

design_object_choice[16].left=550;
design_object_choice[16].right=615;
design_object_choice[16].top=223;
design_object_choice[16].bottom=232;

design_object_choice[17].left=475;
design_object_choice[17].right=525;
design_object_choice[17].top=243;
design_object_choice[17].bottom=252;

design_object_choice[18].left=550;
design_object_choice[18].right=615;
design_object_choice[18].top=243;
design_object_choice[18].bottom=252;

design_object_choice[19].left=475;
design_object_choice[19].right=525;
design_object_choice[19].top=263;
design_object_choice[19].bottom=272;

design_object_choice[20].left=550;
design_object_choice[20].right=615;
design_object_choice[20].top=263;
design_object_choice[20].bottom=272;

design_object_choice[21].left=475;
design_object_choice[21].right=525;
design_object_choice[21].top=283;
design_object_choice[21].bottom=292;

design_object_choice[22].left=550;
design_object_choice[22].right=615;
design_object_choice[22].top=283;
design_object_choice[22].bottom=292;

design_object_choice[23].left=560;
design_object_choice[23].right=575;
design_object_choice[23].top=303;
design_object_choice[23].bottom=312;

design_object_choice[24].left=585;
design_object_choice[24].right=600;
design_object_choice[24].top=303;
design_object_choice[24].bottom=312;

design_object_choice[25].left=610;
design_object_choice[25].right=625;
design_object_choice[25].top=303;
design_object_choice[25].bottom=312;

design_object_choice[26].left=475;
design_object_choice[26].right=520;
design_object_choice[26].top=323;
design_object_choice[26].bottom=332;

design_object_choice[27].left=560;
design_object_choice[27].right=625;
design_object_choice[27].top=323;
design_object_choice[27].bottom=332;

design_object_choice[28].left=520;
design_object_choice[28].right=620;
design_object_choice[28].top=3;
design_object_choice[28].bottom=22;

num_design_object_menus=17;

strcpy(design_object_menu[0].name,"  DESIGN OBJECT ");
design_object_menu[0].left=485;
design_object_menu[0].bottom=35;

strcpy(design_object_menu[1].name,"X =");
design_object_menu[1].left=485;
design_object_menu[1].bottom=50;

strcpy(design_object_menu[2].name,"Y =");
design_object_menu[2].left=485;
design_object_menu[2].bottom=60;

strcpy(design_object_menu[3].name,"Z =");
design_object_menu[3].left=485;
design_object_menu[3].bottom=70;

strcpy(design_object_menu[4].name,"BORDER   INC = 100");
design_object_menu[4].left=485;
design_object_menu[4].bottom=90;

strcpy(design_object_menu[5].name,"LEFT =");
design_object_menu[5].left=485;
design_object_menu[5].bottom=105;

strcpy(design_object_menu[6].name,"RIGHT =");
design_object_menu[6].left=485;
design_object_menu[6].bottom=120;

strcpy(design_object_menu[7].name,"TOP =");
design_object_menu[7].left=485;
design_object_menu[7].bottom=135;

strcpy(design_object_menu[8].name,"BOTTOM =");
design_object_menu[8].left=485;
design_object_menu[8].bottom=150;

strcpy(design_object_menu[9].name,"Z POS  Z INC = 100");
design_object_menu[9].left=485;
design_object_menu[9].bottom=177;

strcpy(design_object_menu[10].name,"LOAD     SAVE");
design_object_menu[10].left=485;
design_object_menu[10].bottom=205;

strcpy(design_object_menu[11].name,"GET      MARK");
design_object_menu[11].left=485;
design_object_menu[11].bottom=225;

strcpy(design_object_menu[12].name,"COLOR    REMOVE");
design_object_menu[12].left=485;
design_object_menu[12].bottom=245;

strcpy(design_object_menu[13].name,"COPY     MOVE");
design_object_menu[13].left=485;
design_object_menu[13].bottom=265;

strcpy(design_object_menu[14].name,"EDIT     BOX");
design_object_menu[14].left=485;
design_object_menu[14].bottom=285;

strcpy(design_object_menu[15].name,"ROTATE    X  Y  Z");
design_object_menu[15].left=485;
design_object_menu[15].bottom=305;

strcpy(design_object_menu[16].name,"AXES OFF  CLEAR");
design_object_menu[16].left=485;
design_object_menu[16].bottom=325;

num_design_link_choices=29;

design_link_range[0].top=25;
design_link_range[0].bottom=V;
design_link_range[0].left=470;
design_link_range[0].right=H;

for (i=0;i<5;i++){

   design_link_choice[i].left=main_choice[i].left;
   design_link_choice[i].right=main_choice[i].right;
   design_link_choice[i].top=main_choice[i].top;
   design_link_choice[i].bottom=main_choice[i].bottom;}

   design_link_choice[5].left=475;
   design_link_choice[5].right=540;
   design_link_choice[5].top=88;
   design_link_choice[5].bottom=98;

   design_link_choice[6].left=550;
   design_link_choice[6].right=600;
   design_link_choice[6].top=88;
   design_link_choice[6].bottom=98;

for (i=7;i<11;i++){

   design_link_choice[i].left=475;
   design_link_choice[i].right=560;
   design_link_choice[i].top=103+(i-7)*15;
   design_link_choice[i].bottom=113+(i-7)*15;}

design_link_choice[11].left=475;
design_link_choice[11].right=525;
design_link_choice[11].top=173;
design_link_choice[11].bottom=187;

design_link_choice[12].left=535;
design_link_choice[12].right=600;
design_link_choice[12].top=173;
design_link_choice[12].bottom=187;

design_link_choice[13].left=475;
design_link_choice[13].right=525;
design_link_choice[13].top=203;
design_link_choice[13].bottom=212;

design_link_choice[14].left=550;
design_link_choice[14].right=615;
design_link_choice[14].top=203;
design_link_choice[14].bottom=212;

design_link_choice[15].left=475;
design_link_choice[15].right=525;
design_link_choice[15].top=223;
design_link_choice[15].bottom=232;

design_link_choice[16].left=550;
design_link_choice[16].right=615;
design_link_choice[16].top=223;
design_link_choice[16].bottom=232;

design_link_choice[17].left=475;
design_link_choice[17].right=525;
design_link_choice[17].top=243;
design_link_choice[17].bottom=252;

design_link_choice[18].left=550;
design_link_choice[18].right=615;
design_link_choice[18].top=243;
design_link_choice[18].bottom=252;

design_link_choice[19].left=475;
design_link_choice[19].right=525;
design_link_choice[19].top=263;
design_link_choice[19].bottom=272;

design_link_choice[20].left=550;
design_link_choice[20].right=615;
design_link_choice[20].top=263;
design_link_choice[20].bottom=272;

design_link_choice[21].left=475;
design_link_choice[21].right=525;
design_link_choice[21].top=283;
design_link_choice[21].bottom=292;

design_link_choice[22].left=550;
design_link_choice[22].right=615;
design_link_choice[22].top=283;
design_link_choice[22].bottom=292;

design_link_choice[23].left=560;
design_link_choice[23].right=575;
design_link_choice[23].top=303;
design_link_choice[23].bottom=312;

design_link_choice[24].left=585;
design_link_choice[24].right=600;
design_link_choice[24].top=303;
design_link_choice[24].bottom=312;

design_link_choice[25].left=610;
design_link_choice[25].right=625;
design_link_choice[25].top=303;
design_link_choice[25].bottom=312;

design_link_choice[26].left=475;
design_link_choice[26].right=520;
design_link_choice[26].top=323;
design_link_choice[26].bottom=332;

design_link_choice[27].left=560;
design_link_choice[27].right=625;
design_link_choice[27].top=323;
design_link_choice[27].bottom=332;

design_link_choice[28].left=520;
design_link_choice[28].right=620;
design_link_choice[28].top=3;
design_link_choice[28].bottom=22;

num_design_link_menus=17;

strcpy(design_link_menu[0].name,"   DESIGN LINK ");
design_link_menu[0].left=485;
design_link_menu[0].bottom=35;

strcpy(design_link_menu[1].name,"X =");
design_link_menu[1].left=485;
design_link_menu[1].bottom=50;

strcpy(design_link_menu[2].name,"Y =");
design_link_menu[2].left=485;
design_link_menu[2].bottom=60;

strcpy(design_link_menu[3].name,"Z =");
design_link_menu[3].left=485;
design_link_menu[3].bottom=70;

strcpy(design_link_menu[4].name,"BORDER   INC = 100");
design_link_menu[4].left=485;
design_link_menu[4].bottom=90;

strcpy(design_link_menu[5].name,"LEFT =");
design_link_menu[5].left=485;
design_link_menu[5].bottom=105;

strcpy(design_link_menu[6].name,"RIGHT =");
design_link_menu[6].left=485;
design_link_menu[6].bottom=120;

strcpy(design_link_menu[7].name,"TOP =");
design_link_menu[7].left=485;
design_link_menu[7].bottom=135;

strcpy(design_link_menu[8].name,"BOTTOM =");
design_link_menu[8].left=485;
design_link_menu[8].bottom=150;

strcpy(design_link_menu[9].name,"Z POS  Z INC = 100");
design_link_menu[9].left=485;
design_link_menu[9].bottom=177;

strcpy(design_link_menu[10].name,"LOAD     SAVE");
design_link_menu[10].left=485;
design_link_menu[10].bottom=205;

strcpy(design_link_menu[11].name,"GET      MARK");
design_link_menu[11].left=485;
design_link_menu[11].bottom=225;

strcpy(design_link_menu[12].name,"COLOR    REMOVE");
design_link_menu[12].left=485;
design_link_menu[12].bottom=245;

strcpy(design_link_menu[13].name,"COPY     MOVE");
design_link_menu[13].left=485;
design_link_menu[13].bottom=265;

strcpy(design_link_menu[14].name,"EDIT     BOX");
design_link_menu[14].left=485;
design_link_menu[14].bottom=285;

strcpy(design_link_menu[15].name,"ROTATE    X  Y  Z");
design_link_menu[15].left=485;
design_link_menu[15].bottom=305;

strcpy(design_link_menu[16].name,"AXES OFF  CLEAR");
design_link_menu[16].left=485;
design_link_menu[16].bottom=325;

num_design_gripper_choices=30;

design_gripper_range[0].top=25;
design_gripper_range[0].bottom=V;
design_gripper_range[0].left=470;
design_gripper_range[0].right=H;

for (i=0;i<5;i++){

   design_gripper_choice[i].left=main_choice[i].left;
   design_gripper_choice[i].right=main_choice[i].right;
   design_gripper_choice[i].top=main_choice[i].top;
   design_gripper_choice[i].bottom=main_choice[i].bottom;}

   design_gripper_choice[5].left=475;
   design_gripper_choice[5].right=540;
   design_gripper_choice[5].top=88;
   design_gripper_choice[5].bottom=98;

   design_gripper_choice[6].left=550;
   design_gripper_choice[6].right=600;
   design_gripper_choice[6].top=88;
   design_gripper_choice[6].bottom=98;

for (i=7;i<11;i++){

   design_gripper_choice[i].left=475;
   design_gripper_choice[i].right=560;
   design_gripper_choice[i].top=103+(i-7)*15;
   design_gripper_choice[i].bottom=113+(i-7)*15;}

design_gripper_choice[11].left=475;
design_gripper_choice[11].right=525;
design_gripper_choice[11].top=173;
design_gripper_choice[11].bottom=187;

design_gripper_choice[12].left=535;
design_gripper_choice[12].right=600;
design_gripper_choice[12].top=173;
design_gripper_choice[12].bottom=187;

design_gripper_choice[13].left=475;
design_gripper_choice[13].right=525;
design_gripper_choice[13].top=203;
design_gripper_choice[13].bottom=212;

design_gripper_choice[14].left=550;
design_gripper_choice[14].right=615;
design_gripper_choice[14].top=203;
design_gripper_choice[14].bottom=212;

design_gripper_choice[15].left=475;
design_gripper_choice[15].right=525;
design_gripper_choice[15].top=223;
design_gripper_choice[15].bottom=232;

design_gripper_choice[16].left=550;
design_gripper_choice[16].right=615;
design_gripper_choice[16].top=223;
design_gripper_choice[16].bottom=232;

design_gripper_choice[17].left=475;
design_gripper_choice[17].right=525;
design_gripper_choice[17].top=243;
design_gripper_choice[17].bottom=252;

design_gripper_choice[18].left=550;
design_gripper_choice[18].right=625;
design_gripper_choice[18].top=243;
design_gripper_choice[18].bottom=252;

design_gripper_choice[19].left=475;
design_gripper_choice[19].right=525;
design_gripper_choice[19].top=263;
design_gripper_choice[19].bottom=272;

design_gripper_choice[20].left=550;
design_gripper_choice[20].right=615;
design_gripper_choice[20].top=263;
design_gripper_choice[20].bottom=272;

design_gripper_choice[21].left=601;
design_gripper_choice[21].right=600;
design_gripper_choice[21].top=283;
design_gripper_choice[21].bottom=292;

design_gripper_choice[22].left=601;
design_gripper_choice[22].right=600;
design_gripper_choice[22].top=283;
design_gripper_choice[22].bottom=292;

design_gripper_choice[23].left=601;
design_gripper_choice[23].right=600;
design_gripper_choice[23].top=283;
design_gripper_choice[23].bottom=292;

design_gripper_choice[24].left=560;
design_gripper_choice[24].right=575;
design_gripper_choice[24].top=303;
design_gripper_choice[24].bottom=312;

design_gripper_choice[25].left=585;
design_gripper_choice[25].right=600;
design_gripper_choice[25].top=303;
design_gripper_choice[25].bottom=312;

design_gripper_choice[26].left=610;
design_gripper_choice[26].right=625;
design_gripper_choice[26].top=303;
design_gripper_choice[26].bottom=312;

design_gripper_choice[27].left=475;
design_gripper_choice[27].right=520;
design_gripper_choice[27].top=323;
design_gripper_choice[27].bottom=332;

design_gripper_choice[28].left=560;
design_gripper_choice[28].right=625;
design_gripper_choice[28].top=323;
design_gripper_choice[28].bottom=332;

design_gripper_choice[29].left=520;
design_gripper_choice[29].right=620;
design_gripper_choice[29].top=3;
design_gripper_choice[29].bottom=22;

num_design_gripper_menus=17;

strcpy(design_gripper_menu[0].name," DESIGN GRIPPER");
design_gripper_menu[0].left=485;
design_gripper_menu[0].bottom=35;

strcpy(design_gripper_menu[1].name,"X =");
design_gripper_menu[1].left=485;
design_gripper_menu[1].bottom=50;

strcpy(design_gripper_menu[2].name,"Y =");
design_gripper_menu[2].left=485;
design_gripper_menu[2].bottom=60;

strcpy(design_gripper_menu[3].name,"Z =");
design_gripper_menu[3].left=485;
design_gripper_menu[3].bottom=70;

strcpy(design_gripper_menu[4].name,"BORDER   INC = 100");
design_gripper_menu[4].left=485;
design_gripper_menu[4].bottom=90;

strcpy(design_gripper_menu[5].name,"LEFT =");
design_gripper_menu[5].left=485;
design_gripper_menu[5].bottom=105;

strcpy(design_gripper_menu[6].name,"RIGHT =");
design_gripper_menu[6].left=485;
design_gripper_menu[6].bottom=120;

strcpy(design_gripper_menu[7].name,"TOP =");
design_gripper_menu[7].left=485;
design_gripper_menu[7].bottom=135;

strcpy(design_gripper_menu[8].name,"BOTTOM =");
design_gripper_menu[8].left=485;
design_gripper_menu[8].bottom=150;

strcpy(design_gripper_menu[9].name,"Z POS  Z INC = 100");
design_gripper_menu[9].left=485;
design_gripper_menu[9].bottom=177;

strcpy(design_gripper_menu[10].name,"LOAD     SAVE");
design_gripper_menu[10].left=485;
design_gripper_menu[10].bottom=205;

strcpy(design_gripper_menu[11].name,"INFO     LINK");
design_gripper_menu[11].left=485;
design_gripper_menu[11].bottom=225;

strcpy(design_gripper_menu[12].name,"MARK     REPLACE");
design_gripper_menu[12].left=485;
design_gripper_menu[12].bottom=245;

strcpy(design_gripper_menu[13].name,"MOVE     REMOVE");
design_gripper_menu[13].left=485;
design_gripper_menu[13].bottom=265;

strcpy(design_gripper_menu[14].name,"ROTATE    X  Y  Z");
design_gripper_menu[14].left=485;
design_gripper_menu[14].bottom=305;

strcpy(design_gripper_menu[15].name,"AXES OFF  CLEAR");
design_gripper_menu[15].left=485;
design_gripper_menu[15].bottom=325;

num_design_robot_choices=27;

design_robot_range[0].top=25;
design_robot_range[0].bottom=V;
design_robot_range[0].left=470;
design_robot_range[0].right=H;

for (i=0;i<5;i++){

   design_robot_choice[i].left=main_choice[i].left;
   design_robot_choice[i].right=main_choice[i].right;
   design_robot_choice[i].top=main_choice[i].top;
   design_robot_choice[i].bottom=main_choice[i].bottom;}

   design_robot_choice[5].left=475;
   design_robot_choice[5].right=540;
   design_robot_choice[5].top=88;
   design_robot_choice[5].bottom=98;

   design_robot_choice[6].left=550;
   design_robot_choice[6].right=600;
   design_robot_choice[6].top=88;
   design_robot_choice[6].bottom=98;

for (i=7;i<11;i++){

   design_robot_choice[i].left=475;
   design_robot_choice[i].right=560;
   design_robot_choice[i].top=103+(i-7)*15;
   design_robot_choice[i].bottom=113+(i-7)*15;}

design_robot_choice[11].left=475;
design_robot_choice[11].right=525;
design_robot_choice[11].top=173;
design_robot_choice[11].bottom=187;

design_robot_choice[12].left=535;
design_robot_choice[12].right=600;
design_robot_choice[12].top=173;
design_robot_choice[12].bottom=187;

design_robot_choice[13].left=475;
design_robot_choice[13].right=525;
design_robot_choice[13].top=203;
design_robot_choice[13].bottom=212;

design_robot_choice[14].left=550;
design_robot_choice[14].right=615;
design_robot_choice[14].top=203;
design_robot_choice[14].bottom=212;

design_robot_choice[15].left=475;
design_robot_choice[15].right=525;
design_robot_choice[15].top=223;
design_robot_choice[15].bottom=232;

design_robot_choice[16].left=550;
design_robot_choice[16].right=615;
design_robot_choice[16].top=223;
design_robot_choice[16].bottom=232;

design_robot_choice[17].left=475;
design_robot_choice[17].right=545;
design_robot_choice[17].top=243;
design_robot_choice[17].bottom=252;

design_robot_choice[18].left=550;
design_robot_choice[18].right=625;
design_robot_choice[18].top=243;
design_robot_choice[18].bottom=252;

design_robot_choice[19].left=475;
design_robot_choice[19].right=545;
design_robot_choice[19].top=263;
design_robot_choice[19].bottom=272;

design_robot_choice[20].left=550;
design_robot_choice[20].right=625;
design_robot_choice[20].top=263;
design_robot_choice[20].bottom=272;

design_robot_choice[21].left=475;
design_robot_choice[21].right=545;
design_robot_choice[21].top=283;
design_robot_choice[21].bottom=292;

design_robot_choice[22].left=550;
design_robot_choice[22].right=625;
design_robot_choice[22].top=283;
design_robot_choice[22].bottom=292;

design_robot_choice[23].left=475;
design_robot_choice[23].right=555;
design_robot_choice[23].top=303;
design_robot_choice[23].bottom=312;

design_robot_choice[24].left=475;
design_robot_choice[24].right=520;
design_robot_choice[24].top=323;
design_robot_choice[24].bottom=332;

design_robot_choice[25].left=560;
design_robot_choice[25].right=625;
design_robot_choice[25].top=323;
design_robot_choice[25].bottom=332;

design_robot_choice[26].left=520;
design_robot_choice[26].right=620;
design_robot_choice[26].top=3;
design_robot_choice[26].bottom=22;

num_design_robot_menus=17;

strcpy(design_robot_menu[0].name,"  DESIGN ROBOT");
design_robot_menu[0].left=485;
design_robot_menu[0].bottom=35;

strcpy(design_robot_menu[1].name,"X =");
design_robot_menu[1].left=485;
design_robot_menu[1].bottom=50;

strcpy(design_robot_menu[2].name,"Y =");
design_robot_menu[2].left=485;
design_robot_menu[2].bottom=60;

strcpy(design_robot_menu[3].name,"Z =");
design_robot_menu[3].left=485;
design_robot_menu[3].bottom=70;

strcpy(design_robot_menu[4].name,"BORDER   INC = 100");
design_robot_menu[4].left=485;
design_robot_menu[4].bottom=90;

strcpy(design_robot_menu[5].name,"LEFT =");
design_robot_menu[5].left=485;
design_robot_menu[5].bottom=105;

strcpy(design_robot_menu[6].name,"RIGHT =");
design_robot_menu[6].left=485;
design_robot_menu[6].bottom=120;

strcpy(design_robot_menu[7].name,"TOP =");
design_robot_menu[7].left=485;
design_robot_menu[7].bottom=135;

strcpy(design_robot_menu[8].name,"BOTTOM =");
design_robot_menu[8].left=485;
design_robot_menu[8].bottom=150;

strcpy(design_robot_menu[9].name,"Z POS  Z INC = 100");
design_robot_menu[9].left=485;
design_robot_menu[9].bottom=177;

strcpy(design_robot_menu[10].name,"LOAD     SAVE");
design_robot_menu[10].left=485;
design_robot_menu[10].bottom=205;

strcpy(design_robot_menu[11].name,"JOINT    LINK");
design_robot_menu[11].left=485;
design_robot_menu[11].bottom=225;

strcpy(design_robot_menu[12].name,"GRIPPER  TABLE");
design_robot_menu[12].left=485;
design_robot_menu[12].bottom=245;

strcpy(design_robot_menu[13].name,"MATRIX   MARK");
design_robot_menu[13].left=485;
design_robot_menu[13].bottom=265;

strcpy(design_robot_menu[14].name,"MOVE     REMOVE");
design_robot_menu[14].left=485;
design_robot_menu[14].bottom=285;

strcpy(design_robot_menu[15].name,"REPLACE");
design_robot_menu[15].left=485;
design_robot_menu[15].bottom=305;

strcpy(design_robot_menu[16].name,"AXES OFF  CLEAR");
design_robot_menu[16].left=485;
design_robot_menu[16].bottom=325;

num_design_workcell_choices=27;

design_workcell_range[0].top=25;
design_workcell_range[0].bottom=V;
design_workcell_range[0].left=470;
design_workcell_range[0].right=H;

for (i=0;i<5;i++){

   design_workcell_choice[i].left=main_choice[i].left;
   design_workcell_choice[i].right=main_choice[i].right;
   design_workcell_choice[i].top=main_choice[i].top;
   design_workcell_choice[i].bottom=main_choice[i].bottom;}

   design_workcell_choice[5].left=475;
   design_workcell_choice[5].right=540;
   design_workcell_choice[5].top=88;
   design_workcell_choice[5].bottom=98;

   design_workcell_choice[6].left=550;
   design_workcell_choice[6].right=600;
   design_workcell_choice[6].top=88;
   design_workcell_choice[6].bottom=98;

for (i=7;i<11;i++){

   design_workcell_choice[i].left=475;
   design_workcell_choice[i].right=560;
   design_workcell_choice[i].top=103+(i-7)*15;
   design_workcell_choice[i].bottom=113+(i-7)*15;}

design_workcell_choice[11].left=475;
design_workcell_choice[11].right=525;
design_workcell_choice[11].top=173;
design_workcell_choice[11].bottom=187;

design_workcell_choice[12].left=535;
design_workcell_choice[12].right=600;
design_workcell_choice[12].top=173;
design_workcell_choice[12].bottom=187;

design_workcell_choice[13].left=475;
design_workcell_choice[13].right=525;
design_workcell_choice[13].top=203;
design_workcell_choice[13].bottom=212;

design_workcell_choice[14].left=550;
design_workcell_choice[14].right=615;
design_workcell_choice[14].top=203;
design_workcell_choice[14].bottom=212;

design_workcell_choice[15].left=475;
design_workcell_choice[15].right=525;
design_workcell_choice[15].top=223;
design_workcell_choice[15].bottom=232;

design_workcell_choice[16].left=550;
design_workcell_choice[16].right=615;
design_workcell_choice[16].top=223;
design_workcell_choice[16].bottom=232;

design_workcell_choice[17].left=475;
design_workcell_choice[17].right=525;
design_workcell_choice[17].top=243;
design_workcell_choice[17].bottom=252;

design_workcell_choice[18].left=550;
design_workcell_choice[18].right=620;
design_workcell_choice[18].top=243;
design_workcell_choice[18].bottom=252;

design_workcell_choice[19].left=475;
design_workcell_choice[19].right=525;
design_workcell_choice[19].top=263;
design_workcell_choice[19].bottom=272;

design_workcell_choice[20].left=550;
design_workcell_choice[20].right=615;
design_workcell_choice[20].top=263;
design_workcell_choice[20].bottom=272;

design_workcell_choice[21].left=560;
design_workcell_choice[21].right=575;
design_workcell_choice[21].top=303;
design_workcell_choice[21].bottom=312;

design_workcell_choice[22].left=585;
design_workcell_choice[22].right=600;
design_workcell_choice[22].top=303;
design_workcell_choice[22].bottom=312;

design_workcell_choice[23].left=610;
design_workcell_choice[23].right=625;
design_workcell_choice[23].top=303;
design_workcell_choice[23].bottom=312;

design_workcell_choice[24].left=475;
design_workcell_choice[24].right=520;
design_workcell_choice[24].top=323;
design_workcell_choice[24].bottom=332;

design_workcell_choice[25].left=560;
design_workcell_choice[25].right=625;
design_workcell_choice[25].top=323;
design_workcell_choice[25].bottom=332;

design_workcell_choice[26].left=520;
design_workcell_choice[26].right=620;
design_workcell_choice[26].top=3;
design_workcell_choice[26].bottom=22;

num_design_workcell_menus=17;

strcpy(design_workcell_menu[0].name,"DESIGN WORKCELL");
design_workcell_menu[0].left=485;
design_workcell_menu[0].bottom=35;

strcpy(design_workcell_menu[1].name,"X =");
design_workcell_menu[1].left=485;
design_workcell_menu[1].bottom=50;

strcpy(design_workcell_menu[2].name,"Y =");
design_workcell_menu[2].left=485;
design_workcell_menu[2].bottom=60;

strcpy(design_workcell_menu[3].name,"Z =");
design_workcell_menu[3].left=485;
design_workcell_menu[3].bottom=70;

strcpy(design_workcell_menu[4].name,"BORDER   INC = 100");
design_workcell_menu[4].left=485;
design_workcell_menu[4].bottom=90;

strcpy(design_workcell_menu[5].name,"LEFT =");
design_workcell_menu[5].left=485;
design_workcell_menu[5].bottom=105;

strcpy(design_workcell_menu[6].name,"RIGHT =");
design_workcell_menu[6].left=485;
design_workcell_menu[6].bottom=120;

strcpy(design_workcell_menu[7].name,"TOP =");
design_workcell_menu[7].left=485;
design_workcell_menu[7].bottom=135;

strcpy(design_workcell_menu[8].name,"BOTTOM =");
design_workcell_menu[8].left=485;
design_workcell_menu[8].bottom=150;

strcpy(design_workcell_menu[9].name,"Z POS  Z INC = 100");
design_workcell_menu[9].left=485;
design_workcell_menu[9].bottom=177;

strcpy(design_workcell_menu[10].name,"LOAD     SAVE");
design_workcell_menu[10].left=485;
design_workcell_menu[10].bottom=205;

strcpy(design_workcell_menu[11].name,"ROBOT    OBJECT");
design_workcell_menu[11].left=485;
design_workcell_menu[11].bottom=225;

strcpy(design_workcell_menu[12].name,"MARK     REPLACE");
design_workcell_menu[12].left=485;
design_workcell_menu[12].bottom=245;

strcpy(design_workcell_menu[13].name,"MOVE     REMOVE");
design_workcell_menu[13].left=485;
design_workcell_menu[13].bottom=265;

strcpy(design_workcell_menu[14].name," ");
design_workcell_menu[14].left=485;
design_workcell_menu[14].bottom=285;

strcpy(design_workcell_menu[15].name,"ROTATE    X  Y  Z");
design_workcell_menu[15].left=485;
design_workcell_menu[15].bottom=305;

strcpy(design_workcell_menu[16].name,"AXES OFF  CLEAR");
design_workcell_menu[16].left=485;
design_workcell_menu[16].bottom=325;

return;}