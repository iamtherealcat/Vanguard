#include "headers/loader.hpp"
#include "headers/glass.hpp"
#include "tests/input.hpp"
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")
#include "../thirdparty/imgui/imgui_impl_win32.h"
#include "../thirdparty/imgui/imgui_impl_dx11.h"
#include <windows.h>
#include <filesystem>
#include <string>
#include <string_view>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND,UINT,WPARAM,LPARAM);
namespace {
using namespace vangaurd;
UINT width=0,height=0;

LRESULT CALLBACK WindowProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    if(ImGui::GetCurrentContext() && ImGui_ImplWin32_WndProcHandler(hwnd,msg,wp,lp)) return 1;
    if(msg==WM_SIZE && wp!=SIZE_MINIMIZED) {
        width=LOWORD(lp);
        height=HIWORD(lp);
        return 0;
    }
    if(msg==WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}

Fonts LoadFonts(HINSTANCE instance) {
    Fonts fonts{};
    auto* atlas=ImGui::GetIO().Fonts;
    static const ImWchar symbols[]{0xf000,0xf8ff,0};
    for(int i=0;i<5;++i) {
        HRSRC info=FindResourceW(instance,MAKEINTRESOURCEW(101+i),RT_RCDATA);
        if(!info)return {};
        const auto size=SizeofResource(instance,info);
        auto* bytes=LockResource(LoadResource(instance,info));
        if(!bytes)return {};
        ImFontConfig cfg;
        cfg.FontDataOwnedByAtlas=false;
        cfg.OversampleH=3;
        cfg.OversampleV=2;
        cfg.RasterizerMultiply=i==4?1.f:1.03f;
        fonts[i]=atlas->AddFontFromMemoryTTF(bytes,static_cast<int>(size),i==4?22.f:i==3?43.f:i==2?26.f:17.f,&cfg,i==4?symbols:nullptr);
    }
    return fonts;
}

constexpr int W=980,H=648;
dx11::Glass* glass=nullptr;
struct Desktop {
    HDC dc=CreateCompatibleDC(nullptr);
    HBITMAP image=nullptr;
    HGDIOBJ old=nullptr;
    void* bits=nullptr;
    Desktop(){
        BITMAPINFO info{};
        info.bmiHeader={sizeof(BITMAPINFOHEADER),W,-H,1,32,BI_RGB};
        image=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,nullptr,0);
        old=SelectObject(dc,image);
    }
    ~Desktop(){SelectObject(dc,old);DeleteObject(image);DeleteDC(dc);}
    bool present(HWND hwnd,dx11::Render& r){
        if(!bits||!r.Read(0,0,W,H))return false;
        auto* dst=static_cast<unsigned*>(bits);
        for(int i=0;i<W*H;i++){
            unsigned v;memcpy(&v,r.pixels.data()+4*i,4);
            dst[i]=(v&0xff00ff00)|((v&255)<<16)|((v>>16)&255);
        }
        SIZE dim{W,H};POINT zero{};
        BLENDFUNCTION blend{AC_SRC_OVER,0,255,AC_SRC_ALPHA};
        return UpdateLayeredWindow(hwnd,nullptr,nullptr,&dim,dc,&zero,0,&blend,ULW_ALPHA)!=FALSE;
    }
};
void sound(){
    struct Wave {
        char riff[4]={'R','I','F','F'};DWORD length=36+1764;
        char fmt[8]={'W','A','V','E','f','m','t',' '};DWORD size=16;WORD format=1,channels=1;
        DWORD hz=22050,rate=44100;WORD block=2,bits=16;
        char data[4]={'d','a','t','a'};DWORD count=1764;
        short samples[882]{};
        Wave(){for(int i=0;i<882;i++)samples[i]=short(sin(i*.23)*exp(-i*.006)*2600);}
    };
    static Wave tone;
    PlaySoundW(reinterpret_cast<LPCWSTR>(&tone),nullptr,SND_MEMORY|SND_ASYNC|SND_NODEFAULT);
}
int Run(HINSTANCE instance,std::wstring_view mode){
    bool replay=mode==L"--replay",capture=mode==L"--capture",smoke=mode==L"--smoke";
    bool test=replay||capture||smoke;
    bool inputs=mode==L"--input-test";
    ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc{};
    wc.cbSize=sizeof(wc);wc.lpfnWndProc=WindowProc;wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW);wc.lpszClassName=L"VangaurdPreview";
    if(!RegisterClassExW(&wc))return 1;
    HWND hwnd=CreateWindowExW(test?0:WS_EX_LAYERED,wc.lpszClassName,L"Vangaurd",WS_POPUP|WS_MINIMIZEBOX|WS_SYSMENU,
        (GetSystemMetrics(SM_CXSCREEN)-W)/2,(GetSystemMetrics(SM_CYSCREEN)-H)/2,test?1200:W,test?920:H,nullptr,nullptr,instance,nullptr);
    if(!hwnd)return 1;
    dx11::Render render;
    if(!render.Init(hwnd))return 2;
    ImGui::CreateContext();
    auto& io=ImGui::GetIO();
    io.IniFilename=io.LogFilename=nullptr;
    auto fonts=LoadFonts(instance);
    if(!fonts[4])return 3;
    if(!ImGui_ImplWin32_Init(hwnd)||!ImGui_ImplDX11_Init(render.device.Get(),render.context.Get()))return 4;
    Loader menu(fonts);
    dx11::Glass effect{render};glass=&effect;
    if(effect.create())menu.blur=[](Paint& p,Box b,float t){glass->draw(p,b,t);};
    Desktop desktop;
    bool running=true,moving=false;
    POINT offset{};
    int status=0;
    if(!test&&!inputs)ShowWindow(hwnd,SW_SHOW);
    if(capture)std::filesystem::create_directories("work/previews");
    for(int i=0;running&&!menu.close&&(!test||i<5657)&&(!inputs||i<=1360);++i){
        MSG msg{};
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
            if(msg.message==WM_QUIT)running=false;
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(!running)break;
        if(!test&&IsIconic(hwnd)){WaitMessage();continue;}
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        if(test||inputs)io.DeltaTime=1.f/60;
        if(inputs)tests::input(io,i);
        ImGui::NewFrame();
        menu.draw(test?i:-1);
        ImGui::Render();
        if(inputs){
            if(!tests::check(menu,i)){status=10000+i;break;}
            if(i%30==0){
                render.Draw();
                if(!desktop.present(hwnd,render)){status=8;break;}
            }
        }else if(test){
            if((i==2130&&menu.phase!=Loader::IntoLibrary)||(i==2260&&menu.phase!=Loader::Library)||
               (i==2830&&!menu.filters)||(i==3200&&menu.selected!=2)||(i==4000&&menu.tasks[0].state!=Loader::Running)||
               (i==4810&&menu.tasks[0].state!=Loader::Idle)||(i==5209&&!menu.settings)||(i==5400&&menu.phase!=Loader::SignIn)){status=9;break;}
            if(replay){
                render.Draw();
                if(!render.Capture(0,0,1200,920)){status=6;break;}
            }else if(capture||smoke){
                for(int n:{177,238,285,403,600,812,1470,1630,2012,2095,2111,2229,2290,2422,2620,2826,3000,3229,3400,3800,4037,4711,5130,5248,5420}){
                    if(i!=n)continue;
                    render.Draw();
                    if(capture&&!render.Capture(0,0,1200,920,std::filesystem::path("work/previews")/(std::to_string(i)+".png")))status=7;
                }
            }
        }else{
            if(menu.drag){
                RECT rect{};GetWindowRect(hwnd,&rect);GetCursorPos(&offset);
                offset.x-=rect.left;offset.y-=rect.top;moving=true;
            }
            if(!io.MouseDown[0])moving=false;
            if(moving){
                POINT p{};GetCursorPos(&p);
                SetWindowPos(hwnd,nullptr,p.x-offset.x,p.y-offset.y,0,0,SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE);
            }
            if(menu.ping)sound();
            if(menu.minimize)ShowWindow(hwnd,SW_MINIMIZE);
            render.Draw();
            if(!desktop.present(hwnd,render)){status=8;break;}
            Sleep(6);
        }
    }
    ImGui_ImplDX11_Shutdown();ImGui_ImplWin32_Shutdown();ImGui::DestroyContext();
    if(IsWindow(hwnd))DestroyWindow(hwnd);
    UnregisterClassW(wc.lpszClassName,instance);
    return status;
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR args,int){
    if(FAILED(CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED)))return 1;
    int result=Run(instance,args);CoUninitialize();return result;
}
