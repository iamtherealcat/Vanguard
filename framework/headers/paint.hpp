#pragma once
#include "../../thirdparty/imgui/imgui.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <cstdio>

namespace vangaurd {
using std::string;
using Fonts=std::array<ImFont*,5>;
using V=ImVec2;
using C=unsigned;
constexpr C base=0x15161b, surface=0x1b1e24, rule=0x2c3038, blue=0x78afff, light=0x94bfff,
    ink=0x102449, muted=0x969aa6, white=0xffffff, text=0xe6e8f0, red=0xff7878, mint=0x65d9bf;
inline float unit(float x){return std::clamp(x,0.f,1.f);}
inline float smooth(float x){x=unit(x);return x*x*(3-2*x);}
inline float out(float x){x=1-unit(x);return 1-x*x*x;}
inline float mix(float a,float b,float t){return a+(b-a)*t;}
inline C blend(C a,C b,float t){
    C c=0;
    for(int i:{0,8,16})c|=C(mix(float((a>>i)&255),float((b>>i)&255),unit(t)))<<i;
    return c;
}
struct Box {
    float x,y,w,h;
    float cx()const{return x+w/2;}
    float cy()const{return y+h/2;}
    Box expand(float e)const{return {x-e,y-e,w+2*e,h+2*e};}
    Box shift(float u,float v)const{return {x+u,y+v,w,h};}
    bool has(float u,float v)const{return u>=x&&v>=y&&u<x+w&&v<y+h;}
};
inline Box tween(Box u,Box v,float t){
    return {mix(u.x,v.x,t),mix(u.y,v.y,t),mix(u.w,v.w,t),mix(u.h,v.h,t)};
}
struct Paint {
    Fonts fonts;
    ImDrawList* dl{};
    float X{},Y{},alpha=1,now=0,dt=1,mx{},my{};
    bool hit=false,enabled=true,hand=false,down=false;
    V p(float x,float y)const{return {X+x,Y+y};}
    C col(C c,float a=1)const{return IM_COL32(c>>16,(c>>8)&255,c&255,int(255*unit(alpha*a)+.5f));}
    bool over(Box b)const{return enabled&&b.has(mx,my);}
    bool click(Box b){
        if(!over(b))return false;
        hand=true;
        return hit;
    }
    void clip(Box b){dl->PushClipRect(p(b.x,b.y),p(b.x+b.w,b.y+b.h),true);}
    void pop(){dl->PopClipRect();}
    void box(Box b,float r,C c,float a=1){
        if(b.w>0&&b.h>0)dl->AddRectFilled(p(b.x,b.y),p(b.x+b.w,b.y+b.h),col(c,a),r);
    }
    void edge(Box b,float r,C c,float a=1,float width=1){
        dl->AddRect(p(b.x,b.y),p(b.x+b.w,b.y+b.h),col(c,a),r,0,width);
    }
    void glow(Box b,float r,C c,float a,float reach=12){
        for(int i=14;i>0;--i){float u=i/14.f;box(b.expand(reach*u),r+reach*u,c,a*.22f*(1-u)*(1-u));}
    }
    void gradient(Box b,float r,C from,C to,bool horizontal=false,float a=1,float z=1){
        int n=dl->VtxBuffer.Size;box(b,r,white);
        for(;n<dl->VtxBuffer.Size;n++){
            auto& v=dl->VtxBuffer[n];
            float t=unit(horizontal?(v.pos.x-X-b.x)/b.w:(v.pos.y-Y-b.y)/b.h);
            v.col=(col(blend(from,to,t))&0xffffff)|(C((v.col>>24)*unit(mix(a,z,t)))<<24);
        }
    }
    void line(float x,float y,float u,float v,C c,float a=1,float w=1){
        dl->AddLine(p(x,y),p(u,v),col(c,a),w);
    }
    void disc(float x,float y,float r,C c,float a=1){dl->AddCircleFilled(p(x,y),r,col(c,a),32);}
    void ring(float x,float y,float r,C c,float a=1,float w=1){dl->AddCircle(p(x,y),r,col(c,a),40,w);}
    void arc(float x,float y,float r,float s,float end,C c,float a=1,float w=1){
        dl->PathArcTo(p(x,y),r,s,end,28);dl->PathStroke(col(c,a),0,w);
    }
    float fs(float size,int f)const{return size*(f==4?1.f:1.215f);}
    float width(const string& s,float sz,int f=0)const{return fonts[f]->CalcTextSizeA(fs(sz,f),10000,0,s.c_str()).x;}
    void label(float x,float y,const string& s,float sz,C c=text,int f=0,float align=0,float a=1){
        if(alpha*a<=0||s.empty())return;
        dl->AddText(fonts[f],fs(sz,f),p(roundf(x-align*width(s,sz,f)),roundf(y-fs(sz,f)*.5f)),col(c,a),s.c_str());
    }
    void cross(float x,float y,C c,float r=5){line(x-r,y-r,x+r,y+r,c,1,1.35f);line(x-r,y+r,x+r,y-r,c,1,1.35f);}
    void globe(float x,float y,float r,C c){
        ring(x,y,r,c,1,1.3f);line(x-r,y,x+r,y,c);
        dl->AddEllipse(p(x,y),{r*.43f,r},col(c),0,24,1.1f);
    }
    void tick(float x,float y,C c,float a=1,float t=1){
        float k=unit(t*2.7f);
        line(x-6,y,x-6+4*k,y+4*k,c,a,1.8f);
        if(k>=1){k=unit((t-.37f)/.63f);line(x-2,y+4,x-2+8*k,y+4-9*k,c,a,1.8f);}
    }
    void caret(float x,float y,float t,C c){
        float cs=cosf(3.14159f*t),sn=sinf(3.14159f*t);
        for(float s:{-4.f,4.f})line(x+s*cs+2*sn,y-2*cs+s*sn,x-2*sn,y+2*cs,c,1,1.4f);
    }
    void shine(Box b,float r,float a);
    void fieldIcon(int id,float x,float y,C c);
    void paper(Box b,float r);
    void art(int game,float x,float y,float scale);
};
struct Opacity {
    Paint& g;float old;
    Opacity(Paint& g,float factor):g(g),old(g.alpha){g.alpha*=unit(factor);}
    ~Opacity(){g.alpha=old;}
};
struct Motion {
    float v{},from{},target{},at=-999,duration=1;
    float to(float goal,float time,float len=12){
        if(target!=goal){from=v;at=time;target=goal;duration=len;}
        return v=mix(from,target,smooth((time-at)/duration));
    }
};
}
