#pragma once
#include "decoration.h"
namespace pet {
// Original MIT geometric animal line drawings; normalized 24-DIP canvas.
inline void drawAnimalIcon(HDC dc,int animal,float x,float y,float side,COLORREF color){
 using namespace Gdiplus;Graphics g(dc);g.SetSmoothingMode(SmoothingModeAntiAlias);g.TranslateTransform(x,y);g.ScaleTransform(side/24,side/24);
 Pen p(Color(255,GetRValue(color),GetGValue(color),GetBValue(color)),1.6f);p.SetStartCap(LineCapRound);p.SetEndCap(LineCapRound);p.SetLineJoin(LineJoinRound);
 auto line=[&](float a,float b,float c,float d){g.DrawLine(&p,a,b,c,d);};auto oval=[&](float a,float b,float c,float d){g.DrawEllipse(&p,a,b,c,d);};
 auto path=[&](std::initializer_list<PointF>points){std::vector<PointF>v(points);g.DrawLines(&p,v.data(),INT(v.size()));};
 auto face=[&]{oval(5,7,14,14);oval(8,12,1,1);oval(15,12,1,1);line(11,16,13,16);};
 switch(animal){
 case 0: path({{5,11},{4,3},{10,7}});path({{14,7},{20,3},{19,11}});face();line(3,15,7,16);line(17,16,21,15);break; // cat
 case 1: face();path({{6,7},{2,6},{2,15},{5,16}});path({{18,7},{22,6},{22,15},{19,16}});oval(9,15,6,4);break; // dog
 case 2: oval(6,1,4,10);oval(14,1,4,10);face();break; // rabbit
 case 3: oval(4,8,14,12);oval(18,10,4,5);line(6,19,5,22);line(15,19,16,22);path({{7,12},{11,9},{15,12},{14,17},{9,18},{7,12}});line(4,14,1,16);break; // turtle
 case 4: oval(6,3,12,17);oval(13,7,1,1);path({{18,9},{22,12},{17,13}});g.DrawArc(&p,8.f,10.f,7.f,7.f,40.f,240.f);path({{9,19},{5,23},{14,20}});line(11,2,14,3);break; // parrot
 case 5: oval(3,7,15,11);path({{18,11},{23,6},{22,19},{18,15}});path({{8,7},{11,3},{14,7}});oval(6,11,1,1);break; // fish
 case 6: oval(3,3,6,6);oval(15,3,6,6);face();oval(7,10,4,5);oval(13,10,4,5);line(11,17,13,17);break; // panda
 case 7: path({{4,12},{3,2},{10,7},{14,7},{21,2},{20,12},{16,19},{12,22},{8,19},{4,12}});path({{5,13},{12,18},{19,13}});line(8,11,9,12);line(15,12,16,11);break; // fox
 }
}
}
