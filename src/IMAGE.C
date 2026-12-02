/*  ROBOTSIM - COMPUTER ANIMATED SIMULATION OF ROBOTIC MANIPULATORS
               AND WORKCELL DESIGN.


    IMAGE MODULE: This module includes all functions related to
                  the display of perspective projection images.
                                                                   */

/*-----------------------INCLUDE FILES-----------------------------*/

#include <math.h>
#include <graphics.h>
#include "robotsim.h"

/*--------------------FUNCTION DECLARATIONS------------------------*/

/* Image Functions:     */

int add_to_vertex_list(vertex_3 vertex);
void remove_from_vertex_list(int vertex_num);
int add_to_edge_list(int start,int end,int color);
void remove_from_edge_list(int edge_num);
void device_calc(int z);
void display_object(range mark,int mark_flag3);
void display_axes(void);
void display_joint_axes(int z);
void rotate_object(int j,double theta);
void rotate_object_x(double theta,int mark_flag);
void rotate_object_y(double theta,int mark_flag);
void rotate_object_z(double theta,int mark_flag);
void rotate_object_cm(double theta,int axis_num,int mark_flag);
int get_color(void);
int find_ref_vertex(void);

/*---------------------IMAGE CALCULATION FUNCTIONS-----------------*/

int add_to_vertex_list(vertex_3 vertex){
                /* Adds a vertex to the vertex list */
int i;

if (v_num>=Max_Vertices){
    display_error(0);
    return -1;}

for (i=0;i<v_num;i++)
   if ((v_world[i].x==vertex.x)&&(v_world[i].y==vertex.y)&&
       (v_world[i].z==vertex.z)&&(v_world[i].link==vertex.link))
      return i;

v_world[v_num].x=vertex.x;
v_world[v_num].y=vertex.y;
v_world[v_num].z=vertex.z;
v_world[v_num].link=vertex.link;

v_num++;

return (v_num-1);}

void remove_from_vertex_list(int vertex_num){

int i;                   /* removes a vertex from the vertex list */

if ((vertex_num<0)||(vertex_num>=v_num)||(v_num<=0)) return;

for (i=0;i<e_num;i++){
   if (E[i].v1>vertex_num) E[i].v1--;
   if (E[i].v2>vertex_num) E[i].v2--;}

for (i=0;i<Max_Links;i++)
   if (ref_vertex[i]>vertex_num) ref_vertex[i]--;

for (i=vertex_num;i<v_num-1;i++){
   v_world[i].x=v_world[i+1].x;
   v_world[i].y=v_world[i+1].y;
   v_world[i].z=v_world[i+1].z;
   v_world[i].link=v_world[i+1].link;}

v_num--;

return;}

int add_to_edge_list(int start,int end,int color){

int i;                   /* adds an edge to the edge list */

if ((start<0)||(end<0)||(e_num>=Max_Edges)){
   display_error(0);
   return -1;}

for (i=0;i<e_num;i++)
   if ((E[i].v1==start)&&(E[i].v2==end)&&(E[i].color==color)) return i;

E[e_num].v1=start;
E[e_num].v2=end;
E[e_num].color=color;
e_num++;

return e_num-1;}

void remove_from_edge_list(int edge_num){

int i;                   /* removes an edge from the edge list */
int save_flag1=FALSE;
int save_flag2=FALSE;

if (e_num<=0) return;

/* remove vertex if not used by another edge and not a reference vertex */

for (i=0;i<e_num;i++){
  if ((i!=edge_num)&&((E[i].v1==E[edge_num].v1)||(E[i].v2==E[edge_num].v1)))
     save_flag1=TRUE;
  if ((i!=edge_num)&&((E[i].v1==E[edge_num].v2)||(E[i].v2==E[edge_num].v2)))
     save_flag2=TRUE;}

for (i=0;i<l_num;i++){
   if (ref_vertex[i]==E[edge_num].v1) save_flag1=TRUE;
   if (ref_vertex[i]==E[edge_num].v2) save_flag2=TRUE;}

if (save_flag1==FALSE) remove_from_vertex_list(E[edge_num].v1);
if (save_flag2==FALSE) remove_from_vertex_list(E[edge_num].v2);

for (i=edge_num;i<e_num-1;i++){   /* remove edge */
   E[i].v1=E[i+1].v1;
   E[i].v2=E[i+1].v2;
   E[i].color=E[i+1].color;}

e_num--;

return;}

