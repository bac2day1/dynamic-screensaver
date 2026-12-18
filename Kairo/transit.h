void shuttle(Batch& b,Batch& fx,V pos,V dir,unsigned id,float t){
    b.frame(pos,dir); fx.frame(pos,dir);
    bool freight=id%5==0;
    bool patrol=id%9==2;
    V color=patrol?white*.62f:id%3==0?rgb(0xbf4720):id%3==1?steel:rgb(0x212639);
    V ion=patrol?rgb(0x1577ff):id%3==0?amber:cyan;
    float length=freight?4.63f:3.28f;
    // Swept fuselage, recessed underside, and a continuous glazed flight deck.
    loft(b,color,Paint,24,{{{0,.06f,-length},.58f,.196f},{{0,.074f,-length+.23f},.979f,.351f},
        {{0,.058f,-length+.825f},1.103f,.47f},{{0,.013f,-1.04f},1.174f,.523f},
        {{0,-.046f,.98f},1.101f,.522f},{{0,-.083f,length-.853f},.917f,.401f},
        {{0,-.131f,length-.318f},.626f,.303f},{{0,-.128f,length-.072f},.319f,.201f},
        {{0,-.128f,length},.003f,.005f}},X,Y);
    loft(b,black,Glass,24,{{{0,.262f,-2.412f},.268f,.143f},{{0,.293f,-1.989f},.688f,.32f},
        {{0,.43f,-1.392f},.846f,.474f},{{0,.468f,-.548f},.871f,.489f},
        {{0,.447f,.388f},.815f,.464f},{{0,.34f,1.21f},.751f,.361f},
        {{0,.197f,1.93f},.563f,.217f},{{0,.112f,2.47f},.322f,.126f},
        {{0,.09f,2.72f},.032f,.038f}},X,Y);
    for(float z:{-1.33f,-.58f,.38f}){
        float rx=z<0?.88f:.831f;
        loft(b,metal,Trim,22,{{{0,.456f,z-.052f},rx,.495f},{{0,.456f,z+.052f},rx,.495f}},X,Y);
    }
    oval(b,{0,-.374f,0},{.76f,.303f,length-.613f},metal,Grill,20);
    for(int j=-4;j<=4;j++)b.panel({0,-.674f,.23f*j},X*.646f,Z*.094f,black);
    for(float s:{-1.f,1.f}){
        oval(b,{s*.376f,.062f,-length+.041f},{.236f,.043f,.082f},red,Light,10,3.19f);
        oval(b,{s*.461f,-.122f,length-.13f},{.161f,.052f,.123f},white,Light,10,6.4f);
    }
    if(freight){
        b.box({0,.48f,-1.96f},{2.71f,1.97f,5.3f},metal,Grill);
        b.box({0,.53f,-1.96f},{2.75f,1.18f,5.37f},color,Paint);
        for(int j=-2;j<=2;j++) b.box({0,.491f,-1.96f+j*1.16f},{2.811f,2.05f,.136f},black);
        b.panel({1.441f,.67f,-1.88f},Z*2.7f,Y*.78f,amber,Display,45);
        b.panel({-1.441f,.67f,-1.88f},Z*(-2.7f),Y*.78f,amber,Display,45);
    }
    for(int sign:{-1,1}){
        float s=float(sign);
        V light=(s>0?red:mint);
        if(patrol){
            light=s>0?red:rgb(0x124aff);
            float intensity=s*sinf(t*14)>0?7.f:.14f;
            b.box({.319f*s,1.086f,-.2f},{.63f,.18f,.29f},light,Light,intensity);
            fx.panel({.34f*s,1.21f,-.2f},X*4+Z*4,Y*3,light,Halo,intensity*.32f);
        }
        float x=1.12f*s;
        for(int j=0;j<8;j++){
            float z=-1.9f+j*.521f;
            auto rail=[&](float d){return V{x*(1.055f-.052f*d*d),.024f-.038f*d,d};};
            b.tube(rail(z),rail(z+.481f),.018f,.018f,ion,5,Light,2.36f,false);
        }
        // Swept stabilisers with edge lighting.
        V tail={x*1.68f,.12f,-length+.21f};
        b.quad(tail,tail+Z*1.3f,tail+V{.23f*s,1.12f,-.32f},tail+V{.23f*s,1.12f,-.82f},color,Paint);
        b.box(tail+V{.23f*s,1.13f,-.56f},{.08f,.057f,.52f},light,Light,4.34f);
        for(int end:{-1,1}){
            V a={x*1.56f,-.135f,end*length*.66f};
            oval(b,a-X*(s*.546f),{.847f,.164f,.477f},metal,Paint,12);
            loft(b,color,Paint,18,{{a-Z*1.035f,.362f,.291f},{a-Z*.644f,.461f,.426f},
                {a-Z*.119f,.497f,.444f},{a+Z*.361f,.51f,.447f},{a+Z*.746f,.31f,.293f},
                {a+Z*.796f,.01f,.01f}},X,Y);
            loft(b,black,Trim,16,{{a-Z*.792f,.44f,.386f},{a-Z*1.109f,.379f,.326f},
                {a-Z*1.103f,.311f,.269f}},X,Y);
            loft(b,ion,Light,16,{{a-Z*1.107f,.306f,.269f},{a-Z*1.063f,.04f,.041f}},X,Y,4.f);
            loft(b,metal,Trim,24,{{a-Y*.071f,.492f,.55f},{a-Y*.291f,.531f,.541f},
                {a-Y*.396f,.493f,.493f},{a-Y*.48f,.452f,.452f},{a-Y*.517f,.409f,.409f}});
            loft(b,ion,Light,24,{{a-Y*.508f,.43f,.43f},{a-Y*.54f,.399f,.399f},
                {a-Y*.535f,.311f,.311f}},X,Z,4.16f);
            b.tube(a-Y*.513f,a-Y*.521f,.313f,.321f,black,20);
            for(int i=0;i<12;i++){
                V d=circle.p[12][i],q=circle.p[12][(i+1)%12];
                V p=a-Y*.531f;
                b.quad(p+d*.114f,p+d*.282f,p+q*.31f,p+d*.117f+q*.036f,steel,Trim);
            }
            oval(b,a-Y*.538f,{.096f,.058f,.096f},metal,Trim);
            fx.panel(a-Y*.51f,X*2.67f+Z*1.5f,Y*1.47f,ion,Halo,1.15f);
            fx.panel(a-Y*.944f,X*1.04f+Z*.64f,Y*1.72f,ion,Halo,.31f);
            if(end==1) b.box(a+Z*.773f,{.464f,.129f,.14f},white,Light,5.21f);
        }
    }
    fx.panel({0,-pos.y+.041f,0},X*12,Z*12,ion,Halo,.181f);
    if(patrol && pos.y<13){
        float x=2.69f*sinf(t*1.9f);
        V lamp={0,-.619f,1.85f};
        V aim={x,-pos.y+.051f,4.1f};
        fx.quad(aim-X*2.7f,aim+X*2.7f,lamp+X*.19f,lamp-X*.19f,white,Steam,2);
        fx.panel(aim,X*7,Z*10,white,Halo,.88f);
    }
    b.frame();fx.frame();
}
void transit(Batch& b,Batch& fx,float t){
    // The thin safety rails cross bright moving windows. Resolve their
    // fractional coverage instead of hiding a whole row of pixels at once.
    for(float s:{-1.f,1.f})
        fx.panel(viaduct(0)+V{0,.68f,s*1.62f},X*78,Y*.96f,metal,GuardRail,.108f);
    for(float z:{59.f,124.f})
        fx.panel({0,z<80?11.5f:21.4f,z-2.74f},X*27,Y*.96f,steel,GuardRail,.072f);
    // Center each flight's lifetime on its visible corridor. The distant
    // skyline hides the hull past z=260; the entire tail clears the eye by -40.
    for(int i=0;i<4;i++){
        float period=13.4f+i*5.173f;
        float phase=t+period*.5f-(i==0?6.4f:i==1?25.8f:i==2?16.4f:37.5f);
        constexpr float minCruise=15.4f,nearZ=-40.f,farZ=260.f,referenceZ=63.f;
        V dir=(i<2?X:Z)*(i%2?-1.f:1.f);
        float centerTime=dir.z*((nearZ+farZ)*.5f-referenceZ)/minCruise;
        int flight=int(floorf((phase-centerTime)/period));
        unsigned key=bits(eventSeed+i*37+flight*814+37);
        float age=phase-flight*period-period*.5f;
        float cruise=minCruise+random01(key+4)*7.47f;
        float along=age*cruise;
        if(i>0)along+=13*(random01(key+51)-.5f);
        V p;
        if(i<2){
            if(abs(along)>98)continue;
            p=dir*along+V{0,i==0?10.33f:8.55f,i==0?3.51f:-3.63f};
        }else{
            p=dir*along+V{i==2?-4.f:4.21f,linkOrigin.y+(i==2?4.8f:7.1f),referenceZ};
            if(p.z<nearZ||p.z>farZ)continue;
        }
        size_t first=b.a.size();
        shuttle(b,fx,p,dir,key,t);
        b.motion(first,dir*cruise);
    }
    for(int i=0;i<2;i++){
        float period=31.78f+i*18.27f;
        float clock=t+period*.5f-6.07f-i*11;
        int trip=int(floorf(clock/period));
        float speed=13.1f+6.81f*random01(trip*47+i);
        float d=(clock-period*(trip+.5f))*speed;
        if(fabsf(d)>78)continue;
        V hue=signColor(i*4+trip*3);
        for(int j=-3;j<=3;j++){
            float x=(d-j*12.1f)*(i?-1:1);
            if(fabsf(x)>24)continue;
            V center={x,i?22.12f:12.24f,i?124.f:59.f};
            size_t first=b.a.size();
            int end=(j==-3?1:j==3?-1:0)*(i?-1:1);
            coach(b,center,11.92f,2.9f,3.36f,hue,end,j==-3,4+j+i*9);
            b.motion(first,X*(i?-speed:speed));
        }
    }
    // One drain at a time, with quiet intervals between releases.
    constexpr V drains[]={{-14.4f,0,-8.2f},{23.2f,0,6.2f},{-14.4f,0,6.2f}};
    int vent=int(t/31.f);
    unsigned key=bits(eventSeed+vent*607+19);
    float age=t-31*vent-2-11*random01(key);
    float duration=8+7*random01(key+1);
    if(age>0&&age<duration){
        V anchor=drains[bits(key+2)%3];
        float height=1.73f+1.44f*random01(key+3);
        float power=ease(age/2.7f)*ease((duration-age)/3.9f);
        fx.panel(anchor+Y*(height*.5f),X*(height*.93f),Y*height,
                 anchor.x<0?rgb(0x9cc8de):rgb(0xeca39a),Vapour,power);
    }
}
