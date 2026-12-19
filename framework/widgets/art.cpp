#include "../headers/paint.hpp"

namespace vangaurd {
// Procedural dry brush, deterministic for a stable texture during resize.
void Paint::paper(Box b,float r){
    gradient(b,r,0x295cb7,0x79b0ff);
    unsigned seed=736;
    auto rand=[&](){seed=1664525u*seed+1013904223u;return (seed>>8)/16777216.f;};
    float s=std::max(b.w,b.h);
    int first=dl->VtxBuffer.Size;
    clip(b);
    for(int i=0;i<75;i++){
        float rad=(.281f+.118f*rand())*s,angle=rand()*1.7f-.65f,span=1.1f+rand()*2.2f;
        for(int j=0;j<=32;j++){
            float t=angle+span*j/32;
            float x=cosf(t)*rad,y=sinf(t)*rad;
            dl->PathLineTo(p(b.cx()+.06f*s+x-y*.17f,b.cy()+.026f*s+y*.96f+x*.12f));
        }
        dl->PathStroke(col(white,.028f+rand()*.15f),0,.38f+rand()*1.85f);
    }
    for(int i=0;i<86;i++){
        float u=rand(),v=rand(),z=(i<42?.19f:.84f)+.10f*(u-.5f);
        float x=b.x+b.w*(v*.57f-.29f),y=b.y+z*b.h;
        float len=b.w*(.50f+rand()*.73f);
        dl->AddBezierCubic(p(x,y+.121f*b.w),p(x+len*.28f,y+.014f*b.w),p(x+len*.52f,y-.025f*b.w),p(x+len,y-.165f*b.w),col(white,.018f+.12f*rand()),.45f+rand(),14);
    }
    for(int i=0;i<135;i++){
        float x=(rand()+rand()+rand()-1.5f)*.13f,y=(rand()+rand()-1)*.15f;
        disc(b.x+b.w*((i<86?.84f:.12f)+x),b.y+b.h*((i<86?.25f:.89f)+y),.28f+s*.006f*rand(),white,.05f+.3f*rand());
    }
    pop();
    for(int i=first;i<dl->VtxBuffer.Size;i++){
        auto &v=dl->VtxBuffer[i];
        float x=v.pos.x-X-b.x,y=v.pos.y-Y-b.y;
        float dx=std::max(0.f,r-std::min(x,b.w-x)),dy=std::max(0.f,r-std::min(y,b.h-y));
        float a=unit((r-sqrtf(dx*dx+dy*dy))*.13f);
        v.col=(v.col&0xffffff)|(C((v.col>>24)*a)<<24);
    }
}
// Coordinates in a 160 unit square. Anchor at optical center of artwork.
void Paint::art(int id,float cx,float cy,float s){
    constexpr C ice=0xeaf2ff,shadow=0x456796,side=0xb9cff3,deep=0x749bd4;
    float x=cx-80*s,y=cy-80*s;
    auto pt=[&](float u,float v){return p(x+s*u,y+s*v);};
    auto poly=[&](std::initializer_list<V> pts,C c,float a=1){
        V q[24];int n=0;for(auto u:pts)q[n++]=pt(u.x,u.y);
        dl->AddConvexPolyFilled(q,n,col(c,a));
    };
    auto rect=[&](float u,float v,float w,float h,C c,float a=1){box({x+s*u,y+s*v,w*s,h*s},0,c,a);};
    auto dot=[&](float u,float v,float r,C c,float a=1){disc(x+s*u,y+s*v,r*s,c,a);};
    auto loop=[&](float u,float v,float r,C c,float w=1){ring(x+s*u,y+s*v,r*s,c,1,w*s);};
    auto l=[&](float u,float v,float i,float j,C c,float w=1,float a=1){line(x+s*u,y+s*v,x+s*i,y+s*j,c,a,w*s);};
    auto cube=[&](float u,float v,float w,float h,float a){
        float k=w*.51f;
        poly({{u,v-k},{u+w,v},{u,v+k},{u-w,v}},white,a);
        poly({{u-w,v},{u,v+k},{u,v+k+h},{u-w,v+h}},ice,a);
        poly({{u,v+k},{u+w,v},{u+w,v+h},{u,v+k+h}},side,a);
    };
    if(id==0){
        dot(85,55,33,ice);rect(51,57,69,32,0x668dca);rect(52,59,65,3,ice);rect(54,65,61,2,ice);
        for(int i=0;i<10;i++){
            float u=8+14*i,h=30+(i*19%31)+(i==4?16:0);
            rect(u,113-h,12,h,side,.84f);
            for(float j=117-h;j<111;j+=6)for(int m=0;m<2;m++)rect(u+2+5*m,j,2,3,deep);
        }
        for(int j=0;j<2;j++){
            float u=j?136:23,v=j?55:43,k=j?-1.f:1.f;
            poly({{u,v},{u-7*k,113},{u-12*k,113}},white);
            for(int i=-2;i<=2;i++){
                float a=i*.79f+.16f,d=21+abs(i)*3.f;
                float ex=u+d*sinf(a),ey=v-d*cosf(a);
                dl->AddBezierQuadratic(pt(u,v),pt((u+ex)*.5f,ey-12),pt(ex,ey+5),col(white),2*s);
                poly({{u,v},{(u+ex)*.5f-3,ey-4},{ex,ey+3},{(u+ex)*.5f+3,ey+2}},white);
            }
        }
        poly({{8,126},{33,122},{54,112},{92,111},{116,120},{149,125},{153,135},{148,139},{8,139},{5,134}},white);
        poly({{51,121},{58,114},{89,114},{104,120}},shadow);
        l(115,125,139,128,shadow,1.3f);
        for(float u:{33.f,126.f}){dot(u,139,11,shadow);dot(u,139,8.5f,ice);dot(u,139,4,deep);}
    }else if(id==1){
        for(int i=0;i<10;i++){
            float u=8+(i*39)%146,v=10+(i*29)%74,w=i%3?16.f:9.f;
            rect(u,v,w,w,ice,.43f);poly({{u,v},{u+w*.5f,v-w*.4f},{u+w*1.5f,v-w*.4f},{u+w,v}},white,.37f);
            poly({{u+w,v},{u+w*1.5f,v-w*.4f},{u+w*1.5f,v+w*.6f},{u+w,v+w}},side,.46f);
        }
        auto block=[&](float u,float v,float w,float h){
            rect(u,v,w,h,white);poly({{u,v},{u+9,v-6},{u+w+9,v-6},{u+w,v}},ice);
            poly({{u+w,v},{u+w+9,v-6},{u+w+9,v+h-6},{u+w,v+h}},side);
        };
        block(59,112,15,37);block(79,112,15,37);block(39,77,14,40);block(56,76,39,42);block(97,77,14,40);block(61,46,30,30);
        dot(69,57,2.7f,shadow);dot(82,57,2.7f,shadow);arc(x+75.5f*s,y+61*s,8*s,.4f,2.74f,shadow,1,1.5f*s);
    }else if(id==2){
        for(float r:{19.f,32.f})loop(29,36,r,ice);
        l(-10,36,68,36,white);l(29,-3,29,75,white);dot(29,36,2,white);
        dot(81,50,14,white);l(67,50,95,50,shadow,2);
        poly({{32,92},{67,66},{94,66},{130,92},{139,166},{23,166}},white);
        for(float r:{15.f,30.f,44.f})arc(x+81*s,y+94*s,r*s,-.22f,3.36f,shadow,1,1.7f*s);
        loop(81,94,15,shadow,2);
        for(int i=0;i<4;i++){float u=57+i*13.f,v=115-(i*27%48);dot(u,v,3,shadow);l(u-4,v-4,u+4,v+4,shadow);}
        for(int i=0;i<7;i++)l(120+i*8,36+i%3*4,127+i*8,32+i%2*9,ice,2);
    }else if(id==3){
        cube(66,98,50,28,1);cube(66,55,25,30,1);
        for(int i=0;i<6;i++)rect(104+i*5,39-i*5,6,6,side);
        for(int i=0;i<7;i++)rect(108+i*6,1+i*i*.77f,8,7,white);
        for(int i=0;i<6;i++)rect(19+i*7,102+i*4,5,4,side);
    }else if(id==4){
        poly({{5,156},{18,99},{46,75},{82,67},{120,80},{142,109},{155,156}},ice);
        poly({{5,156},{18,99},{46,75},{62,112}},side);poly({{5,156},{62,112},{110,116},{155,156}},white);
        poly({{155,156},{110,116},{120,80},{142,109}},side);
        l(84,71,73,11,ice,5);poly({{45,6},{78,9},{79,25},{43,31}},white);
    }else if(id==5){
        for(float i:{0.f,1.f,2.f}){
            float u=14+i*46,v=151-(i==0?10:0),k=75-36*i;
            poly({{u,v},{u+k*.53f,v-48},{u+k,44-12*i},{u+k*.70f,v-34}},white);
            poly({{u+k*.7f,v-34},{u+k,44-12*i},{u+k*.93f,86}},side);
            loop(u,v,3,white);l(u,v,u+k,44-12*i,ice);
        }
        l(12,143,156,28,white,.7f,.55f);
    }else if(id==6){
        rect(65,0,29,96,ice,.14f);
        poly({{57,138},{64,70},{75,55},{86,55},{96,70},{102,138}},white);
        rect(75,84,12,20,shadow);rect(77,86,8,16,side);
        for(int i=0;i<3;i++){float u=23+i*59.f,v=26+i%2*12.f;l(u-6,v,u+6,v+11,white,2);l(u+6,v,u-6,v+11,white,2);}
        l(62,74,96,74,shadow);l(59,119,99,119,shadow);
        poly({{57,138},{102,138},{115,150},{45,150}},ice);
    }else if(id==7){
        dot(80,39,29,white);poly({{52,45},{108,45},{80,87}},white);
        for(float i:{-1.f,1.f}){
            dl->AddBezierCubic(pt(80,11),pt(80+i*24,16),pt(80+i*23,53),pt(80,87),col(shadow),1);
            l(80,85,80+44*i,104,side);
        }
        rect(27,104,103,37,white);for(int i=0;i<6;i++)rect(31+i*16,108,13,14,shadow);
        for(float u:{46.f,108.f}){dot(u,143,10,shadow);dot(u,143,6,ice);}
    }else if(id==8){
        l(33,45,138,45,white,1.5f);rect(83,45,4,10,white);rect(68,53,32,21,white);dot(68,64,10,white);rect(62,56,13,8,shadow);rect(83,56,8,8,shadow);
        l(88,62,143,59,white,5);l(143,59,141,48,white,4);l(65,79,100,79,white,2);
        for(float u:{30.f,121.f}){dot(u,111,15,white);rect(u-15,111,30,16,0x72a0e8);l(u-15,111,u,146,ice);l(u+15,111,u,146,ice);dot(u,146,2,white);}
    }else if(id==9){
        dot(80,75,58,white);rect(22,75,116,43,ice);rect(39,92,81,35,side);
        for(float u:{51.f,89.f}){rect(u,110,18,30,ice);dot(u+9,140,9,ice);loop(u+9,140,6,side);}
        for(int i=0;i<5;i++){l(21,62+i*4,40,62+i*4,deep);l(120,62+i*4,139,62+i*4,deep);}
        rect(68,24,24,16,side);
    }else if(id==10){
        for(int i=0;i<3;i++)l(3,27+i*22,157,19+i*24,ice,12,.34f);
        rect(47,32,66,119,white);rect(56,40,47,19,shadow);rect(58,42,43,15,side);l(51,65,109,65,shadow);
        for(int i=0;i<4;i++){dot(65+i%2*22,78+i*17,2,shadow);l(60+i%2*22,74+i*17,70+i%2*22,82+i*17,shadow);}
    }else{
        for(int i=-4;i<4;i++){
            float u=80+i*12.f,v=80+(i+1)*12.f;
            poly({{80,14},{u,48},{v,48}},white);l(u,48,80+i*6,113,ice,.8f);
        }
        arc(x+80*s,y+48*s,43*s,3.14f,6.28f,white,1,7*s);
        rect(53,106,52,45,white);rect(68,106,4,45,side);rect(90,106,4,45,side);rect(53,124,52,3,side);dot(26,146,17,ice);loop(26,146,13,side);
    }
}
}