int find_ref_vertex(void){

int i;                     /* Finds the lowest, leftmost, closest vertex */
int j=0;
int ref1[Max_Vertices];
int ref2[Max_Vertices];
int ref1_pnt=0;
int ref2_pnt=0;

float x_min;
float y_min;
float z_min;

z_min=v_world[0].z;

for (i=0;i<v_num;i++)
   if (v_world[i].z<z_min) z_min=v_world[i].z;

for (i=0;i<v_num;i++)
   if (v_world[i].z==z_min){
     ref1[ref1_pnt]=i;
     ref1_pnt++;}

y_min=v_world[ref1[0]].y;

for (i=0;i<ref1_pnt;i++)
   if (v_world[ref1[i]].y<y_min) y_min=v_world[ref1[i]].y;

for (i=0;i<ref1_pnt;i++)
   if (v_world[ref1[i]].y==y_min){
       ref2[ref2_pnt]=ref1[i];
       ref2_pnt++;}

x_min=v_world[ref2[0]].x;

for (i=0;i<ref2_pnt;i++)
   if (v_world[ref2[i]].x<x_min) x_min=v_world[ref2[i]].x;

for (i=0;i<ref2_pnt;i++)
   if (v_world[ref2[i]].x==x_min) j=ref2[i];

return j;}

void device_calc(int z){

int i;
vertex_3 v_proj;

z=-z;

for (i=0;i<v_num;i++){

   v_proj.x=d*v_world[i].x/(d+(v_world[i].z)-z);
   v_proj.y=d*v_world[i].y/(d+(v_world[i].z)-z);
   v_device[i].x=(470*(v_proj.x-border.left))/(border.right-border.left);
   v_device[i].y=(v_proj.y-border.top)*325/(border.bottom-border.top);}

return;}

void display_object(range mark,int mark_flag){

int i;

    hide_mouse_cursor();
    page_number=1-page_number;
    setactivepage(page_number);
    setviewport(1,26,469,348,1);
    clearviewport();

    if (mark_flag==TRUE){
       setcolor (12);
       rectangle(mark.left,mark.top-25,mark.right,mark.bottom-25);
       setfillstyle(1,12);
       floodfill(mark.left+1,mark.top-24,12);}

    for (i=0;i<e_num;i++)
       if (link[v_world[E[i].v1].link].display){
            setcolor(E[i].color);
            line(v_device[E[i].v1].x,v_device[E[i].v1].y,
            v_device[E[i].v2].x,v_device[E[i].v2].y);}

    setviewport(0,0,H,V,0);
    setvisualpage(page_number);
    setactivepage(page_number);
    set_mouse_page(page_number);
    show_mouse_cursor();

return;}

void display_axes(void){

int i;
int x,y;
int zx,zy;
float left,right,bottom,top;

left=border.left;
right=border.right;
bottom=border.bottom;
top=border.top;

   x=(470*(-left))/fabs(right-left);
   y=(325*(top))/fabs(bottom-top);
   hide_mouse_cursor();
   setcolor(13);
   setviewport(1,26,469,348,1);
   for (i=0;i<2;i++){
      page_number=1-page_number;
      setactivepage(page_number);
      setlinestyle(3,0,1);
      line(1,y,469,y);
      line(x,1,x,323);
      setlinestyle(0,0,1);
      line(5,y-5,1,y);
      line(5,y+5,1,y);
      line(464,y-5,469,y);
      line(464,y+5,469,y);
      line(x-5,6,x,1);
      line(x+5,6,x,1);
      line(x-5,318,x,323);
      line(x+5,318,x,323);
      outtextxy(10,y+5,"-x");
      display_int(10,y-10,border.left);
      outtextxy(445,y+5,"+x");
      display_int(420,y-10,border.right);
      outtextxy(x+5,10,"+y");
      display_int(x-45,10,border.top);
      outtextxy(x+5,308,"-y");
      display_int(x-45,308,border.bottom);
      outtextxy(410,5,"+z out");
      outtextxy(410,15,"-z in");}

   setviewport(0,0,H,V,0);
   setcolor(15);
   setlinestyle(0,0,1);
   show_mouse_cursor();
   return;}

