#include "../headers/loader.hpp"

namespace vangaurd {
V Loader::replayCenter(int n){
    // Recorded window positions relative to the 1200 x 920 comparison viewport.
    struct Pose {int i;float x,y;};
    constexpr Pose route[]={{330,960,540},{335,960,544},{340,991,544},{345,1043,528},{350,1075,496},
        {355,1091,456},{360,1091,400},{365,1059,356},{370,1003,348},{375,939,364},{380,903,388},
        {385,895,428},{390,907,460},{395,914,456},{1405,914,456},{1410,959,516},{1416,1127,504},
        {1422,1123,404},{1428,994,367},{2255,994,367},{2260,943,379},{2265,891,387},{2270,895,419},
        {2275,931,459},{2280,947,467},{5657,947,467}};
    Pose last=route[0];
    for(auto p:route){
        if(p.i>=n){
            float t=p.i==last.i?0:unit(float(n-last.i)/(p.i-last.i));
            return {mix(last.x,p.x,t)-360,mix(last.y,p.y,t)};
        }
        last=p;
    }
    return {587,467};
}
void Loader::replay(int i){
    mx=my=-500;
    auto point=[&](int a,int b,float x,float y){if(i>=a&&i<b){mx=x;my=y;}};
    point(482,541,510,272);point(562,629,532,272);point(658,724,557,272);
    point(752,783,688,272);point(783,937,670,178);point(965,1134,123,91);
    point(1211,1350,147,270);point(1430,1461,177,269);point(1588,1730,202,271);
    point(1730,1748,200,326);point(1780,1810,200,270);point(1826,1955,204,267);
    point(2279,2304,421,180);point(2304,2342,682,208);point(2380,2510,480,520);
    point(2543,2561,33,166);point(2673,2688,41,115);point(2744,2766,581,85);
    point(2790,2818,775,208);point(2818,2832,712,268);point(2832,2847,711,334);
    point(2847,2858,543,334);point(2858,2880,533,267);point(2880,2910,540,202);
    point(2966,2992,735,185);point(3065,3263,364+465*unit((i-3065)/170.f),393);
    point(3275,3301,827,494);point(3360,3543,769,498);point(3588,3606,111,39);
    point(3631,3655,228,198);point(3700,3765,410,491);point(3782,3885,420,394);
    point(3890,4052,370+446*(.5f+.48f*sinf((i-3890)*.05f)),397);
    point(4060,4090,675,500);point(4626,4712,588,500);point(4781,4810,551,487);
    point(4841,4856,113,36);point(4896,4966,517,282);point(4978,5016,465,430);
    point(5028,5048,222,435);point(5174,5190,39,167);point(5234,5260,782,156);
    switch(i){
    case 502:choose(1);break;
    case 577:choose(2);break;
    case 672:choose(3);break;
    case 765:popup=true;break;
    case 785:langScroll.to(281,now,27);break;
    case 842:langScroll.to(340,now,14);break;
    case 870:langScroll.to(0,now,26);break;
    case 919:popup=false;break;
    case 995:focus=0;break;
    case 1031:fields[0]="o";break;
    case 1042:fields[0]="on";break;
    case 1052:fields[0]="oni";break;
    case 1215:focus=1;break;
    case 1299:choose(0);break;
    case 1358:clearFocus();break;
    case 1459:case 1807:registration=true;break;
    case 1525:focus=2;break;
    case 1657:choose(1);break;
    case 1742:registration=false;clearFocus();break;
    case 1950:submit();break;
    case 2330:scroll.to(411,now,23);break;
    case 2411:scroll.to(385,now,22);break;
    case 2355:scroll.to(0,now,24);break;
    case 2476:scroll.to(0,now,22);break;
    case 2550:case 5181:changePage(true);break;
    case 2683:changePage(false);break;
    case 2728:focus=3;break;
    case 2755:filters=true;clearFocus();break;
    case 2805:mask=2;break;
    case 2822:mask=10;break;
    case 2835:mask=42;break;
    case 2849:mask=58;break;
    case 2880:mask=0;break;
    case 2938:filters=false;break;
    case 2990:view(2,{615,120,241,178});break;
    case 3295:keybox=true;focus=4;break;
    case 3341:fields[4]="1";break;
    case 3347:fields[4]="12";break;
    case 3353:fields[4]="123";break;
    case 3365:case 3435:case 3500:error=now;break;
    case 3595:case 4852:back();break;
    case 3653:view(0,{100,120,241,178});break;
    case 3719:tasks[0]={Starting,now};break;
    case 4672:tasks[0]={Stopping,now};break;
    case 4906:scroll.to(323,now,30);break;

    case 4959:scroll.to(408,now,20);break;
    case 5042:view(9,{100,284,241,178});break;
    case 5255:start=now;phase=SignOut;break;
    }
    if(i>=1223&&i<=1335)fields[1]=string(1+(i-1223)/5,'*');
    if(i>=1543&&i<=1591)fields[2]=string("CE-01234").substr(0,1+(i-1543)/6);
}
}
