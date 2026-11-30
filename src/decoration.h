#pragma once
#include "ui_theme.h"
#include "appearance_logic.h"
#include "nameplate_layout.h"
#include <objidl.h>
#include <gdiplus.h>
namespace pet {
inline void disableAccessoryShadow(HWND window){DWMNCRENDERINGPOLICY policy=DWMNCRP_DISABLED;DwmSetWindowAttribute(window,DWMWA_NCRENDERING_POLICY,&policy,sizeof(policy));int corner=1;DwmSetWindowAttribute(window,DWMWINDOWATTRIBUTE(33),&corner,sizeof(corner));BOOL disabled=TRUE;DwmSetWindowAttribute(window,DWMWA_TRANSITIONS_FORCEDISABLED,&disabled,sizeof(disabled));}
struct DecorationPalette{unsigned background,border,text,detail;};
inline constexpr std::array<DecorationPalette,12> decorationPalettes{{
 {0xffffff,0x9098aa,0x202a3a,0xb6c5de},{0xffedf5,0xc4538d,0x68324f,0xef9bbb},
 {0xffe7ef,0xd24772,0x72223c,0xf69eb5},{0xfff6d8,0xc18c26,0x59431b,0xffd25d},
 {0xedf8ff,0x71aec9,0x2c5269,0xb9e4f1},{0xf2ebff,0xa084ca,0x56416c,0xccb4eb},
 {0xe5e9f0,0x414c69,0x263047,0x92a3cb},{0xfff2d9,0xb78a35,0x5e411d,0xe5bc65},
 {0xffeff6,0xc47798,0x6e4059,0xf4b4cd},{0xedf7e7,0x759b64,0x38582f,0xa7cc8a},
 {0xe3faf9,0x5ba6b2,0x2b5d6d,0xa5dedb},{0x292645,0xaaa0d7,0xf6edff,0xddccff}}};
inline Gdiplus::Color vectorColor(unsigned rgb,int alpha=255){return Gdiplus::Color(BYTE(alpha),BYTE(rgb>>16),BYTE(rgb>>8),BYTE(rgb));}
inline DecorationPalette paletteFor(const PanelStyle&s,const UITheme&theme,bool bubble){int i=decorationIndex(s.id);auto p=decorationPalettes[size_t(i)];if(!i){auto rgb=[](COLORREF c){return unsigned(GetRValue(c))<<16|unsigned(GetGValue(c))<<8|GetBValue(c);};p.background=bubble?0xfff8eb:rgb(theme.card);p.text=bubble?0x4d414c:rgb(theme.foreground);p.border=rgb(theme.muted);}if(s.customColors){p.background=s.background;p.border=s.border;p.text=s.text;}if(theme.contrast){auto rgb=[](COLORREF c){return unsigned(GetRValue(c))<<16|unsigned(GetGValue(c))<<8|GetBValue(c);};p={rgb(GetSysColor(COLOR_WINDOW)),rgb(GetSysColor(COLOR_WINDOWTEXT)),rgb(GetSysColor(COLOR_WINDOWTEXT)),rgb(GetSysColor(COLOR_HIGHLIGHT))};}return p;}
inline void roundPath(Gdiplus::GraphicsPath&path,Gdiplus::RectF r,float diameter){float d=std::max(1.f,std::min({diameter,r.Width,r.Height}));path.AddArc(r.X,r.Y,d,d,180,90);path.AddArc(r.GetRight()-d,r.Y,d,d,270,90);path.AddArc(r.GetRight()-d,r.GetBottom()-d,d,d,0,90);path.AddArc(r.X,r.GetBottom()-d,d,d,90,90);path.CloseFigure();}
// Original geometric motifs. Fixed-size endpoints are never stretched with text.
inline void decorationMotif(Gdiplus::Graphics&g,int style,float x,float y,float s,const DecorationPalette&p){
 using namespace Gdiplus;SolidBrush ink(vectorColor(p.detail)),line(vectorColor(p.border)),paper(vectorColor(p.background));Pen pen(vectorColor(p.border),std::max(1.f,s));
 auto ellipse=[&](float a,float b,float w,float h){g.FillEllipse(&ink,x+a*s,y+b*s,w*s,h*s);};
 if(style==1){ellipse(-5,-1,10,7);for(auto point:{PointF(-6,-6),PointF(-2,-8),PointF(3,-7),PointF(6,-4)})ellipse(point.X-2,point.Y-2,3.5f,4.5f);}
 else if(style==2){GraphicsPath heart;heart.AddBezier(x,y+6*s,x-15*s,y-2*s,x-5*s,y-14*s,x,y-5*s);heart.AddBezier(x,y-5*s,x+5*s,y-14*s,x+15*s,y-2*s,x,y+6*s);g.FillPath(&ink,&heart);g.DrawPath(&pen,&heart);}
 else if(style==3){PointF pts[10];for(int i=0;i<10;++i){double a=i*3.141592653589793/5-3.141592653589793/2;double rad=(i%2?3.5:8)*s;pts[i]={x+float(cos(a)*rad),y+float(sin(a)*rad)};}g.FillPolygon(&ink,pts,10);g.DrawPolygon(&pen,pts,10);g.DrawLine(&pen,x+10*s,y-10*s,x+10*s,y-4*s);g.DrawLine(&pen,x+7*s,y-7*s,x+13*s,y-7*s);}
 else if(style==4){ellipse(-9,-2,11,9);ellipse(-5,-7,12,13);ellipse(2,-3,9,10);g.DrawArc(&pen,x-9*s,y-7*s,19*s,15*s,180,180);}
 else if(style==5){PointF a[]={{x,y},{x-10*s,y-8*s},{x-11*s,y+7*s}},b[]={{x,y},{x+10*s,y-8*s},{x+11*s,y+7*s}},tail[]={{x-3*s,y+2*s},{x-6*s,y+13*s},{x,y+10*s},{x+6*s,y+13*s},{x+3*s,y+2*s}};g.FillPolygon(&ink,tail,5);g.FillPolygon(&ink,a,3);g.FillPolygon(&ink,b,3);g.DrawPolygon(&pen,a,3);g.DrawPolygon(&pen,b,3);g.FillEllipse(&line,x-2*s,y-2*s,4*s,4*s);}
 else if(style==6){g.FillRectangle(&line,x-6*s,y-6*s,12*s,12*s);g.FillRectangle(&ink,x-3*s,y-3*s,6*s,6*s);g.FillRectangle(&paper,x-s,y-s,2*s,2*s);}
 else if(style==7){PointF crown[]={{x-9*s,y+4*s},{x-11*s,y-7*s},{x-5*s,y-3*s},{x,y-11*s},{x+5*s,y-3*s},{x+11*s,y-7*s},{x+9*s,y+4*s}};g.FillPolygon(&ink,crown,7);g.DrawPolygon(&pen,crown,7);g.FillEllipse(&line,x-2*s,y-3*s,4*s,5*s);g.DrawLine(&pen,x-8*s,y+7*s,x+8*s,y+7*s);}
 else if(style==8){for(int i=0;i<5;++i){auto saved=g.Save();g.TranslateTransform(x,y);g.RotateTransform(float(i*72));g.FillEllipse(&ink,-3*s,-10*s,6*s,11*s);g.Restore(saved);}g.FillEllipse(&line,x-2*s,y-2*s,4*s,4*s);}
 else if(style==9){g.DrawBezier(&pen,x-10*s,y+9*s,x+7*s,y+8*s,x-9*s,y-8*s,x+10*s,y-10*s);for(int sign:{-1,1}){GraphicsPath leaf;leaf.AddBezier(x,y,x+sign*12*s,y-10*s,x+sign*12*s,y+3*s,x,y);g.FillPath(&ink,&leaf);g.DrawPath(&pen,&leaf);}}
 else if(style==10){GraphicsPath shell; shell.AddArc(x-10*s,y-9*s,20*s,17*s,180,180);shell.AddLine(x+10*s,y-s,x,y+7*s);shell.CloseFigure();g.FillPath(&ink,&shell);g.DrawPath(&pen,&shell);for(int i=-2;i<=2;++i)g.DrawLine(&pen,x,y+6*s,x+i*4*s,y-6*s);g.FillEllipse(&paper,x-3*s,y+2*s,6*s,6*s);g.DrawEllipse(&pen,x-3*s,y+2*s,6*s,6*s);g.DrawEllipse(&pen,x+8*s,y-10*s,3*s,3*s);}
 else if(style==11){g.FillEllipse(&ink,x-8*s,y-9*s,16*s,18*s);g.FillEllipse(&paper,x-s,y-10*s,13*s,17*s);g.DrawLine(&pen,x+10*s,y+2*s,x+10*s,y+8*s);g.DrawLine(&pen,x+7*s,y+5*s,x+13*s,y+5*s);}
}
inline void drawDecoration(Gdiplus::Graphics&g,Gdiplus::RectF full,const PanelStyle&s,const UITheme&theme,int dpi,bool bubble=false,bool tailOnTop=false,float tailX=-1){
 using namespace Gdiplus;int index=decorationIndex(s.id);float scale=float(dpi)/96;auto p=paletteFor(s,theme,bubble);float guard=std::max(1.f,scale),tail=bubble?10*scale:0;
 RectF r(full.X+guard,full.Y+guard+(tailOnTop?tail:0),std::max(1.f,full.Width-2*guard),std::max(1.f,full.Height-2*guard-tail));
 GraphicsPath path(FillModeWinding);
 if(index==6){float n=5*scale;PointF points[]={{r.X+2*n,r.Y},{r.GetRight()-2*n,r.Y},{r.GetRight()-2*n,r.Y+n},{r.GetRight()-n,r.Y+n},{r.GetRight()-n,r.Y+2*n},{r.GetRight(),r.Y+2*n},{r.GetRight(),r.GetBottom()-2*n},{r.GetRight()-n,r.GetBottom()-2*n},{r.GetRight()-n,r.GetBottom()-n},{r.GetRight()-2*n,r.GetBottom()-n},{r.GetRight()-2*n,r.GetBottom()},{r.X+2*n,r.GetBottom()},{r.X+2*n,r.GetBottom()-n},{r.X+n,r.GetBottom()-n},{r.X+n,r.GetBottom()-2*n},{r.X,r.GetBottom()-2*n},{r.X,r.Y+2*n},{r.X+n,r.Y+2*n},{r.X+n,r.Y+n},{r.X+2*n,r.Y+n}};path.AddPolygon(points,20);}
 else if(index==4){float n=std::min(8*scale,r.Height/4),segment=std::max(1.f,(r.Width-2*n)/4);path.AddBezier(r.X,r.Y+2*n,r.X,r.Y+n,r.X+n*.5f,r.Y+n,r.X+n,r.Y+n);for(int i=0;i<4;++i){float x=r.X+n+i*segment;path.AddBezier(x,r.Y+n,x+segment*.15f,r.Y,x+segment*.85f,r.Y,x+segment,r.Y+n);}path.AddBezier(r.GetRight()-n,r.Y+n,r.GetRight(),r.Y,r.GetRight(),r.Y+2*n,r.GetRight(),r.Y+2*n);path.AddLine(r.GetRight(),r.Y+2*n,r.GetRight(),r.GetBottom()-2*n);path.AddBezier(r.GetRight(),r.GetBottom()-2*n,r.GetRight(),r.GetBottom(),r.GetRight()-n,r.GetBottom(),r.GetRight()-n,r.GetBottom()-n);for(int i=3;i>=0;--i){float x=r.X+n+i*segment;path.AddBezier(x+segment,r.GetBottom()-n,x+segment*.8f,r.GetBottom(),x+segment*.2f,r.GetBottom(),x,r.GetBottom()-n);}path.AddBezier(r.X+n,r.GetBottom()-n,r.X,r.GetBottom(),r.X,r.GetBottom()-n,r.X,r.GetBottom()-2*n);path.CloseFigure();}
 else roundPath(path,r,(index==7?8:index==5?12:18)*scale);
 int alpha=!index&&!bubble&&!theme.contrast?205:255;SolidBrush background(vectorColor(p.background,alpha));Pen outline(vectorColor(p.border,index?255:100),std::max(1.f,scale));
 g.FillPath(&background,&path);g.DrawPath(&outline,&path);
 if(index==1||index==7||index==8){RectF inner(r.X+3*scale,r.Y+3*scale,r.Width-6*scale,r.Height-6*scale);GraphicsPath second;roundPath(second,inner,12*scale);Pen fine(vectorColor(p.detail),scale);g.DrawPath(&fine,&second);}
 if(bubble){float x=std::clamp(tailX<0?r.X+r.Width*.5f:tailX,r.X+12*scale,std::max(r.X+12*scale,r.GetRight()-12*scale));float y=tailOnTop?r.Y:r.GetBottom();float end=tailOnTop?full.Y+guard:full.GetBottom()-guard;PointF points[]={{x-7*scale,y},{x+7*scale,y},{x,end}};g.FillPolygon(&background,points,3);g.DrawLine(&outline,points[0],points[2]);g.DrawLine(&outline,points[1],points[2]);}
 if(index){float motif=std::min(scale,(r.Height-4*scale)/26);float cy=r.Y+r.Height*.5f;decorationMotif(g,index,r.X+14*scale,cy,motif,p);decorationMotif(g,index,r.GetRight()-14*scale,cy,motif,p);}
}
// One frame/inset contract for desktop, large previews and style thumbnails.
inline DecorationInsets nameplateInsets(const PanelStyle&style,int dpi,int scale=100){auto m=nameplateMetrics(scale,dpi,0,style.font);if(decorationIndex(style.id)){auto ornament=decorationInsets(decorationIndex(style.id),std::max(1,MulDiv(dpi,scale,100)),false);m.padX=std::max(m.padX,ornament.x);m.padY=std::max(m.padY,ornament.y);}return {m.padX+m.guard,m.padY+m.guard,0};}
inline void drawNameplateFrame(Gdiplus::Graphics&g,Gdiplus::RectF full,const PanelStyle&style,const UITheme&theme,int dpi,int scale=100){
 if(decorationIndex(style.id)||style.customColors){drawDecoration(g,full,style,theme,std::max(1,MulDiv(dpi,scale,100)));return;}
 using namespace Gdiplus;auto m=nameplateMetrics(scale,dpi,0,style.font);float inset=float(m.guard),radius=std::max(1.f,std::min({full.Height-2*m.guard-1,full.Width-2*m.guard-1,float(m.diameter)}));float right=full.GetRight()-1-m.guard,bottom=full.GetBottom()-1-m.guard;GraphicsPath path;path.AddArc(full.X+inset,full.Y+inset,radius,radius,180,90);path.AddArc(right-radius,full.Y+inset,radius,radius,270,90);path.AddArc(right-radius,bottom-radius,radius,radius,0,90);path.AddArc(full.X+inset,bottom-radius,radius,radius,90,90);path.CloseFigure();auto colors=paletteFor(style,theme,false);SolidBrush background(vectorColor(colors.background,theme.contrast?255:205));Pen border(vectorColor(colors.text,100),1);g.FillPath(&background,&path);g.DrawPath(&border,&path);
}

}
