/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
            AND WORKCELL DESIGN.


    MOUSE MODULE: Includes all functions used to communciate with
            the standard mouse driver.

                                           */

/*-----------------------INCLUDE FILES-----------------------------*/

#include <dos.h>
#include <math.h>
#include <stdio.h>
#include <graphics.h>

/*---------------------CONSTANT DECLARATIONS-----------------------*/


#define TRUE 1
#define FALSE 0

/*------------------------FUNCTION DECLARATIONS--------------------*/


void initialize_mouse(void);
void show_mouse_cursor(void);
void hide_mouse_cursor(void);
void set_mouse_page(int page_num);
void move_mouse_cursor(int x,int y);
int mouse_left_button(void);
int mouse_right_button(void);
int mouse_x_position(void);
int mouse_y_position(void);
int new_mouse_position(void);
void adjust_mouse_sensitivity(int x);


/*------------------------------FUNCTIONS--------------------------*/


void initialize_mouse(void){     /* initializes mouse if present */

_AX=0;

geninterrupt(0x33);

if (_AX==0){
   closegraph();
   puts("ROBOTSIM requires a mouse with a MicroSoft compatible");
   puts("mouse driver.");
   puts("");
   puts("If you have a mouse make sure the mouse driver has been");
   puts("loaded before you run ROBOTSIM.");
   exit(0);}

return;}


void show_mouse_cursor(void){   /* turns on the mouse cursor */

_AX=1;

geninterrupt(0x33);

return;}


void hide_mouse_cursor(void){   /* turns off the mouse cursor */

_AX=2;

geninterrupt(0x33);

return;}

void set_mouse_page(int page_num){ /* sets the mouse cursor to the current
                          graphics page */

_AX=29;
_BX=page_num;

geninterrupt(0x33);

return;}

void move_mouse_cursor(int x,int y){ /* repositions the mouse cursor */
                         /* to a point defined by x and  */
_AX=4;                               /* y in device coordinates */
_CX=x;
_DX=y;

geninterrupt(0x33);

return;}

int mouse_left_button(void){   /* returns true if left button
                    is currently pressed on the mouse */

_AX=3;

geninterrupt(0x33);

if ((_BX==1)||(_BX==3)||(_BX==5)||(_BX==7)) return TRUE; else return FALSE;}


int mouse_right_button(void){   /* returns true if right button
                    is currently pressed on the mouse */

_AX=3;

geninterrupt(0x33);

if ((_BX==2)||(_BX==3)||(_BX==6)||(_BX==7)) return TRUE; else return FALSE;}


int mouse_x_position (void){   /* returns current x position of the
                      mouse in device coordinates */

_AX=3;

geninterrupt(0x33);

return _CX;}

int mouse_y_position(void){   /* returns current y position of the
                     mouse in device coordinates */

_AX=3;

geninterrupt(0x33);


return _DX;}

int new_mouse_position(void){  /* returns true if mouse has moved since

                      last call to this function */

_AX=11;

geninterrupt(0x33);


if ((_CX==0)&&(_DX==0)) return FALSE;
else return TRUE;}

void adjust_mouse_sensitivity(int x){

if ((x<=0)||(x>9999)) return;

_AX=15;
_DX=2*x;
_CX=x;

geninterrupt(0x33);

return;}

