#include "../headers/loader.hpp"
#include <cctype>
namespace vangaurd {
const Game games[12]={
    {"FIVEM",0,700,13149,14487,"Multiplayer modification framework for GTA V with custom servers, roleplay worlds\nand thousands of active communities."},
    {"ROBLOX",0,294,27101,31480,"Discover new worlds, build your own experiences and play together."},
    {"CS2",1,87,17487,19014,"Tactical five-versus-five shooter built on Source 2, where every round is decided by\naim, utility and economy."},
    {"MINECRAFT",0,1296,19350,22100,"Build, explore and survive in a world made of blocks."},
    {"RUST",2,17,4563,6100,"Explore the island and build a shelter with your team."},
    {"VALORANT",0,180,11804,13600,"Team tactics and unique agent abilities meet in competitive matches."},
    {"APEX LEGENDS",0,442,13420,16212,"Choose your legend and enter the arena with your squad."},
    {"FORTNITE",1,217,22186,24670,"Explore a changing island and compete to be the last squad standing."},
    {"WARZONE",0,996,9860,10712,"Drop into a large-scale battle royale alongside your squad."},
    {"TARKOV",2,54,5380,6411,"Extraction shooter where raids, loot and risk of loss are all part of surviving\neach match."},
    {"RAINBOW SIX",0,546,7441,8960,"Coordinate your team and explore destructible environments."},
    {"PUBG",0,383,11790,13580,"Parachute onto the map, find gear and survive the shrinking play zone."}
};
static string duration(int h){
    char buf[32];sprintf_s(buf,"%dd %02dh",h/24,h%24);return buf;
}
void Loader::card(int id,Box b,float t,float k){
    auto& game=games[id];
    bool running=tasks[id].state==Running;
    glow(b,16,blue,k*.35f);
    paper(b,16);
    clip(b.expand(-1));
    float size=mix(id==0?.64f:.78f,1.08f,out(t*1.3f))+k*.04f;
    float settle=out(t*1.55f);
    float x=mix(b.x+b.w-66,b.cx(),settle),y=mix(b.y+117,b.y+b.h*(.57f+.14f*sinf(t*3.14159f)),settle);
    y+=sinf(now*.032f+id)*2.5f-k*4;
    if(id==0)y+=31*(1-t);
    if(id==1)y+=11*(1-t);
    if(id==2)y-=3;
    if(id==3)y-=9;
    art(id,x,y,size);
    pop();
    if(game.state)box(b,16,0x0b1020,.47f*(1-settle));
    if(running)shine(b.expand(-2),15,.95f);
    if(t<1){
        Opacity fade(*this,1-smooth(t*2.7f));
        label(b.x+16,b.y+27,game.title,16,white,2);
        auto chip=[&](float v,string str,C c,C fg){
            Box q={b.x+16,v,width(str,10,1)+37,24};
            box(q,12,white,.94f);disc(q.x+14,q.cy(),3,c);label(q.x+23,q.cy(),str,10,fg,1);
        };
        chip(b.y+44,game.state==1?"Updating":game.state==2?"Detected":running?"Running":"Undetek",
            game.state==1?0xf9cb71:game.state==2?red:mint,game.state==1?0x825a1e:game.state==2?0x9e444d:0x26695e);
        chip(b.y+b.h-40,duration(game.hours),0x92b5e3,0x364c71);
        if(k>.001f){
            Opacity fade2(*this,k);
            float ux=b.x+b.w-33+(1-k)*6;
            disc(ux,b.y+33,17,white,.94f);
            caret(ux,b.y+33,-.5f,0x42629a);
        }
    }
    if(t>0&&running){
        Opacity a(*this,t);
        box({b.x+16,b.y+16,64,24},12,white,.94f);label(b.x+48,b.y+28,"Running",10,ink,1,.5f);
    }
}
void Loader::library(float age){
    float opt=options.to(settings,now,22),ex=expanded.to(detail,now,30);
    // Normalized travel measured from the left edge of the CS2 card.
    if(ex>0&&ex<1){
        static constexpr float travel[]={0,.068f,.19f,.314f,.435f,.555f,.665f,.757f,.834f,.89f,.936f,.967f,.985f,.996f,1,1};
        float sample=unit((now-expanded.at)/30.f)*15;
        int n=std::min(int(sample),14);
        ex=expanded.v=mix(expanded.from,expanded.target,mix(travel[n],travel[n+1],sample-n));
    }
    float modal=filter.to(filters,now,14);
    bool old=enabled;
    enabled=old&&modal<.1f;
    // The blue glyph and its moving selection rail share the same easing.
    line(76,17,76,531,rule);line(19,76,57,76,rule);
    disc(38,40,16,0x0f469a);disc(38,40,13,blue);disc(38,40,11,0x0b234f);
    arc(38,37,11,0,3.14159f,0xc3e6ff,1,6);
    for(float s:{-1.f,1.f})line(38+s*2,43,38+s*8,39,base,1,2.4f);
    dl->AddTriangleFilled(p(26,35),p(46,24),p(48,31),col(0x71d2ff));
    float rail=118+52*opt;
    Box glowbox={16,rail-22,44,44};
    glow(glowbox,8,blue,.16f);box(glowbox,8,0x263247);box({4,rail-10,3,20},2,light);
    for(int i=0;i<2;i++){
        Box b={16,96.f+i*52,44,44};
        float u=hot(18+i,b);
        box(b,8,white,.06f*u);
        C tint=blend(muted,light,i?opt:1-opt);
        if(i)label(38,b.cy(),"\xef\x80\x93",20,tint,4,.5f);
        else for(int j=0;j<4;j++)edge({30.f+(j%2)*10,b.cy()-8+(j/2)*10,6,6},1.6f,tint,1,1.3f);
        if(click(b)){changePage(i==1);ping=sound;}
    }
    for(int i=0;i<2;i++){
        Box b={794.f+i*32,22,32,32};float u=hot(20+i,b);
        box(b,8,i?red:white,.15f*u);
        if(i)cross(b.cx(),b.cy(),blend(muted,white,u));else line(804,38,817,38,blend(muted,white,u),1,1.4f);
        if(click(b)){if(i)close=true;else minimize=true;}
    }
    if(ex<1){
        Opacity fade(*this,1-smooth(ex*2.35f));
        if(opt<1){
            Opacity alphaGrid(*this,1-smooth(opt*1.5f));
            enabled=old&&!settings&&!detail&&modal<.1f;
            grid(age);
        }
        if(opt>0){
            Opacity alphaOptions(*this,smooth(opt*1.5f-.5f));
            enabled=old&&settings;
            preferences();
        }
    }
    enabled=old&&detail;
    if(ex>0&&selected>=0){
        Box b=tween(origin,{100,72,228,452},ex);
        if(settings){Opacity fade(*this,ex);card(selected,{100,72,228,452},1,0);}
        else card(selected,b,ex,0);
        Opacity fade(*this,smooth((ex-.50f)*2.6f));
        if(ex>.50f)gamePage();
    }
    enabled=old;
    if(!settings)chooseLanguage({16,488,44,44},true);
    else globe(38,510,9,muted);
    if(modal>0)dialog();
}
void Loader::grid(float age){
    for(int j=0;j<4;j++)edge({102.f+j%2*7,32.f+j/2*7,4.7f,4.7f},1,light);
    label(120,38,"Library",12,light,1);label(100,82,"Pick your game",26,text,2);
    Box filterBtn={568,62,40,40};
    float u=hot(22,filterBtn);
    box(filterBtn,8,surface);edge(filterBtn,8,blend(rule,light,u));
    for(int j=0;j<3;j++)line(581+j*3,77+j*5,595-j*3,77+j*5,muted,1,1.35f);
    if(click(filterBtn)){filters=true;clearFocus();ping=sound;}
    string before=fields[3];
    field(3,{616,62,240,40},"Search");
    if(before!=fields[3]){scroll={};cardAt=now;}
    string query=fields[3];
    for(auto& c:query)c=char(toupper((unsigned char)c));
    int order[12],count=0;
    for(int i=0;i<12;i++){
        int state=games[i].state;
        int bits=(state?4:2)|(state==1?8:state==2?16:0)|(tasks[i].state==Running?32:0);
        if((!mask||(bits&mask))&&string(games[i].title).find(query)!=string::npos)order[count++]=i;
    }
    limit=std::max(0.f,((count+2)/3)*194.f-365);
    Box viewport={87,102,784,443},next={454,495,48,48};
    float wheel=frame<0?ImGui::GetIO().MouseWheel:0;
    if(over(viewport)&&wheel)scroll.to(std::clamp(scroll.target-wheel*167,0.f,limit),now,wheel<0?23:24);
    if(limit&&click(next))scroll.to(scroll.target>limit-32?0:limit-26,now,22);
    scroll.to(std::min(limit,scroll.target),now);
    float s=unit((now-scroll.at)/scroll.duration);
    // The paging arrow and mouse wheel in the recording have different travel curves.
    static constexpr float paging[]={0,.064f,.27f,.48f,.663f,.813f,.90f,.948f,.97f,.99f,1};
    static constexpr float wheelDown[]={0,.035f,.156f,.37f,.59f,.76f,.86f,.934f,.98f,1,1};
    static constexpr float wheelUp[]={0,.04f,.134f,.288f,.48f,.686f,.83f,.93f,.98f,1,1};
    const auto* curve=scroll.duration==22?paging:scroll.target>scroll.from?wheelDown:wheelUp;
    float sample=s*10;
    int index=std::min(9,int(sample));
    gridY=scroll.v=mix(scroll.from,scroll.target,mix(curve[index],curve[index+1],sample-index));
    if(!count)label(478,310,"No matching games",16,muted,1,.5f);
    clip(viewport);
    for(int j=0;j<count;j++){
        int i=order[j];
        Box b={100+(j%3)*257.5f,119+(j/3)*194.f-gridY,241,178};
        float v=visible[i].to(b.y<595&&b.y+b.h>48,now,8);
        float entry=smooth((now-cardAt-j*2.6f)/15)*v;
        if(entry<=0||(i==selected&&expanded.v>0))continue;
        bool inside=over(viewport)&&!over(next)&&over(b.expand(2));
        float hotness=hover[24+i].to(inside?1:0,now,11);
        b=b.expand(-10*(1-entry)).shift(0,20*(1-entry)-9*hotness);
        Opacity fade(*this,entry);
        if(inside&&click(b.expand(8))){view(i,b);ping=sound;}
        card(i,b,0,hotness);
    }
    gradient({87,102,784,22},0,base,base,false,1,0);
    gradient({87,493,784,52},0,base,base,false,0,1);
    pop();
    if(limit>0){
        float len=410*414/(limit+414),travel=410-len;
        Box bar={866,120,3,410},handle={866,120+travel*gridY/limit,3,len};
        box(bar,2,white,.045f);box(handle,2,muted,.85f);
        if(click(handle.expand(4)))barGrab=my-handle.y;
        if(!down)barGrab=-1;
        if(barGrab>=0)scroll.v=scroll.target=scroll.from=unit((my-barGrab-120)/travel)*limit;
        float on=hot(23,next),y=520+sinf(now*.095f)*1.1f;
        ring(478,y,20,light,.3f+.7f*on);disc(478,y,16,blend(surface,blue,on),.92f);
        arc(478,y,20,-1.57f,-1.57f+6.28f*gridY/limit,light,.9f,1.5f);
        caret(478,y,gridY/limit,blend(light,ink,on));
    }
}
}