void display_joint_axes(int z){

int i,x,y;
int axis=0;

vertex_3 v_proj1;
vertex_3 v_proj2;
float x1,x2,y1,y2;

if (design_choice==4) return;

z=-z;

setcolor(15);
setviewport(1,26,469,348,1);
settextstyle(0,0,0);
hide_mouse_cursor();

for (i=0;i<l_num;i++){
   if (link[i].display && link[i].o.link && link[i].z.link){
      v_proj1.x=d*link[i].o.x/(d+(link[i].o.z)-z);
      v_proj1.y=d*link[i].o.y/(d+(link[i].o.z)-z);
      x1=(470*(v_proj1.x-border.left))/(border.right-border.left);
      y1=(v_proj1.y-border.top)*325/(border.bottom-border.top);
      v_proj2.x=d*link[i].z.x/(d+(link[i].z.z)-z);
      v_proj2.y=d*link[i].z.y/(d+(link[i].z.z)-z);
      x2=(470*(v_proj2.x-border.left))/(border.right-border.left);
      y2=(v_proj2.y-border.top)*325/(border.bottom-border.top);
      line(x1,y1,x2,y2);
      x=(int) x2;
      y=(int) y2;
      if (y>0){
         if ((joint[0].type==3)&&(i==0))
            outtextxy(x+1,y+1,"a");
         else{
            outtextxy(x+1,y+1,"z");
            display_int(x+4,y+4,axis);}}}

   if (link[i].display && link[i].o.link && link[i].x.link){
         v_proj1.x=d*link[i].o.x/(d+(link[i].o.z)-z);
         v_proj1.y=d*link[i].o.y/(d+(link[i].o.z)-z);
         x1=(470*(v_proj1.x-border.left))/(border.right-border.left);
         y1=(v_proj1.y-border.top)*325/(border.bottom-border.top);
         v_proj2.x=d*link[i].x.x/(d+(link[i].x.z)-z);
         v_proj2.y=d*link[i].x.y/(d+(link[i].x.z)-z);
         x2=(470*(v_proj2.x-border.left))/(border.right-border.left);
         y2=(v_proj2.y-border.top)*325/(border.bottom-border.top);
         line(x1,y1,x2,y2);
         x=(int) x2;
         y=(int) y2;
         if (y>0){
            if ((joint[0].type==3)&&(i==0))
               outtextxy(x+1,y+1,"n");
            else{
               outtextxy(x+1,y+1,"x");
               display_int(x+4,y+4,axis);}}}

   if (i<Max_Links-1)
      if ((link[i+1].object!=link[i].object)&&(design_choice!=3))
         axis=0; else axis++;}

if ((joint[0].type==3)&&(j_num>0)){
   if (joint[0].o1.link && joint[0].z1.link==TRUE){
      v_proj1.x=d*joint[0].o1.x/(d+(joint[0].o1.z)-z);
      v_proj1.y=d*joint[0].o1.y/(d+(joint[0].o1.z)-z);
      x1=(470*(v_proj1.x-border.left))/(border.right-border.left);
      y1=(v_proj1.y-border.top)*325/(border.bottom-border.top);
      v_proj2.x=d*joint[0].z1.x/(d+(joint[0].z1.z)-z);
      v_proj2.y=d*joint[0].z1.y/(d+(joint[0].z1.z)-z);
      x2=(470*(v_proj2.x-border.left))/(border.right-border.left);
      y2=(v_proj2.y-border.top)*325/(border.bottom-border.top);
      line(x1,y1,x2,y2);
      x=(int) x2;
      y=(int) y2;
      if (y>0) outtextxy(x+1,y+1,"r2");}

   if (joint[0].o2.link && joint[0].z2.link){
      v_proj1.x=d*joint[0].o2.x/(d+(joint[0].o2.z)-z);
      v_proj1.y=d*joint[0].o2.y/(d+(joint[0].o2.z)-z);
      x1=(470*(v_proj1.x-border.left))/(border.right-border.left);
      y1=(v_proj1.y-border.top)*325/(border.bottom-border.top);
      v_proj2.x=d*joint[0].z2.x/(d+(joint[0].z2.z)-z);
      v_proj2.y=d*joint[0].z2.y/(d+(joint[0].z2.z)-z);
      x2=(470*(v_proj2.x-border.left))/(border.right-border.left);
      y2=(v_proj2.y-border.top)*325/(border.bottom-border.top);
      line(x1,y1,x2,y2);
      x=(int) x2;
      y=(int) y2;
      if (y>0) outtextxy(x+1,y+1,"r3");}}

setviewport(0,0,H,V,0);
settextstyle(0,0,1);
show_mouse_cursor();
return;}


