/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    TYPE DECLARATIONS:  This file defines all constants, data
                        structures and global variables.           */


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

typedef struct{          /* link structure */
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

/*-------------------GLOBAL VARIABLE DECLARATIONS-----------------*/

/* Menu Variables                                   */

extern range main_range[];
extern range pull_down_range[];
extern range design_object_range[];
extern range design_link_range[];
extern range design_gripper_range[];
extern range design_robot_range[];
extern range design_workcell_range[];
extern range color_range[];
extern range workcell_range[];
extern range program_range[];
extern range com_range[];

extern range main_choice[];
extern range exit_choice[];
extern range pull_down_choice[][];
extern range directory_choice[];
extern range design_object_choice[];
extern range design_link_choice[];
extern range design_gripper_choice[];
extern range design_robot_choice[];
extern range design_workcell_choice[];
extern range color_choice[];
extern range edit_choice[];
extern range workcell_choice[];
extern range program_choice[];
extern range com_choice[];
extern range var_choice[];
extern range joint_choice[];
extern range link_choice[];
extern range gripper_choice[];
extern range matrix_choice[];
extern range mem_choice[];
extern range options_choice[];
extern range help_choice[];

extern menu main_menu[];
extern menu pull_down_menu[][];
extern menu design_object_menu[];
extern menu design_link_menu[];
extern menu design_gripper_menu[];
extern menu design_robot_menu[];
extern menu design_workcell_menu[];
extern menu color_menu[];
extern menu workcell_menu[];
extern menu program_menu[];
extern menu com_menu[];

extern int num_main;
extern int num_exit_choices;
extern int num_pull_down[];
extern int num_directory;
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

/* Image Variables:                                                      */

extern int H,V;    /* maximum horizontal and vertical device coordinates */

extern int j_num;  /* number of joints, links, verticies and edges       */
extern int l_num;
extern int v_num;
extern int e_num;

extern int j_num_temp;
extern int l_num_temp;
extern int v_num_temp;
extern int e_num_temp;

extern vertex_3        v_world[Max_Vertices];
extern vertex_3        v_world_temp[Max_Vertices];
extern vertex_int_2    v_device[Max_Vertices];

extern edge E[Max_Edges];
extern edge E_temp[Max_Edges];

extern int ref_vertex[Max_Links];
extern int ref;

extern joint_info joint[Max_Joints];
extern joint_info joint_temp[Max_Joints];

extern link_info link[Max_Links];
extern link_info link_temp[Max_Links];

extern int object_list[Max_Links];
extern int object_joints[Max_Joints];
extern int object_type[Max_Links];
extern int object_num;
extern int marked_object;

extern int encoder[Max_Joints];
extern int old_encoder[Max_Joints];
extern int encoder_temp[Max_Joints];

extern program_line prog[Max_Program_Lines];
extern int p_num;

extern taught_point point[Max_Points];
extern int point_num;

extern range border;
extern range border_temp;

extern int work_color;
extern int prog_color;
extern int des_ob_color;
extern int des_link_color;
extern int des_grip_color;
extern int des_rob_color;
extern int des_work_color;

extern int page_number;
extern int design_choice;

extern int sound_flag;
extern int save_flag;
extern int com_flag;
extern int line_flag1;
extern int line_flag2;
extern int drive_flag;
extern int comerror_flag;
extern int dh_flag;
extern float d;
extern int anim_inc;
extern int mouse_sens;

extern char comport[];

extern char theta_sym[];
extern char alpha_sym[];

/* File Variables                                           */

extern int file_pnt;                /* File name and size */
extern char filename[30];
extern char o_name[30];
extern char l_name[30];
extern char g_name[30];
extern char r_name[30];
extern char w_name[30];
extern char p_name[30];

/*-------------------- FUNCTION PROTOTYPES ------------------------*/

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

/* Mouse Functions:     */

void initialize_mouse(void);
void show_mouse_cursor(void);
void hide_mouse_cursor(void);
void move_mouse_cursor(int x,int y);
int mouse_left_button(void);
int mouse_right_button(void);
int mouse_x_position(void);
int mouse_y_position(void);
int new_mouse_position(void);
void adjust_mouse_sensitivity(int x);

/* File Functions */

void initialize_filenames(void);
void store_filenames(char ext[5]);
void enter_file_name(char ext[5]);
void file_name_copy(char name1[30],char name2[30]);
void display_file_directory(char dir[5]);
void read_file_data(int file_type,int read_type);
void save_file_data(int file_type);

/* Image Functions: */

int add_to_vertex_list(vertex_3 vertex);
void remove_from_vertex_list(int vertex_num);
int add_to_edge_list(int start,int end,int color);
void remove_from_edge_list(int edge_num);
void device_calc(int z);
void display_axes(void);
void display_joint_axes(int z);
void rotate_object(int j,double theta);
void rotate_object_x(double theta,int mark_flag);
void rotate_object_y(double theta,int mark_flag);
void rotate_object_z(double theta,int mark_flag);
int get_color(void);
int find_ref_vertex(void);

/* Design Functions: */

int input_joint_info(int jnt_num);
void input_gripper_info(int z);
int input_joint_letter(void);
void display_table(void);
void save_check(int design_choice,int save_flag);
void initialize(void);
void remove_marked_joints(void);
void remove_marked_links(void);
void add_gripper_joint(void);
void move_robot(int x,int y,int z);
void place_robot(int x,int y,int z);
void input_box(int line_color);

/* Workcell Functions: */

int workcell(void);
void initialize_serial_com(void);
void serial_motor_move(int joint_num,int enc);
void serial_output_set(int output_num,int val);
int serial_input_read(int input_num);
void update_encoders(int color);
void display_joint_letters(int color);
int inside_gripper(int ob_num,int joint_num);
void compute_object_types(void);

/* Program Functions: */

int program(void);
void display_points(range point_range,range mark_range,int mark_flag3);
void display_program(range point_range,range mark_range,int mark_flag3);
int get_com(void);
int get_var(void);
