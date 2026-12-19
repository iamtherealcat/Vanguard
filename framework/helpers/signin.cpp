#include "../headers/loader.hpp"
namespace vangaurd {
void Loader::field(int id,Box b,const char* hint){
    if(over(b)){
        ImGui::SetMouseCursor(ImGuiMouseCursor_TextInput);
        if(hit)focus=id;
    }
    auto& value=fields[id];
    bool editing=focus==id;
    if(editing&&enabled&&frame<0){
        if(ImGui::IsKeyPressed(ImGuiKey_Backspace)&&!value.empty())value.pop_back();
        if(ImGui::GetIO().KeyCtrl&&ImGui::IsKeyPressed(ImGuiKey_Backspace))value.clear();
        // The password is only a count of mask marks, never the typed characters.
        for(auto c:ImGui::GetIO().InputQueueCharacters){
            if(c>=32&&c<=126&&value.size()<48)value+=id==1?'*':char(c);
        }
    }
    float t=typing[id].to(editing?1.f:over(b)?.38f:0.f,now,12);
    float bad=id==4?1-smooth((now-error-42)/35):0;
    C tint=blend(light,red,bad);
    glow(b,8,tint,std::max(t,bad)*.49f);
    box(b,8,surface);
    edge(b,8,blend(rule,tint,std::max(t,bad)*.89f),1,1+.32f*t);
    fieldIcon(id,b.x+(id==3?24:23),b.cy(),blend(muted,light,t));
    float xx=b.x+44,yy=b.cy(),sz=id==3?14.f:14.f;
    float len=id==1?value.size()*10.f:width(value,sz);
    clip({xx-1,b.y,b.w-55,b.h});
    xx-=std::max(0.f,len-b.w+61);
    if(value.empty())label(xx,yy,hint,sz,muted,0,0,.95f-.35f*t);
    else if(id==1){for(size_t i=0;i<value.size();i++)disc(xx+i*10+4,yy,2.7f,text);}
    else label(xx,yy,value,sz);
    if(editing)line(xx+len+1,yy-9,xx+len+1,yy+9,white,.6f+.4f*cosf(now*.106f));
    pop();
}
void Loader::chooseLanguage(Box b,bool icon){
    static const char* names[]={"English","Deutsch","Português (Brasil)","Français","Español","Italiano","Polski","Nederlands","Ukrainian","Greek","Türkçe","Svenska","Dansk","Suomi"};
    bool old=enabled;
    enabled=old||popup;
    float k=hot(16,b);
    bool pressed=click(b);
    if(pressed){popup=!popup;focus=-1;ping=sound;}
    float t=language.to(popup,now,13);
    if(icon)globe(b.cx(),b.cy(),9,blend(muted,white,k));
    else{
        box(b,16,white,.14f+.14f*k);edge(b,16,white,.26f+.3f*k);
        globe(b.x+18,b.cy(),6,white);
        clip({b.x+32,b.y,b.w-53,b.h});label(b.x+33,b.cy(),names[lang],12,white);pop();
        caret(b.x+b.w-16,b.cy(),t,white);
    }
    if(t>.001f){
        Opacity fade(*this,t);
        Box q={icon?62.f:b.x+b.w-196,b.y-152+10*(1-t),196,144};
        if(settings&&phase==Library)q.y=b.y+40-10*(1-t);
        if(hit&&!pressed&&!over(q))popup=false;
        glow(q,8,0x000000,.93f,21);box(q,8,base);edge(q,8,rule);
        clip(q.expand(-4));
        if(frame<0&&over(q)&&ImGui::GetIO().MouseWheel!=0)langScroll.to(std::clamp(langScroll.target-68*ImGui::GetIO().MouseWheel,0.f,340.f),now,15);
        float offset=langScroll.to(langScroll.target,now);
        for(int i=0;i<14;i++){
            Box row={q.x+5,q.y+4+i*34-offset,180,34};
            if(row.y+34<q.y||row.y>q.y+q.h)continue;
            if(over(q)&&over(row))box(row,5,white,.095f);
            label(row.x+11,row.cy(),names[i],12,i==lang?white:muted);
            if(i==lang)tick(row.x+161,row.cy(),blue);
            if(over(q)&&click(row)){lang=i;popup=false;ping=sound;}
        }
        box({q.x+189,q.y+5+offset*.32f,3,21},2,muted,.55f);
        pop();
    }
    enabled=old;
}
void Loader::intro(float age,float h){
    if(age<16)return;
    float reveal=smooth((age-16)/28);
    float controls=smooth((age-114)/20);
    if(frame<0&&age>151&&now-slide>=360&&!popup&&submitted<0)choose((active+1)%4);
    Box hero={428,8,336,h-16};
    {
        Opacity wash(*this,reveal);
        clip({428,8,336*reveal,h-16});
        paper(hero,10);
        float u=active==previous?1:smooth((now-slide)/41);
        auto banner=[&](int i,float shift,float a){
            Opacity fade(*this,a);
            float x=448+shift;
            label(x,50,games[i].title,35,white,3);
            label(x,86,"Built for players who want more. Smooth, secure",12,white);
            label(x,101,"and always up to date.",12,white);
            float s=.795f+.16f*reg.v;
            float y=hero.cy()+32+2.7f*sinf(now*.037f+i);
            art(i,603+shift*1.08f,y,s);
        };
        if(u<1)banner(previous,-242*u,1-u);
        banner(active,242*(1-u),u);
        pop();
    }
    {
        Opacity fade(*this,controls);
        Box x={712,34,32,32};
        float k=hot(0,x);
        box(x,16,white,.16f+k*.15f);edge(x,16,white,.24f+k*.3f);cross(x.cx(),x.cy(),white);
        if(click(x))close=true;
        label(448,h-44,"0"+std::to_string(active+1),12,white,2);
        for(int i=0;i<4;i++){
            Box b={476+i*24.f,h-46,20,4};
            float a=hover[4+i].to(i==active?1.f:over(b.expand(6))?.6f:0,now,20);
            box(b,2,white,.26f+.74f*a);
            if(click(b.expand(5)))choose(i);
        }
    }
    string title="Welcome, please login!";
    float move=smooth((age-96)/30);
    float size=mix(24,18,move),x=mix(71,24,move),y=mix(h/2,38,move);
    title.resize(std::min(title.size(),size_t(std::max(0.f,(age-15)*.326f))));
    if(move<1)line(x+width(title,size,2)+5,y-14,x+width(title,size,2)+5,y+14,blue,1-move,1.5f);
    auto headline=[&](const string& msg,float progress,float way){
        float xx=x;
        for(char c:msg){
            string letter(1,c);
            float t=unit(progress*1.75f-(xx-x)*.0032f);
            label(xx,y+way*(1-t)*14,letter,size,text,2,0,t);
            xx+=width(letter,size,2);
        }
    };
    headline(title,1-reg.v,-1);headline("Create your account",reg.v,1);
    if(age>=120)form(age,h);
    if(controls>0){Opacity fade(*this,controls);chooseLanguage({642,h-60,102,32});}
}
void Loader::form(float age,float h){
    bool old=enabled;
    float busy=submitted<0?0:smooth((now-submitted)/12);
    enabled=old&&submitted<0;
    const char* hints[]={"Username","Password","License key"};
    for(int i=0;i<3;i++){
        float k=smooth((age-121-i*6)/15);
        if(i==2)k*=reg.v;
        if(k<.01f)continue;
        Opacity fade(*this,k*(1-.66f*busy));
        clip({10,62.f+i*56,400,12+54*k});
        field(i,{24,72.f+56*i+9*(1-k),372,44},hints[i]);pop();
    }
    for(int i=0;i<2;i++){
        float k=smooth((age-133-i*6)/15);
        if(k<.001f||busy>=1)continue;
        Opacity fade(*this,k*(1-busy));
        Box b={24,h-124+56*i+(1-k)*9,372,44};
        float u=hot(i+1,b);
        if(down&&over(b))b=b.expand(-1);
        glow(b,8,light,.4f*u);
        box(b,8,i?blend(base,surface,u):blend(blue,light,u));
        if(i)edge(b,8,blend(rule,light,u));
        label(b.cx(),b.cy()-10*reg.v,i?"Register":"Login",14,i?text:ink,i?1:2,.5f,1-reg.v);
        label(b.cx(),b.cy()+10*(1-reg.v),i?"Back to login":"Register",14,i?text:ink,i?1:2,.5f,reg.v);
        if(click(b)||(!i&&enabled&&frame<0&&ImGui::IsKeyPressed(ImGuiKey_Enter))){
            if(i){registration=!registration;clearFocus();ping=sound;}else submit();
        }
    }
    if(busy>0){
        Opacity wait(*this,busy);
        float elapsed=now-submitted;
        float y=h-102;
        box({24,y,372,2},1,rule);
        box({24,y,372*unit(elapsed/89),2},1,blue);
        const char* steps[]={"Connecting...",registration?"Validating license...":"Checking account...",registration?"Creating account...":"Signing in..."};
        for(int i=0;i<3;i++){
            float u=smooth((elapsed-23*i)/12),v=smooth((elapsed-24-23*i)/11);
            label(24,y+21+i*20,steps[i],12,muted,0,0,u*(.48f+v*.49f));
            if(v>0)tick(390,y+21+i*20,light,v,v);
        }
    }
    enabled=old;
}
}
