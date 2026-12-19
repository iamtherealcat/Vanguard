#include "../headers/loader.hpp"
namespace vangaurd {
void Loader::preferences(){
    label(100,38,"\xef\x80\x93",14,light,4);label(120,38,"Settings",12,light,1);
    label(100,82,"Settings",26,text,2);
    for(int i=0;i<3;i++){
        float k=smooth((options.v-.34f-i*.092f)*2.1f);
        Opacity fade(*this,k);
        Box b={100,124+76.f*i+18*(1-k),756,64};
        box(b,14,surface);edge(b,14,rule);
        float y=b.cy();
        disc(134,y,18,0x243044);
        if(i==0){
            fieldIcon(0,134,y,light);label(168,y-10,"Signed in as",11,muted);
            label(168,y+10,fields[0].empty()?"oni":fields[0],14,text,1);
            Box sign={712,y-16,128,32};
            float h=hot(37,sign);
            box(sign,8,white,.05f*h);edge(sign,8,blend(rule,muted,h));label(sign.cx(),y,"Sign out",14,text,1,.5f);
            if(click(sign)){start=now;phase=SignOut;clearFocus();ping=sound;}
        }else if(i==1){
            label(134,y,"\xef\x80\xa8",16,light,4,.5f);label(168,y,"Sound effects",14,text,1);
            Box sw={796,y-12,44,24};
            if(click(sw.expand(5))){sound=!sound;ping=sound;}
            float t=1-volume.to(!sound,now,13);
            glow(sw,12,blue,.25f*t);box(sw,12,blend(rule,blue,t));
            disc(808+t*20,y,9.5f,white);
        }else{
            globe(134,y,7,light);label(168,y,"Language",14,text,1);chooseLanguage({738,y-16,102,32});
        }
    }
}
void Loader::dialog(){
    float t=filter.v;
    if(blur)blur(*this,{0,0,880,548},t);
    box({0,0,880,548},16,0x020614,.36f*t);
    Opacity fade(*this,t);
    enabled=filters;
    Box modal={416,114-11*(1-t),440,260};
    float x=modal.x,y=modal.y;
    glow(modal,16,0,.98f,27);box(modal,16,surface);edge(modal,16,rule);
    if((hit&&!over(modal))||click({810,y+16,32,32}))filters=false;
    for(int j=0;j<3;j++)line(x+17+j*3,y+27+j*5,x+31-j*3,y+27+j*5,light,1,1.35f);
    label(x+44,y+32,"Filters",14,text,1);
    cross(826,y+32,muted);
    line(x+16,y+56,x+424,y+56,rule);
    const char* names[]={"All","Available","Unavailable","Updating","Detected","Running"};
    int counts[]={12,8,4,2,2,0};
    for(auto task:tasks)if(task.state==Running)counts[5]++;
    for(int i=0;i<6;i++){
        Box b={x+16+210*(i%2),y+64+64*(i/2),198,52};
        if(click(b)){
            mask=i?mask^(1<<i):0;
            if((mask&6)==6)mask=0;
            scroll={};ping=sound;
        }
        bool checked=i?bool(mask&(1<<i)):!mask;
        float k=checks[i].to(checked,now,13),h=hot(40+i,b);
        gradient(b,8,blend(base,0x274779,k),blend(base,0x162745,k),true);
        edge(b,8,blend(rule,muted,h));shine(b.expand(-1),7,k);
        Box check={b.x+12,b.cy()-11,22,22};
        glow(check,6,blue,.52f*k);box(check,6,blend(surface,blue,k));
        edge(check,6,blend(muted,light,k),.72f);tick(check.cx(),check.cy(),ink,k,k);
        label(b.x+46,b.cy(),names[i],12,blend(muted,white,k),1);
        Box count={b.x+146,b.cy()-12,40,24};
        box(count,12,blend(0x303239,blue,k));
        label(count.cx(),b.cy(),std::to_string(counts[i]),12,blend(muted,ink,k),1,.5f);
    }
}
}