void rotate_object(int j,double theta){

int i;

int repeat;
float temp_v;

double world_x,world_y,world_z;
double A,B,C,D,E,F,G,H,I;
double a,b,c,r;
double tx,ty,tz;
double tran_x,tran_y,tran_z;
double sn,cs;

theta=-theta;

if (joint[j].type==2){

   tx=theta*(joint[j].z1.x-joint[j].o1.x);
   ty=theta*(joint[j].z1.y-joint[j].o1.y);
   tz=theta*(joint[j].z1.z-joint[j].o1.z);

   for (i=0;i<v_num;i++)
      if (joint[j].rot_l[v_world[i].link]==1){
         world_x=v_world[i].x;
         world_y=v_world[i].y;
         world_z=v_world[i].z;

         v_world[i].x=world_x+tx;
         v_world[i].y=world_y+ty;
         v_world[i].z=world_z+tz;}

   for (i=0;i<j_num;i++)
      if (joint[j].rot_j[i]==1){
         world_x=joint[i].o1.x;
         world_y=joint[i].o1.y;
         world_z=joint[i].o1.z;

         joint[i].o1.x=world_x+tx;
         joint[i].o1.y=world_y+ty;
         joint[i].o1.z=world_z+tz;

         world_x=joint[i].o2.x;
         world_y=joint[i].o2.y;
         world_z=joint[i].o2.z;

         joint[i].o2.x=world_x+tx;
         joint[i].o2.y=world_y+ty;
         joint[i].o2.z=world_z+tz;

         world_x=joint[i].z2.x;
         world_y=joint[i].z2.y;
         world_z=joint[i].z2.z;

         joint[i].z2.x=world_x+tx;
         joint[i].z2.y=world_y+ty;
         joint[i].z2.z=world_z+tz;

         world_x=joint[i].z1.x;
         world_y=joint[i].z1.y;
         world_z=joint[i].z1.z;

         joint[i].z1.x=world_x+tx;
         joint[i].z1.y=world_y+ty;
         joint[i].z1.z=world_z+tz;}

   for (i=0;i<l_num;i++)
      if (joint[j].rot_l[i]==1){
         world_x=link[i].o.x;
         world_y=link[i].o.y;
         world_z=link[i].o.z;

         link[i].o.x=world_x+tx;
         link[i].o.y=world_y+ty;
         link[i].o.z=world_z+tz;

         world_x=link[i].x.x;
         world_y=link[i].x.y;
         world_z=link[i].x.z;

         link[i].x.x=world_x+tx;
         link[i].x.y=world_y+ty;
         link[i].x.z=world_z+tz;

         world_x=link[i].z.x;
         world_y=link[i].z.y;
         world_z=link[i].z.z;

         link[i].z.x=world_x+tx;
         link[i].z.y=world_y+ty;
         link[i].z.z=world_z+tz;}

   return;}

if (joint[j].type==1) repeat=2; else repeat=1;

while (repeat>0){

joint[j].z1.x=joint[j].z1.x-joint[j].o1.x;
joint[j].z1.y=joint[j].z1.y-joint[j].o1.y;
joint[j].z1.z=joint[j].z1.z-joint[j].o1.z;

r=sqrt((joint[j].z1.x*joint[j].z1.x)+(joint[j].z1.y*joint[j].z1.y)
     +(joint[j].z1.z*joint[j].z1.z));

if (r==0){
   display_error(5);
   joint[j].z1.x=joint[j].z1.x+joint[j].o1.x;
   joint[j].z1.y=joint[j].z1.y+joint[j].o1.y;
   joint[j].z1.z=joint[j].z1.z+joint[j].o1.z;
   return;}

a=joint[j].z1.x/r;
b=joint[j].z1.y/r;
c=joint[j].z1.z/r;

sn=sin(theta);
cs=cos(theta);

A=(a*a)+(1-(a*a))*cs;
B=a*b*(1-cs)+c*sn;
C=a*c*(1-cs)-b*sn;
D=a*b*(1-cs)-c*sn;
E=(b*b)+(1-(b*b))*cs;
F=b*c*(1-cs)+a*sn;
G=a*c*(1-cs)+b*sn;
H=b*c*(1-cs)-a*sn;
I=(c*c)+(1-(c*c))*cs;

tx=-joint[j].o1.x*A-joint[j].o1.y*D-joint[j].o1.z*G+joint[j].o1.x;
ty=-joint[j].o1.x*B-joint[j].o1.y*E-joint[j].o1.z*H+joint[j].o1.y;
tz=-joint[j].o1.x*C-joint[j].o1.y*F-joint[j].o1.z*I+joint[j].o1.z;

joint[j].z1.x=joint[j].z1.x+joint[j].o1.x;
joint[j].z1.y=joint[j].z1.y+joint[j].o1.y;
joint[j].z1.z=joint[j].z1.z+joint[j].o1.z;

if (j<j_num-1){

   tran_x=(joint[j+1].o1.x*A+joint[j+1].o1.y*D
       +joint[j+1].o1.z*G+tx)-joint[j+1].o1.x;
   tran_y=(joint[j+1].o1.x*B+joint[j+1].o1.y*E
       +joint[j+1].o1.z*H+ty)-joint[j+1].o1.y;
   tran_z=(joint[j+1].o1.x*C+joint[j+1].o1.y*F
       +joint[j+1].o1.z*I+tz)-joint[j+1].o1.z;}

for (i=0;i<v_num;i++){

   if (joint[j].rot_l[v_world[i].link]==1){

      world_x=v_world[i].x;
      world_y=v_world[i].y;
      world_z=v_world[i].z;

      v_world[i].x=world_x*A+world_y*D+world_z*G+tx;
      v_world[i].y=world_x*B+world_y*E+world_z*H+ty;
      v_world[i].z=world_x*C+world_y*F+world_z*I+tz;}

   if (joint[j].rot_l[v_world[i].link]==2){
        v_world[i].x=v_world[i].x+tran_x;
        v_world[i].y=v_world[i].y+tran_y;
        v_world[i].z=v_world[i].z+tran_z;}}

for (i=0;i<j_num;i++){
   if ((joint[j].rot_j[i]==1)&&(joint[j].type!=1)){

      world_x=joint[i].o1.x;
      world_y=joint[i].o1.y;
      world_z=joint[i].o1.z;

      joint[i].o1.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].o1.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].o1.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].o2.x;
      world_y=joint[i].o2.y;
      world_z=joint[i].o2.z;

      joint[i].o2.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].o2.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].o2.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].z2.x;
      world_y=joint[i].z2.y;
      world_z=joint[i].z2.z;

      joint[i].z2.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].z2.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].z2.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].z1.x;
      world_y=joint[i].z1.y;
      world_z=joint[i].z1.z;

      joint[i].z1.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].z1.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].z1.z=world_x*C+world_y*F+world_z*I+tz;}

   if ((joint[j].rot_j[i]==2)&&(joint[j].type!=1)){

      joint[i].o1.x=joint[i].o1.x+tran_x;
      joint[i].o1.y=joint[i].o1.y+tran_y;
      joint[i].o1.z=joint[i].o1.z+tran_z;

      joint[i].o2.x=joint[i].o2.x+tran_x;
      joint[i].o2.y=joint[i].o2.y+tran_y;
      joint[i].o2.z=joint[i].o2.z+tran_z;

      joint[i].z2.x=joint[i].z2.x+tran_x;
      joint[i].z2.y=joint[i].z2.y+tran_y;
      joint[i].z2.z=joint[i].z2.z+tran_z;

      joint[i].z1.x=joint[i].z1.x+tran_x;
      joint[i].z1.y=joint[i].z1.y+tran_y;
      joint[i].z1.z=joint[i].z1.z+tran_z;}}

