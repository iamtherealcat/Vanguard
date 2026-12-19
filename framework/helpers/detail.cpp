#include "../headers/loader.hpp"

namespace vangaurd {
static string count(float f){
    string s=std::to_string(int(f+.5f));
    if(s.size()>3)s.insert(s.size()-3,",");
    return s;
}
static float curve(int id,float x){
    constexpr float series[2][25]={
        {60,43,33,23,16,17,13,10,10,12,14,12,17,20,20,25,37,52,68,89,85,87,93,79,68},
        {49,39,26,21,18,11,12,10,9,10,9,13,17,22,30,33,45,59,72,81,93,93,87,83,67}};
    auto val=[&](int i){return series[id==2][std::clamp(i,0,24)];};
    float u=unit(x)*24;
    int i=int(u);float t=u-i;
    float a=val(i-1),b=val(i),c=val(i+1),d=val(i+2);
    return b+.5f*t*(c-a+t*(2*a-5*b+4*c-d+t*(3*(b-c)+d-a)));
}
void Loader::graph(float t){
    label(360,302,"\xef\x83\x80",15,light,4,.5f);label(376,302,"Last 24 hours",12,text,1);
    Box b={352,324,504,104};
    clip(b.expand(2));
    for(int i=0;i<4;i++)line(b.x,b.y+i*34.4f,856,b.y+i*34.4f,rule,.79f);
    int end=int(252*t);
    for(int i=0;i<end;i++){
        float x=b.x+i*2;
        float y=427-curve(selected,i/252.f),z=427-curve(selected,(i+1)/252.f);
        dl->AddRectFilledMultiColor(p(x,y),p(x+2,428),col(blue,.35f),col(blue,.35f),col(blue,0),col(blue,0));
        line(x,y,x+2,z,light,1,1.9f);
    }
    pop();
    for(int i=0;i<=4;i++){
        char s[10];sprintf_s(s,"%02d:00",i*6);
        label(352+126*i,441,s,10,muted,0,i==0?0:i==4?1:.5f);
    }
    bool tracking=t>.98f&&over(b.expand(4));
    float a=tip.to(tracking,now,8);
    if(tracking)tipX=mix(tipX,roundf(unit((mx-352)/504)*24)/24.f,a<.02f?1:1-expf(-.41f*dt));
    if(a>.001f){
        Opacity fade(*this,a);
        float x=352+504*tipX,y=427-curve(selected,tipX);
        line(x,y,x,428,white,.28f);
        disc(x,y,8,blue,.19f);disc(x,y,5,light);disc(x,y,3.5f,white);
        string s=count(games[selected].peak*(.34f+.66f*curve(selected,tipX)/94));
        Box q={std::clamp(x-26,352.f,804.f),y-32+7*(1-a),52,24};
        glow(q,12,0,.54f);box(q,12,white);label(q.cx(),q.cy(),s,10,ink,1,.5f);
    }
}
void Loader::gamePage(){
    auto& game=games[selected];
    Box arrow={100,22,32,32};
    float h=hot(49,arrow);
    caret(114-h*3,38,.5f,blend(muted,white,h));
    label(140,38,"Library",12,muted,1);label(187,38,"/",12,muted);
    label(197,38,game.title,12,text,1);
    if(click({96,16,88,44}))back();
    const char* status=game.state==1?"Updating":game.state==2?"Detected":"Undetek";
    Box chip={352,72,width(status,10)+23,24};
    box(chip,12,surface);edge(chip,12,rule);
    label(chip.cx(),84,status,10,game.state==1?0xffce73:game.state==2?red:mint,0,.5f);
    label(352,128,game.title,30,text,3);
    label(352,164,game.description,12,muted);
    float age=now-opened;
    float roll=out((age-28)/54),time=out((age-1)/49);
    int hours=int(game.hours*time+.5f);
    char expiry[36];sprintf_s(expiry,"%dd %02dh",hours/24,hours%24);
    line(501,223,501,262,rule);line(717,223,717,262,rule);
    float bad=1-smooth((now-error-42)/35);
    float live=game.players+54*sinf((now+selected*32)*.016f);
    label(352,224,"Players online",11,muted);
    label(513,224,bad>.1f?"Invalid key":"Subscription",11,blend(muted,red,bad));
    label(729,224,"Peak today",11,muted);
    label(352,252,count(live*roll),21,text,2);
    label(513,252,expiry,21,text,2);
    label(729,252,count(game.peak*roll),21,text,2);
    graph(out((age-28)/53));launch();
}
void Loader::launch(){
    Task& task=tasks[selected];
    Box b={352,472,444,52},key={804,472,52,52};
    float elapsed=now-task.since;
    bool allowed=games[selected].state==0;
    bool running=task.state==Running,stopping=task.state==Stopping;
    float k=hot(46,b),q=hot(47,key);
    if(click(key)&&task.state==Idle){keybox=!keybox;focus=keybox?4:-1;}
    float toggle=keyOpen.to(keybox,now,15);
    box(key,8,blend(surface,0x263346,toggle+q*.5f));edge(key,8,blend(rule,light,.5f*toggle+.2f*q));
    if(toggle>.5f)cross(830,498,light,4);else fieldIcon(4,830,498,muted);
    if(toggle<1){
        Opacity fade(*this,1-toggle);
        if(task.state==Idle){
            float a=allowed?unit(elapsed/27.f):0;
            glow(b,8,blue,k*a*.38f);
            box(b,8,blend(0x171a20,blend(blue,light,k),a));edge(b,8,rule,1-a);
            C fg=blend(muted,ink,a);
            label(380,498,allowed?"\xef\x81\x8b":"\xef\x80\xa3",14,fg,4,.5f);label(400,498,"Launch",14,fg,1);
            if(allowed&&!keybox&&toggle<.01f&&click(b)){task={Starting,now};ping=sound;}
        }else if(running){
            float t=smooth(elapsed/22);
            gradient(b,8,blend(0x20345b,0x40232d,k),surface,true);
            shine(b.expand(-1),7,t);
            edge(b,8,red,k,2);
            if(k<.5f){
                for(int i=0;i<3;i++){
                    float h=4+3*sinf(now*.17f+i*2);box({374+i*5.f,498-h,2.4f,2*h},1,white);
                }
            }else box({374,492,12,12},2,red);
            label(400,498,k>.5f?"Stop":"Running",14,blend(text,red,k),1);
            int seconds=int(elapsed/60);char s[32];sprintf_s(s,"%02d:%02d:%02d",seconds/3600,seconds/60%60,seconds%60);
            label(776,498,s,12,muted,1,1);
            if(click(b)){task={Stopping,now};ping=sound;}
        }else{
            float u=unit(elapsed/(stopping?90.f:196.f));
            C tone=stopping?red:light;
            float progress=stopping?1-u:unit((elapsed-12)/184.f);
            box(b,8,surface);edge(b,8,rule);
            if(!stopping)box(b,8,blue,1-smooth(elapsed/33));
            clip({352,472,444*progress,52});
            box(b,8,tone);
            float x=220+fmodf(now*4,770);
            gradient({x,473,89,50},0,white,white,true,0,.22f);
            gradient({x+89,473,89,50},0,white,white,true,.22f,0);
            pop();
            C fg=progress>.17f?ink:text;
            arc(380,498,6,now*.15f,now*.15f+4.9f,fg,1,1.6f);
            label(400,498,stopping?"Stopping...":"Starting...",14,fg,1);
            if(!stopping)label(776,498,std::to_string(int(u*100))+"%",12,u>.92f?ink:muted,1,1);
        }
    }
    if(toggle>0){
        Opacity fade(*this,toggle);
        float dx=(1-toggle)*14+4*sinf((now-error)*1.32f)*(1-unit((now-error)/23));
        field(4,b.shift(dx,0),"Enter a license key");
        Box send={748,477,43,42};
        label(769,498,"\xef\x87\x98",15,over(send)?white:muted,4,.5f);
        if(click(send)||(frame<0&&focus==4&&ImGui::IsKeyPressed(ImGuiKey_Enter))){error=now;ping=sound;}
    }
}
}
