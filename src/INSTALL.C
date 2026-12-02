/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
			AND WORKCELL DESIGN.


    INSTALL MODULE:  This utility is used to install the ROBOTSIM
				 program onto a hard disk.                     */

/*-------------------------INCLUDE FILES---------------------------*/

# include <stdio.h>
# include <dir.h>
# include <conio.h>

/*-----------------------FUNCTION PROTOTYPES---------------------*/

void install_files(void);

/*-------------------------MAIN PROGRAM---------------------------*/

main(){

   install_files();}

void install_files(void){

int i;
char dir_name[50];
char copy_command[60];
int dir_pnt;
int ch_flag;
int inkey;
char key;

	for (i=0;i<60;i++)
	   copy_command[i]='\0';
	strcpy(copy_command,"COPY *.* ");
	textbackground(1);
	textcolor(15);
	clrscr();
	gotoxy(22,3);
	cputs("ROBOTSIM HARD DISK INSTALLATION");
	textcolor(14);
	gotoxy(5,6);
	cputs("THIS PROGRAM WILL ALLOW YOU TO INSTALL ALL");
	gotoxy(5,7);
	cputs("ROBOTSIM FILES ONTO YOUR HARD DISK");
	gotoxy(5,10);
	cputs("ENTER COMPLETE PATH NAME OF THE DESIRED");
	gotoxy(5,11);
	cputs("DIRECTORY ON YOUR HARD DISK:");
	gotoxy(5,13);
	cputs("TARGET DIR:");
	textcolor(15);
	for (i=0;i<50;i++)
	   dir_name[i]='\0';
	strcpy(dir_name,"C:\\ROBOTSIM");
	dir_pnt=11;
     inkey=0;
     while ((inkey!=7181)&&(inkey!=283)){
	   gotoxy(20,13);
	   cputs(dir_name);
	   while (bioskey(1)==0);
	   inkey=bioskey(0);
	   key=inkey;
	   textcolor(1);
	   gotoxy(20,13);
	   cputs(dir_name);
	   textcolor(15);
	   if ((inkey==3592)&&(dir_pnt>0)){  /* backspace */
		 dir_name[dir_pnt-1]='\0';
		 dir_pnt--;}
	   if ((((key>='A')&&(key<='z'))||(key==':')||((key>='0')&&(key<='9')))
	   &&(dir_pnt<49)){
		 dir_name[dir_pnt]=inkey;
		 dir_pnt++;}}

	if (inkey==283) return;

	for (i=9;i<59;i++)
	   copy_command[i]=dir_name[i-9];

	textcolor(14);
	gotoxy(5,15);
	cputs("COPYING ROBOTSIM PROGRAM TO ");
	textcolor(15);
	cputs(dir_name);
	cputs("\n\n");
	mkdir(dir_name);
	system("ECHO OFF");
	system(copy_command);

	textcolor(14);
	gotoxy(5,17);
	cputs("INSERT ROBOTSIM LIBRARY DISK AND PRESS ANY KEY");

	while (bioskey(1)==0);
	cputs("\n\n");
	gotoxy(5,19);
	cputs("COPYING ROBOTSIM LIBRARY FILES TO ");
	textcolor(15);
	cputs(dir_name);
	system(copy_command);
	cputs("\n\n");
	chdir(dir_name);
	system("ECHO ON");

return;}