for (i=0;i<l_num;i++){

      if ((joint[j].rot_l[i]==1)&&(joint[j].type!=1)){

         world_x=link[i].o.x;
         world_y=link[i].o.y;
         world_z=link[i].o.z;

         link[i].o.x=world_x*A+world_y*D+world_z*G+tx;
         link[i].o.y=world_x*B+world_y*E+world_z*H+ty;
         link[i].o.z=world_x*C+world_y*F+world_z*I+tz;

         world_x=link[i].x.x;
         world_y=link[i].x.y;
         world_z=link[i].x.z;

         link[i].x.x=world_x*A+world_y*D+world_z*G+tx;
         link[i].x.y=world_x*B+world_y*E+world_z*H+ty;
         link[i].x.z=world_x*C+world_y*F+world_z*I+tz;

         world_x=link[i].z.x;
         world_y=link[i].z.y;
         world_z=link[i].z.z;

         link[i].z.x=world_x*A+world_y*D+world_z*G+tx;
         link[i].z.y=world_x*B+world_y*E+world_z*H+ty;
         link[i].z.z=world_x*C+world_y*F+world_z*I+tz;}

      if ((joint[j].rot_l[i]==2)&&(joint[j].type!=1)){

         link[i].o.x=link[i].o.x+tran_x;
         link[i].o.y=link[i].o.y+tran_y;
         link[i].o.z=link[i].o.z+tran_z;

         link[i].x.x=link[i].x.x+tran_x;
         link[i].x.y=link[i].x.y+tran_y;
         link[i].x.z=link[i].x.z+tran_z;

         link[i].z.x=link[i].z.x+tran_x;
         link[i].z.y=link[i].z.y+tran_y;
         link[i].z.z=link[i].z.z+tran_z;}}

