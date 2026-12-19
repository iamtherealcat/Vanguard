#pragma once
#include "../headers/loader.hpp"

namespace vangaurd::tests {
// Hidden window, synthetic ImGui input only. Never move or click the desktop mouse.
inline void input(ImGuiIO& io,int i){
    io.ConfigInputTrickleEventQueue=false;
    io.AddFocusEvent(true);
    struct Click {int at;float x,y;};
    constexpr Click sequence[]={
        {170,310,437},{175,310,437},{182,310,437}, // reverse registration twice
        {212,212,230},{222,211,284},{233,210,342},{249,302,405},
        {568,639,136},{590,788,247},{616,878,194},{648,83,217},{688,864,283},
        {714,86,170},{752,226,274},{808,557,547},{1031,557,547},{1140,166,88},
        {1175,85,220},{1210,830,206}};
    bool pressed=false;
    for(auto e:sequence)if(e.at==i){io.AddMousePosEvent(e.x,e.y);pressed=true;}
    io.AddMouseButtonEvent(0,pressed);
    if(i==215)io.AddInputCharactersUTF8("oni");
    if(i==225)io.AddInputCharactersUTF8("1234");
    if(i==236)io.AddInputCharactersUTF8("Preview");
}
inline bool check(const Loader& m,int i){
    switch(i){
    case 210:return m.registration&&m.reg.v>.99f;
    case 244:return m.fields[0]=="oni"&&m.fields[1]=="****"&&m.fields[2]=="Preview";
    case 559:return m.phase==Loader::Library;
    case 610:return m.filters&&m.mask==2;
    case 640:return !m.filters;
    case 708:return m.settings&&!m.sound;
    case 798:return m.selected==0&&m.detail;
    case 1020:return m.tasks[0].state==Loader::Running;
    case 1137:return m.tasks[0].state==Loader::Idle;
    case 1208:return m.settings;
    case 1360:return m.phase==Loader::SignIn&&m.fields[0].empty();
    default:return true;
    }
}
}
