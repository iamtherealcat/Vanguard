#pragma once
#include "render.hpp"
#include "paint.hpp"

namespace vangaurd::dx11 {
// Capture only what has already been painted. Two separable passes at 1/8
// resolution keep the blur independent of the dialog and text above it.
struct Glass {
    Render& render;
    Microsoft::WRL::ComPtr<ID3D11Texture2D> texture;
    Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> view;
    static constexpr int W=110,H=68;
    UINT x{},y{};
    bool create(){
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width=W;desc.Height=H;desc.MipLevels=desc.ArraySize=desc.SampleDesc.Count=1;
        desc.Format=DXGI_FORMAT_R8G8B8A8_UNORM;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
        return SUCCEEDED(render.device->CreateTexture2D(&desc,nullptr,&texture))&&
               SUCCEEDED(render.device->CreateShaderResourceView(texture.Get(),nullptr,&view));
    }
    void update(){
        if(!render.Read(x,y,W*8,H*8))return;
        using Pixel=std::array<float,3>;
        std::vector<Pixel> a(W*H),b(W*H);
        for(int i=0;i<H*8;i+=2)for(int j=0;j<W*8;j+=2){
            auto& dst=a[(i/8)*W+j/8];
            auto* src=render.pixels.data()+(i*W*8+j)*4;
            for(int c=0;c<3;c++)dst[c]+=src[c]/16.f;
        }
        for(int pass=0;pass<4;pass++){
            for(int i=0;i<H;++i)for(int j=0;j<W;++j){
                Pixel px{};
                for(int s=-3;s<=3;s++){
                    auto& sample=a[std::clamp(i+(pass%2?s:0),0,H-1)*W+std::clamp(j+(pass%2?0:s),0,W-1)];
                    for(int c=0;c<3;c++)px[c]+=sample[c]/7.f;
                }
                b[i*W+j]=px;
            }
            a.swap(b);
        }
        std::vector<C> out(W*H);
        for(int i=0;i<W*H;i++)out[i]=IM_COL32(int(a[i][0]),int(a[i][1]),int(a[i][2]),255);
        render.context->UpdateSubresource(texture.Get(),0,nullptr,out.data(),W*4,0);
    }
    void draw(Paint& p,Box area,float strength){
        if(!view)return;
        x=UINT(p.X);y=UINT(p.Y);
        p.dl->AddCallback([](const ImDrawList*,const ImDrawCmd* cmd){static_cast<Glass*>(cmd->UserCallbackData)->update();},this);
        p.dl->AddImageRounded((ImTextureID)view.Get(),p.p(0,0),p.p(area.w,area.h),{0,0},{1,1},p.col(white,strength),16);
    }
};
}