repeat--;

if (joint[j].type==1){
   temp_v=joint[j].o1.x;
   joint[j].o1.x=joint[j].o2.x;
   joint[j].o2.x=temp_v;
   temp_v=joint[j].o1.y;
   joint[j].o1.y=joint[j].o2.y;
   joint[j].o2.y=temp_v;
   temp_v=joint[j].o1.z;
   joint[j].o1.z=joint[j].o2.z;
   joint[j].o2.z=temp_v;
   temp_v=joint[j].z2.x;
   joint[j].z2.x=joint[j].z1.x;
   joint[j].z1.x=temp_v;
   temp_v=joint[j].z2.y;
   joint[j].z2.y=joint[j].z1.y;
   joint[j].z1.y=temp_v;
   temp_v=joint[j].z2.z;
   joint[j].z2.z=joint[j].z1.z;
   joint[j].z1.z=temp_v;
   for (i=0;i<l_num;i++)
      if (joint[j].rot_l[i]==1) joint[j].rot_l[i]=3;
      else if (joint[j].rot_l[i]==3) joint[j].rot_l[i]=1;}}

return;}


void rotate_object_x(double theta,int mark_flag){

int i;
float y,z;

   for (i=0;i<v_num;i++)
      if (link[v_world[i].link].display){
         y=v_world[i].y*cos(theta)-v_world[i].z*sin(theta);
         z=v_world[i].y*sin(theta)+v_world[i].z*cos(theta);
         v_world[i].y=y;
         v_world[i].z=z;}

   for (i=0;i<j_num;i++)
      if (!mark_flag||(object_joints[i]==marked_object)){
           y=joint[i].o1.y*cos(theta)-joint[i].o1.z*sin(theta);
           z=joint[i].o1.y*sin(theta)+joint[i].o1.z*cos(theta);
           joint[i].o1.y=y;
           joint[i].o1.z=z;
           y=joint[i].o2.y*cos(theta)-joint[i].o2.z*sin(theta);
           z=joint[i].o2.y*sin(theta)+joint[i].o2.z*cos(theta);
           joint[i].o2.y=y;
           joint[i].o2.z=z;
           y=joint[i].z2.y*cos(theta)-joint[i].z2.z*sin(theta);
           z=joint[i].z2.y*sin(theta)+joint[i].z2.z*cos(theta);
           joint[i].z2.y=y;
           joint[i].z2.z=z;
           y=joint[i].z1.y*cos(theta)-joint[i].z1.z*sin(theta);
           z=joint[i].z1.y*sin(theta)+joint[i].z1.z*cos(theta);
           joint[i].z1.y=y;
           joint[i].z1.z=z;}

   for (i=0;i<l_num;i++)
      if (link[i].display){
         y=link[i].o.y*cos(theta)-link[i].o.z*sin(theta);
         z=link[i].o.y*sin(theta)+link[i].o.z*cos(theta);
         link[i].o.y=y;
         link[i].o.z=z;
         y=link[i].x.y*cos(theta)-link[i].x.z*sin(theta);
         z=link[i].x.y*sin(theta)+link[i].x.z*cos(theta);
         link[i].x.y=y;
         link[i].x.z=z;
         y=link[i].z.y*cos(theta)-link[i].z.z*sin(theta);
         z=link[i].z.y*sin(theta)+link[i].z.z*cos(theta);
         link[i].z.y=y;
         link[i].z.z=z;}

return;}

