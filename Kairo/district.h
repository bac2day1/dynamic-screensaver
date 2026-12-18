V signColor(int n){
    static const V lights[]={cyan,pink,amber,white,mint,rgb(0x7166ff),rgb(0xff3818),rgb(0xff217f)};
    return lights[(unsigned)n%8];
}
// Negative display IDs distinguish permanent tenants from changing video
// and number plates. The atlas has a separate wordmark for each address.
int shop(int tenant){return -1-tenant;}
int blade(int tenant){return -257-tenant;}
void marquee(Batch& b,V pos,V axis,float w,float h,V c,int id){
    V d=unit(cross(axis,Y));
    if(d.z>0 || (d.z==0&&d.x*pos.x>0)) d=d*(-1);
    b.box(pos,{fabsf(axis.x)*w+.18f,h+.18f,fabsf(axis.z)*w+.18f},black);
    b.panel(pos-d*.116f,axis*w,Y*h,c,Display,float(id));
    b.panel(pos+d*.116f,axis*w,Y*h,c,Display,float(id));
}
void wire(Batch& b,V p,V q,float sag,float radius){
    V a=p;
    for(int i=1;i<=14;i++){
        float t=float(i)/14;
        V v=p+(q-p)*t-Y*(4*t*(1-t)*sag);
        b.tube(a,v,radius,radius,black,4,0,0,false); a=v;
    }
}
void tower(Batch& b,V base,float w,float d,float h,int id){
    V paint=rgb(0x283646)*between(.52f,1.5f);
    b.box(base+Y*(h*.5f),{w,h,d},paint,Facade,float(id));
    V top=base+Y*h,trim=signColor(id/3);
    int step=2+id%5;
    for(int i=0;i<step;i++){
        float x=w*(float(i)/(step-1)-.5f);
        b.box(base+V{x,h*.5f,-d*.5f},{.31f,h,.46f},metal);
        if(i==0 || (id%5==0))
            b.panel(base+V{x,h*.64f,-d*.5f-.245f},X*.125f,Y*(h*.67f),trim,PublicLamp,1.24f);
    }
    if(h>30) {
        b.box(top+Y*2,{w*.77f,4,d*.71f},metal,Grill);
        for(int i=0;i<4;i++){
            float a=between(2,15);
            V p=top+V{between(-w*.33f,w*.33f),4,between(-d*.3f,d*.3f)};
            b.box(p+Y*(a*.5f),{.19f,a,.19f},black);
            b.box(p+Y*a,{.32f,.41f,.32f},red,Bulb,2.6f);
        }
    }
    for(float y=7.f+id%4;y<h;y+=12+id%9){
        b.box(base+Y*y,{w+.52f,.47f,d+.51f},metal,Grill);
        if(id%3) b.box(base+Y*(y+.31f),{w+.45f,.11f,d+.43f},trim,PublicLamp,.68f);
    }
}
struct ShopFront{V center,forward;int tenant,shift;};
static vector<ShopFront> shops;
// The higher material digits identify the shop's circuit. Leave public
// fixtures, the station, and the billboard feeds on independent power.
void shopCircuit(Batch& b,size_t first,int shift){
    for(size_t i=first;i<b.a.size();i++){
        auto& v=b.a[i];
        if(v.kind==Window||v.kind==PublicLamp||v.kind==PublicStrip||v.kind==Light||v.kind==Display)
            v.kind+=100.f*(shift+1);
    }
}
// Local storefronts face -Z. The last two metres below the shopfront are visible through glass.
void arcade(Batch& b,V pos,V f,int count,int seed,int firstStore){
    b.frame(pos,f);
    for(int i=0;i<count;i++){
        float x=(i+.5f)*5.5f;
        size_t first=b.a.size();
        int shift=1+(firstStore+i)%3;
        shops.push_back({b.world({x,0,-.57f}),f,firstStore+i,shift});
        int id=seed+i;
        V hue=signColor(id*3);
        b.box({x,2,0},{5.5f,4,.66f},black);
        b.panel({x,1.85f,-.36f},X*5.27f,Y*3.38f,id%3?rgb(0xff9947):rgb(0x92dbff),Window,float(id));
        for(int j=0;j<5;j++) b.box({x-2.62f+j*1.31f,1.9f,-.43f},{.073f,3.7f,.14f},black);
        b.box({x,3.62f,-.86f},{5.56f,.28f,1.83f},metal);
        b.panel({x,3.51f,-1.79f},X*5.51f,Y*.36f,hue*2.1f,PublicStrip,.183f);
        int tenant=firstStore+i;
        if(tenant==49)tenant=4;  // Ryft
        if(tenant==76)tenant=6;  // Lyra
        if(id%4!=0||tenant<16)marquee(b,{x,4.45f,-.69f},X,4.13f,1.04f,hue,shop(tenant));
        if(id%3==0) {
            b.box({x,1,-.93f},{4.26f,1.97f,.83f},black,Grill);
            b.panel({x,1.61f,-1.38f},X*3.72f,Y*.36f,hue*1.73f,PublicStrip,.224f);
            for(int j=0;j<5;j++)b.box({x-1.74f+j*.84f,2.74f,-1.67f},{.826f,1.12f,.056f},j%2?hue*.36f:black);
        }
        if(id%3==1) for(int j=0;j<6;j++){
            V p={x-2.1f+j*.79f,2.7f,-1.36f};
            b.tube(p,p+Y*.75f,.018f,.018f,black);
            b.tube(p-Y*.27f,p+Y*.27f,.194f,.21f,rgb(0xff3510),9,PublicLamp,1.75f);
            b.tube(p-Y*.33f,p-Y*.27f,.14f,.15f,black);
        }
        if(id%2==0){
            b.box({x+2.36f,1,-.96f},{.97f,2,.85f},metal);
            b.panel({x+2.36f,1.25f,-1.397f},X*.84f,Y*1.18f,hue,Window,float(id));
        }
        b.box({x,5.42f,-.4f},{5.56f,.46f,1.2f},steel,Grill);
        shopCircuit(b,first,shift);
    }
    b.frame();
}
// An inset lobby behind the curved frontage. The centre opening stays
// clear from the pavement through the inner doors.
V lobbyAxis(int side){return unit(V{float(side),0,1});}
V entrance(int side){return V{14.19f*side,0,14.19f};}
void lobby(Batch& b,int side){
    size_t first=b.a.size();
    V axis=lobbyAxis(side);
    b.frame(entrance(side),axis);
    V glow=side<0?rgb(0xffbe72):rgb(0x82def5);
    b.box({0,2.11f,2.45f},{4.58f,4.22f,.13f},black);
    b.panel({0,1.93f,2.37f},X*4.42f,Y*3.68f,glow,Window,side<0?31.f:26.f);
    b.box({0,.026f,1.23f},{4.36f,.05f,2.58f},metal,Grill);
    b.box({0,3.47f,.98f},{4.41f,.28f,2.81f},black);
    for(int s:{-1,1}){
        b.box({s*2.124f,1.94f,1.19f},{.15f,4.16f,2.26f},metal);
        b.box({s*1.04f,1.61f,.06f},{.109f,3.37f,.21f},black);
        b.panel({s*1.04f,1.62f,-.056f},X*.035f,Y*3.12f,glow,PublicLamp,2.23f);
        b.box({s*1.607f,.466f,.47f},{1.01f,.903f,.56f},metal,Grill);
        b.box({s*1.607f,.956f,.47f},{1.037f,.072f,.61f},glow,PublicLamp,.94f);
        for(int k=0;k<3;k++){
            V p={s*(1.29f+.295f*k),2.52f,.61f};
            b.tube(p,p+Y*.84f,.011f,.011f,metal,4);
            b.tube(p,p+Y*.134f,.132f,.086f,glow,8,PublicLamp,2.18f);
        }
    }
    b.box({0,3.301f,.057f},{4.22f,.077f,.31f},glow,PublicLamp,2.64f);
    b.panel({0,3.784f,-.07f},X*3.63f,Y*.59f,glow,Display,float(shop(side<0?13:10)));
    shopCircuit(b,first,0);
    b.frame();
}
void corner(Batch& b,int side){
    V tint=side==1?pink:cyan;
    // Radius facade with a continuous UV coordinate around its bend.
    auto arc=[&](float t,float r,float y){
        float a=t*PI*.5f;
        return V{side*(20-r*cosf(a)),y,20-r*sinf(a)};
    };
    for(int i=0;i<36;i++){
        float u=i/36.f,v=(i+1)/36.f;
        auto strip=[&](float r,float y,float top,V c,int m,float index){
            b.quad(arc(u,r,y),arc(v,r,y),arc(v,r,top),arc(u,r,top),c,m,index,
                side==1?u:1-u,side==1?v:1-v);
        };
        bool entry=i>=12&&i<24;
        strip(7.94f,entry?4.22f:0.f,17,metal,Facade,float(side+13));
        if(!entry)strip(8.2f,0,4.35f,rgb(0xffa966),Window,float(i/4));
        strip(8.9f,3.96f,4.36f,black,0,0);
        strip(8.94f,3.96f,4.36f,tint*2.72f,PublicStrip,.225f);
        strip(8.1f,4.4f,6.4f,black,Grill,0);
        strip(8.21f,6.4f,15.8f,tint,Display,side==1?100.f:101.f);
        strip(8.18f,15.81f,16.48f,black,Grill,0);
        strip(8.26f,16.24f,16.75f,tint*2.f,PublicStrip,.157f);
        if(!entry&&i%3==0) b.box(arc(u,8.17f,2),{.155f,4.2f,.155f},black);

    }
    lobby(b,side);
    b.box({20.f*side,8,20},{9,16,9},metal,Facade,5);
    for(int i=0;i<4;i++){
        b.box({12.f*side,3.3f,i*1.16f+15.3f},{.54f,6.6f,.32f},metal);
    }
    marquee(b,{11.6f*side,10.1f,20.6f},X,1.36f,7.1f,side==1?amber:pink,blade(side==1?2:3));
    marquee(b,{16.3f*side,17.31f,11.43f},X,5.38f,1.15f,tint,shop(side==1?15:9));
    if(side<0) marquee(b,{22.64f*side,11.18f,10.88f},X,1.85f,8.66f,red,blade(14));
    for(float y:{5.2f,6.08f,16.42f}){
        b.box({16.f*side,y,13.38f},{8.27f,.18f,.71f},metal);

    }
}
#include "skyline.h"
#include "avenue.h"
void city(Batch& b){
    shops.clear();
    // Towers and setbacks form five receding layers behind the intersection.
    int id=0;
    for(int row=0;row<5;row++) for(int i=-12;i<=12;i++){
        float z=185+row*48.f;
        float h=between(28,168);
        if(abs(i)<6) h*=.41f;
        if(abs(i)<2)h*=.54f;
        V base={i*21.f+between(-5,5),0,z+between(0,15)};
        tower(b,base,between(15,24),between(19,47),h,++id);
        if(i%3==0) tower(b,base+Y*h,11,13,between(13,61),++id);
    }
    for(int s:{-1,1}){
        float side=float(s);
        for(int i=0;i<7;i++){
            float z=32+21.f*i;
            float h=i==0?17.f:between(10,19);
            tower(b,{side*24,0,z},21,20,h,++id);
            if(i<3)arcology(b,{side*(54+.305f*z),0,z+10},11.6f,(i==0?(s>0?163.f:98.f):between(74,136)),(s>0?18:20)+i);
            else tower(b,{side*(49+.305f*z),0,z},27,19,between(50,145),++id);
            if(i<5){
                V hue=signColor(i+(s==1?2:5));
                marquee(b,{side*11.56f,10+float(i%3)*2,z-5},X,2.26f,11.f,hue,blade(16+i*2+(s>0)));
                marquee(b,{side*13.11f,14,z+3},Z,12,11,hue,102+i*2+(s>0));
                if(i<2)marquee(b,{side*16.f,18,z+1},X,3.21f,10.57f,signColor(i+3),blade(26+i*2+(s>0)));
                for(int j=0;j<4;j++){
                    b.box({side*13,7.6f+4*j,z-9.2f},{2.45f,.31f,2.8f},metal);
                    b.box({side*12.36f,8.5f+4*j,z-8.7f},{1.5f,1.45f,2.1f},steel,Grill);
                }
            }
        }
        for(int i=0;i<6;i++){
            float x=side*(31+21.f*i);
            tower(b,{x,0,22.5f},21,20,18.f,++id);
            if(i>1)arcology(b,{x,0,24},9.7f,between(48,91),29+i+(s>0?3:0));
            marquee(b,{x+side*1.4f,12.3f,12.2f},X,10.68f,8.47f,signColor(i),112+i*2+(s>0));
            marquee(b,{x+side*9,15,11.4f},X,2.51f,16.f,signColor(i+1),blade(i==0?(s==1?12:8):28+i*2+(s>0)));
            for(int j=-1;j<=1;j++){
                V a={x-side*1.35f+j*5.36f-2.68f,18.06f,12.64f},d=a+X*5.36f;
                terrace(b,a,d,a-Z*2.14f,d-Z*2.14f,bits(id*93+j));
            }
            V a={x-side*9.26f,6.09f,12.58f},d=a+X*(6.58f*side);
            terrace(b,a,d,a-Z*1.79f,d-Z*1.79f,bits(id*71),false);
        }
        corner(b,s);
        arcade(b,{s==1?20.f:-102.5f,0,12.4f},Z,15,s==1?3:17,s==1?48:63);
        arcade(b,{side*13.5f,0,s==1?119.f:20.f},X*side,18,s==1?21:7,s==1?78:96);
        // Near block and its illuminated canopy.
        tower(b,{side*43,0,-23},20,20,16,++id);
        arcology(b,{side*43,0,-22},9,66,s>0?22:23);
        arcade(b,{side*33,0,s==1?-12.f:-34.f},X*side,4,23,s==1?114:118);
        marquee(b,{side*31.92f,9,-13.74f},X,1.74f,8.54f,s==1?pink:amber,blade(40+(s>0)));
        for(int j=0;j<7;j++){
            V p={side*8.04f,0,10.9f+j*17};
            b.tube(p,p+Y*6,.091f,.064f,black);
            b.box(p+V{-side*1.21f,6,0},{2.6f,.105f,.13f},steel);
            b.box(p+V{-side*2.03f,5.91f,0},{.94f,.077f,.29f},white,PublicLamp,5);
        }
        for(int j=0;j<3;j++) wire(b,{side*8.56f,7.32f+j*.17f,11},{side*9.1f,8.2f,67},1.92f+j*.26f,.021f);
        for(int k:{-1,1}){
            V p={side*8.08f,0,k*10.92f};
            if(k<0)p.x+=side*.06f;
            b.tube(p,p+Y*5.25f,.108f,.073f,black);
            b.box(p+V{-side*1.88f,5.16f,0},{4,.101f,.11f},black);
            b.box(p+V{0,4.77f,-k*2.3f},{.1f,.098f,4.72f},metal);
            b.box(p+V{-side*3.5f,4.94f,0},{1.24f,.55f,.37f},black);
            b.box(p+V{0,4.51f,-k*4.32f},{.4f,.5f,1.3f},black);
            for(int j=0;j<3;j++){
                b.box(p+V{-side*3.5f+(j-1)*.36f,4.94f,-.209f},{.266f,.265f,.047f},white,Signal,float(j));
                b.box(p+V{0,4.51f,-k*4.32f+(j-1)*.37f},{.434f,.255f,.26f},white,Signal,float(j+3));
            }
            b.box(p+Y*2.63f,{.43f,.62f,.34f},black);
            b.box(p+V{0,2.63f,-k*.183f},{.29f,.46f,.04f},white,Signal,6);
            b.box(p+V{-side*.23f,2.63f,0},{.04f,.46f,.29f},white,Signal,7);
            for(int i=0;i<6;i++){
                V v=p+Z*(k*(2.f+i*2.4f));
                b.tube(v,v+Y*.77f,.085f,.073f,metal);
                b.tube(v+Y*.64f,v+Y*.704f,.092f,.092f,amber,6,PublicLamp,.75f);
            }
        }
    }
    skyline(b);avenue(b);
    // Blocks behind the lens are visible in windscreens and painted panels.
    for(int s:{-1,1}){
        tower(b,{16.f*s,0,-45},18,21,68+19.f*s,72+s);
        tower(b,{7.f*s,0,-72},14,18,108+11.f*s,79+s);
        marquee(b,{13.7f*s,12,-34.1f},X,10.2f,6.8f,s<0?cyan:amber,s<0?107:103);
        marquee(b,{8.94f*s,26.f,-33.82f},X,2.1f,18.7f,s<0?pink:cyan,blade(42+(s>0)));
        for(int i=0;i<5;i++){
            V p={s*(8.5f+2.8f*i),5.2f,-34.2f};
            b.panel(p,X*2.65f,Y*.42f,white,Light,4);
            b.panel(p+Y*13.7f,X*2.7f,Y*.148f,s<0?amber:cyan,Light,3);
        }
    }
    for(int i=0;i<4;i++) wire(b,{-21,16+i*.17f,7},{-49,28+i*.23f,18},3.1f+i*.19f,.041f);
    for(float z:{59.f,124.f}){
        float h=z<80?10.1f:20;
        b.box({0,h,z},{34,1.2f,5.5f},metal,Grill);
        b.panel({0,h+.26f,z-2.84f},X*31,Y*.66f,cyan*2.1f,Strip,.14f);
        for(int j=-12;j<=12;j++){
            b.box({float(j),h+.84f,z-2.74f},{.077f,1.22f,.092f},steel);
            b.box({float(j),h-.67f,z},{.25f,.47f,5},black);
        }
        for(int s:{-1,1}) b.box({s*9.1f,h*.5f,z},{1.38f,h,2},metal,Grill);
    }
    marquee(b,{-2.25f,8.77f,55.93f},X,5.5f,1.22f,cyan,26);
    marquee(b,{2.35f,8.77f,55.93f},X,3.32f,1.22f,amber,27);
}
