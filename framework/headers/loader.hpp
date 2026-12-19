#pragma once
#include "paint.hpp"

namespace vangaurd {
struct Game {const char* title; int state; int hours,players,peak;const char* description;};
extern const Game games[12];
struct Loader:Paint {
    explicit Loader(Fonts f):Paint{f}{}
    // Visual state only. All times are continuous 60 Hz frame units.
    bool close=false,minimize=false,drag=false,sound=true,ping=false;
    void (*blur)(Paint&,Box,float)=nullptr;
    enum Phase {SignIn,IntoLibrary,Library,SignOut} phase=SignIn;
    int frame=-1,focus=-1,active=0,previous=0,selected=-1,mask=0,lang=0;
    float start=0,slide=0,submitted=-999,opened=-999,error=-999,cardAt=-999;
    bool registration=false,popup=false,filters=false,settings=false,keybox=false,detail=false;
    string fields[5];
    Motion reg,language,filter,options,expanded,keyOpen,volume,scroll,langScroll;
    Motion hover[64],checks[6],visible[12],typing[5],tip;
    Box origin{};
    float gridY=0,lastX=0,lastY=0,tipX=0,barGrab=-1,limit=0;
    enum Activity {Idle,Starting,Running,Stopping};
    struct Task {Activity state=Idle;float since=0;};
    Task tasks[12];
    void draw(int replayFrame=-1);
    void intro(float age,float h);
    void form(float age,float h);
    void choose(int i);
    void field(int id,Box b,const char* hint);
    void chooseLanguage(Box pill,bool icon=false);
    void library(float age);
    void grid(float age);
    void card(int id,Box b,float t,float hot);
    void dialog();
    void preferences();
    void gamePage();
    void graph(float t);
    void launch();
    void view(int id,Box b);
    void back();
    void changePage(bool prefs);
    void submit();
    void replay(int i);
    V replayCenter(int i);
    float hot(int id,Box b){return hover[id].to(over(b)?1.f:0.f,now,10);}
    void clearFocus(){focus=-1;popup=false;}
};
}