void rotate_object_y(double theta,int mark_flag){

int i;
float x,z;

   for (i=0;i<v_num;i++)
      if (link[v_world[i].link].display){
         x=v_world[i].x*cos(theta)-v_world[i].z*sin(theta);
         z=v_world[i].x*sin(theta)+v_world[i].z*cos(theta);
         v_world[i].x=x;
         v_world[i].z=z;}

   for (i=0;i<j_num;i++)
      if (!mark_flag||(object_joints[i]==marked_object)){
           x=joint[i].o1.x*cos(theta)-joint[i].o1.z*sin(theta);
           z=joint[i].o1.x*sin(theta)+joint[i].o1.z*cos(theta);
           joint[i].o1.x=x;
           joint[i].o1.z=z;
           x=joint[i].o2.x*cos(theta)-joint[i].o2.z*sin(theta);
           z=joint[i].o2.x*sin(theta)+joint[i].o2.z*cos(theta);
           joint[i].o2.x=x;
           joint[i].o2.z=z;
           x=joint[i].z2.x*cos(theta)-joint[i].z2.z*sin(theta);
           z=joint[i].z2.x*sin(theta)+joint[i].z2.z*cos(theta);
           joint[i].z2.x=x;
           joint[i].z2.z=z;
           x=joint[i].z1.x*cos(theta)-joint[i].z1.z*sin(theta);
           z=joint[i].z1.x*sin(theta)+joint[i].z1.z*cos(theta);
           joint[i].z1.x=x;
           joint[i].z1.z=z;}

   for (i=0;i<l_num;i++)
      if (link[i].display){
         x=link[i].o.x*cos(theta)-link[i].o.z*sin(theta);
         z=link[i].o.x*sin(theta)+link[i].o.z*cos(theta);
         link[i].o.x=x;
         link[i].o.z=z;
         x=link[i].x.x*cos(theta)-link[i].x.z*sin(theta);
         z=link[i].x.x*sin(theta)+link[i].x.z*cos(theta);
         link[i].x.x=x;
         link[i].x.z=z;
         x=link[i].z.x*cos(theta)-link[i].z.z*sin(theta);
         z=link[i].z.x*sin(theta)+link[i].z.z*cos(theta);
         link[i].z.x=x;
         link[i].z.z=z;}

return;}

void rotate_object_z(double theta,int mark_flag){

int i;
float x,y;

   for (i=0;i<v_num;i++)
      if (link[v_world[i].link].display){
         x=v_world[i].x*cos(theta)-v_world[i].y*sin(theta);
         y=v_world[i].x*sin(theta)+v_world[i].y*cos(theta);
         v_world[i].x=x;
         v_world[i].y=y;}

   for (i=0;i<j_num;i++)
      if (!mark_flag||(object_joints[i]==marked_object)){
           x=joint[i].o1.x*cos(theta)-joint[i].o1.y*sin(theta);
           y=joint[i].o1.x*sin(theta)+joint[i].o1.y*cos(theta);
           joint[i].o1.x=x;
           joint[i].o1.y=y;
           x=joint[i].o2.x*cos(theta)-joint[i].o2.y*sin(theta);
           y=joint[i].o2.x*sin(theta)+joint[i].o2.y*cos(theta);
           joint[i].o2.x=x;
           joint[i].o2.y=y;
           x=joint[i].z2.x*cos(theta)-joint[i].z2.y*sin(theta);
           y=joint[i].z2.x*sin(theta)+joint[i].z2.y*cos(theta);
           joint[i].z2.x=x;
           joint[i].z2.y=y;
           x=joint[i].z1.x*cos(theta)-joint[i].z1.y*sin(theta);
           y=joint[i].z1.x*sin(theta)+joint[i].z1.y*cos(theta);
           joint[i].z1.x=x;
           joint[i].z1.y=y;}

   for (i=0;i<l_num;i++)
      if (link[i].display){
         x=link[i].o.x*cos(theta)-link[i].o.y*sin(theta);
         y=link[i].o.x*sin(theta)+link[i].o.y*cos(theta);
         link[i].o.x=x;
         link[i].o.y=y;
         x=link[i].x.x*cos(theta)-link[i].x.y*sin(theta);
         y=link[i].x.x*sin(theta)+link[i].x.y*cos(theta);
         link[i].x.x=x;
         link[i].x.y=y;
         x=link[i].z.x*cos(theta)-link[i].z.y*sin(theta);
         y=link[i].z.x*sin(theta)+link[i].z.y*cos(theta);
         link[i].z.x=x;
         link[i].z.y=y;}

return;}

int get_color(void){
                   /* allows the user to choose a color */
int i;
int color;

hide_mouse_cursor();

display_menu(0,7,15,color_range[0],color_menu,num_color_menus);

setcolor(12);

outtextxy(275,90,"<ESC>");

for (i=0;i<8;i++){
   setcolor(i);
   rectangle(110,(113+i*15),120,(123+i*15));
   setfillstyle(1,i);
   floodfill(111,(114+i*15),i);

   setcolor(i+8);
   rectangle(225,(113+i*15),235,(123+i*15));
   setfillstyle(1,i+8);
   floodfill(226,(114+i*15),i+8);}

show_mouse_cursor();

color=get_choice(color_choice,num_color_choices,0,FALSE);

if (color==16) color=-1;

return color;}

