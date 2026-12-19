#include "../headers/paint.hpp"
namespace vangaurd {
void Paint::shine(Box b,float r,float a){
    if(a<.001f)return;
    for(int i=1;i<=9;i++)edge(b.expand(i*.85f),r+i*.85f,blue,.12f*a*(1-i*.1f),2);
    edge(b,r,light,.7f*a,1.6f);
    // Arc-length parameterization keeps the glint moving at the same speed around corners.
    float w=b.w-2*r,h=b.h-2*r,k=r*1.57079633f,L=2*(w+h+2*k);
    auto point=[&](float t){
        t=fmodf(t+L,L);
        bool flip=t>=L/2;if(flip)t-=L/2;
        float x=r+t,y=0;
        if(t>w){
            t-=w;
            if(t<k){x=b.w-r+r*sinf(t/r);y=r-r*cosf(t/r);}
            else if(t<k+h){x=b.w;y=r+t-k;}
            else {float u=(t-k-h)/r;x=b.w-r+r*cosf(u);y=b.h-r+r*sinf(u);}
        }
        return V(b.x+(flip?b.w-x:x),b.y+(flip?b.h-y:y));
    };
    for(int j=0;j<2;j++){
        float t=L*(now/174.f+.5f*j);
        V head=point(t);
        for(int i=0;i<48;i++){
            V u=point(t-i*2.4f),v=point(t-(i+1)*2.4f);
            float f=a*(1-i/48.f);
            line(u.x,u.y,v.x,v.y,white,.78f*f,2);line(u.x,u.y,v.x,v.y,light,.16f*f,6);
        }
        for(int i=10;i>0;--i)disc(head.x,head.y,i,white,.10f*a*(1-i*.07f));
    }
}
void Paint::fieldIcon(int id,float x,float y,C c){
    if(id==0){
        ring(x,y-4,2.7f,c,1,1.3f);arc(x,y+7,6,3.14f,6.28f,c,1,1.3f);
    }else if(id==1){
        edge({x-6,y-1,12,8},2,c,1,1.25f);arc(x,y-2,3.4f,3.14f,6.28f,c,1,1.3f);disc(x,y+3,1,c);
    }else if(id==3){
        ring(x-2,y-2,4.6f,c,1,1.3f);line(x+1.5f,y+1.5f,x+7,y+7,c,1,1.35f);
    }else{
        ring(x-4,y,2.65f,c,1,1.35f);line(x-1,y,x+8,y,c,1,1.35f);line(x+5,y,x+5,y+3,c,1,1.35f);line(x+7,y,x+7,y+2,c);
    }
}
}
