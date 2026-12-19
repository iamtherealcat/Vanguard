#include "headers/loader.hpp"
namespace vangaurd {
void Loader::submit(){
    if(submitted<0){clearFocus();submitted=now;ping=sound;}
}
void Loader::choose(int i){
    if(i==active)return;
    previous=active;active=i;slide=now;
}
void Loader::view(int i,Box b){
    selected=i;origin=b;detail=true;opened=now;keybox=false;error=-999;fields[4].clear();clearFocus();
}
void Loader::back(){detail=false;keybox=false;clearFocus();}
void Loader::changePage(bool prefs){
    clearFocus();settings=prefs;filters=false;back();
    if(prefs)keyOpen={};
}
void Loader::draw(int replayFrame){
    auto& io=ImGui::GetIO();
    dl=ImGui::GetBackgroundDrawList();
    frame=replayFrame;
    dt=frame<0?std::min(4.f,io.DeltaTime*60):1;
    now=frame<0?now+dt:float(frame-148);
    V center=frame<0?V(io.DisplaySize.x/2,io.DisplaySize.y/2):replayCenter(frame);
    hand=drag=ping=minimize=false;
    X=Y=0;alpha=1;
    if(frame>=0){
        gradient({0,0,1200,920},0,0x071429,0x163761);
        if(frame<148||frame>=5510)return;
    }
    alpha=frame<0?1:1-smooth((frame-5395)/200.f);
    hit=frame<0&&ImGui::IsMouseClicked(0);
    down=frame<0&&ImGui::IsMouseDown(0);
    if(frame>=0)replay(frame);
    else if(ImGui::IsKeyPressed(ImGuiKey_Escape)){
        if(popup)popup=false;
        else if(filters)filters=false;
        else if(keybox)keybox=false;
        else if(focus>=0)focus=-1;
        else if(detail)back();
        else if(settings)changePage(false);
        else close=true;
    }
    if(frame<0&&ImGui::IsKeyPressed(ImGuiKey_Tab)&&phase==SignIn&&submitted<0)
        focus=(focus+1)%(registration?3:2);
    if(submitted>=0&&phase==SignIn&&now>=submitted+104){
        phase=IntoLibrary;start=submitted+104;fields[1].clear();fields[2].clear();
    }
    float age=now-start;
    if(phase==IntoLibrary&&age>=157){phase=Library;start+=157;age-=157;cardAt=now+7;}
    if(phase==SignOut&&age>=111){
        phase=SignIn;start+=111;age-=111;submitted=-999;registration=settings=detail=false;
        active=previous=0;slide=now;reg=options=expanded=scroll={};mask=0;
        for(auto& f:fields)f.clear();
        for(auto& t:tasks)t={};
        for(auto& v:visible)v={};
    }
    for(auto& t:tasks){
        if(t.state==Starting&&now-t.since>=196){t.state=Running;t.since+=196;ping=sound;}
        if(t.state==Stopping&&now-t.since>=90){t.state=Idle;t.since+=90;ping=sound;}
    }
    float h=316+reg.to(registration,now,19)*56;
    Box login={0,0,772,h},hub={0,0,880,548},mini={0,0,72,72},panel=login;
    float radius=14,content=1,flash=0,ready=0;
    if(phase==SignIn){
        if(start==0){alpha*=smooth(age/14);panel=tween({0,0,678,277},login,out(age/17));}
        content=smooth(age/17);
    }else if(phase==Library){panel=hub;content=smooth(age/16);radius=16;}
    else {
        bool in=phase==IntoLibrary;
        float shrink=powf(unit((age-12)/(in?34.f:37.f)),3.f);
        float grow=out((age-(in?115:78))/(in?42.f:38.f));
        panel=tween(tween(in?login:hub,mini,shrink),in?hub:login,grow);
        radius=mix(15,36,shrink*(1-grow));
        content=1-smooth(age/12);
        if(in){
            flash=smooth((age-51)/5)*(1-smooth((age-56)/7));
            ready=smooth((age-53)/7)*(1-smooth((age-101)/10));
        }
    }
    X=roundf(center.x-panel.w/2);Y=roundf(center.y-panel.h/2);
    if(frame<0){mx=io.MousePos.x-X;my=io.MousePos.y-Y;}
    enabled=content>.88f&&!filters&&!popup;
    if(hit&&enabled)focus=-1;
    glow(panel,radius,blue,.36f+flash*.6f,37);
    glow(panel,radius,0x000000,.4f,11);
    box(panel,radius,blend(base,blue,flash));
    edge(panel,radius,light,.12f+flash*.7f);
    if(ready>0)label(panel.cx(),panel.cy(),"Ready",11,white,1,.5f,ready);
    if(content>0){
        Opacity fade(*this,content);
        clip(panel);
        if(phase==SignIn||phase==IntoLibrary)intro(phase==SignIn?age+(start>0?16:0):400,h);
        else library(phase==Library?age:400);
        pop();
    }
    if(hand)ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
    if(enabled&&hit&&!hand&&focus<0&&!filters&&!popup&&my<58&&panel.has(mx,my))drag=true;
}
}