void rotate_object_cm(double theta,int axis_num,int mark_flag){

/* Rotates object about an axis defined by drawing a line from
   its center of mass in the +x, +y or +z directions.  Axis num
   may be 1, 2 or 3 representing the x, y or z axis respectively. */

int i;
int num_v=0;
double cm_x=0;
double cm_y=0;
double cm_z=0;
double world_x,world_y,world_z;
double A,B,C,D,E,F,G,H,I;
double a=0;
double b=0;
double c=0;
double r;
double tx,ty,tz;
double sn,cs;

theta=-theta;

for (i=0;i<v_num;i++)
   if (link[v_world[i].link].display){
      cm_x=cm_x+v_world[i].x;
      cm_y=cm_y+v_world[i].y;
      cm_z=cm_z+v_world[i].z;
      num_v++;}

cm_x=cm_x/num_v;
cm_y=cm_y/num_v;
cm_z=cm_z/num_v;

if (axis_num==1) a=1.0;
if (axis_num==2) b=1.0;
if (axis_num==3) c=1.0;

sn=sin(theta);
cs=cos(theta);

A=(a*a)+(1-(a*a))*cs;
B=a*b*(1-cs)+c*sn;
C=a*c*(1-cs)-b*sn;
D=a*b*(1-cs)-c*sn;
E=(b*b)+(1-(b*b))*cs;
F=b*c*(1-cs)+a*sn;
G=a*c*(1-cs)+b*sn;
H=b*c*(1-cs)-a*sn;
I=(c*c)+(1-(c*c))*cs;

tx=-cm_x*A-cm_y*D-cm_z*G+cm_x;
ty=-cm_x*B-cm_y*E-cm_z*H+cm_y;
tz=-cm_x*C-cm_y*F-cm_z*I+cm_z;

for (i=0;i<v_num;i++)

   if (link[v_world[i].link].display){

      world_x=v_world[i].x;
      world_y=v_world[i].y;
      world_z=v_world[i].z;

      v_world[i].x=world_x*A+world_y*D+world_z*G+tx;
      v_world[i].y=world_x*B+world_y*E+world_z*H+ty;
      v_world[i].z=world_x*C+world_y*F+world_z*I+tz;}

for (i=0;i<j_num;i++)

   if (!mark_flag||(object_joints[i]==marked_object)){

      world_x=joint[i].o1.x;
      world_y=joint[i].o1.y;
      world_z=joint[i].o1.z;

      joint[i].o1.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].o1.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].o1.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].z1.x;
      world_y=joint[i].z1.y;
      world_z=joint[i].z1.z;

      joint[i].z1.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].z1.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].z1.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].o2.x;
      world_y=joint[i].o2.y;
      world_z=joint[i].o2.z;

      joint[i].o2.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].o2.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].o2.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=joint[i].z2.x;
      world_y=joint[i].z2.y;
      world_z=joint[i].z2.z;

      joint[i].z2.x=world_x*A+world_y*D+world_z*G+tx;
      joint[i].z2.y=world_x*B+world_y*E+world_z*H+ty;
      joint[i].z2.z=world_x*C+world_y*F+world_z*I+tz;}

for (i=0;i<l_num;i++)

   if (link[i].display){

      world_x=link[i].o.x;
      world_y=link[i].o.y;
      world_z=link[i].o.z;

      link[i].o.x=world_x*A+world_y*D+world_z*G+tx;
      link[i].o.y=world_x*B+world_y*E+world_z*H+ty;
      link[i].o.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=link[i].x.x;
      world_y=link[i].x.y;
      world_z=link[i].x.z;

      link[i].x.x=world_x*A+world_y*D+world_z*G+tx;
      link[i].x.y=world_x*B+world_y*E+world_z*H+ty;
      link[i].x.z=world_x*C+world_y*F+world_z*I+tz;

      world_x=link[i].z.x;
      world_y=link[i].z.y;
      world_z=link[i].z.z;

      link[i].z.x=world_x*A+world_y*D+world_z*G+tx;
      link[i].z.y=world_x*B+world_y*E+world_z*H+ty;
      link[i].z.z=world_x*C+world_y*F+world_z*I+tz;}

return;}
