// Point lights and ribbons trace the two local projections in world space.
// Use premultiplied colours so the facades remain visible through the light.
void koiShow(Batch& fx,V base,V right,V forward,float age,float power){
    for(int fish=0;fish<3;fish++){
        float turn=age*.72f+fish*TAU/3;
        float scale=fish?.66f:1.f;
        V center=base+right*(1.09f*cosf(turn))+forward*(1.08f*sinf(turn))
                  +Y*(5.91f+.69f*sinf(turn*1.52f+fish)+.32f*cosf(age*.77f));
        V along=right*(-sinf(turn))+forward*cosf(turn),out=cross(Y,along);
        V hue=fish==1?cyan:fish==2?pink:rgb(0xff9d26);
        auto axis=[&](float u){
            return center+(along*(1.12f-2.21f*u)+Y*(.147f*sinf(turn*2-u*3))
                 +out*(.57f*u*u*sinf(4.25f*age-u*6.29f+fish)))*scale;
        };
        auto point=[&](int i,int j){
            float u=i/20.f;
            V d=circle.p[14][j%14];
            float radius=scale*(.041f+.488f*sqrtf(max(0.f,sinf(u*PI)))*(1-u));
            return axis(u)+(Y*d.x+out*(.769f*d.z))*radius;
        };
        for(int i=0;i<20;i++)for(int j=0;j<14;j++){
            V color=(i>3&&i<7&&j>6)||(i>11&&i<15&&j<7)?white:hue;
            fx.quad(point(i,j),point(i+1,j),point(i+1,j+1),point(i,j+1),color,34,power,i*.05f,(i+1)*.05f);
        }
        for(float s:{-1.f,1.f}){
            V eye=axis(.156f)+(out*(.169f*s)+Y*.083f)*scale;
            oval(fx,eye,{.057f,.057f,.057f},white,19,7,power*2.15f);
            V root=axis(.86f);
            for(int j=0;j<9;j++){
                float u=j/8.f;
                V tip=axis(1.22f+.15f*u)+Y*(s*.517f*u*scale);
                fx.tube(root,tip,.026f*scale,.008f*scale,hue,4,19,power*(1-.47f*u),false);
                V fin=axis(.51f)+(out*(s*.48f)-Y*(.354f*u))*scale;
                fx.tube(axis(.26f),fin,.019f,.006f,hue,4,19,power*.59f,false);
            }
        }
        fx.panel(center,right*3.6f,Y*2.36f,hue,Halo,power*.93f);
    }
}
// A kinetic light sculpture unfurls above the western roof garden.
void roofBloom(Batch& fx,float t){
    int visit=int(t/191.f);
    unsigned k=bits(eventSeed+visit*713+851);
    float age=fmodf(t,191.f)-(!visit&&!eventSeed?49.f:12+119*random01(k));
    if(age<0||age>26)return;
    float strength=ease(age*.45f)*ease((26-age)*.23f);
    float opening=ease((age-1.6f)/7.8f);
    V center={-43.2f,23.34f+9.32f*ease(age/6.31f)+.61f*sinf(age*1.11f),14};
    V gold=rgb(0xff9943),orchid=rgb(0xff329f);
    V up=unit({.41f,1,-.6f}),right=unit(cross(up,Z)),front=cross(right,up);
    for(int layer=0;layer<3;layer++)for(int i=0;i<8;i++){
        float angle=i*PI*.25f+layer*.411f+age*.158f;
        V d=right*cosf(angle)+front*sinf(angle),side=cross(up,d);
        float spread=.131f+(.951f-.239f*layer)*opening+.061f*sinf(age+i*1.23f);
        V hue=layer==0?orchid:layer==1?rgb(0xff7992):gold;
        auto petal=[&](float u,float v){
            float width=sinf(PI*v);
            float reach=(8.94f-1.56f*layer)*v;
            float tilt=.17f+1.64f*spread*v;
            return center+d*(reach*sinf(tilt))+side*(u*width*2.27f)
                    +up*(reach*cosf(tilt)+width*(.89f*u*u+.64f));
        };
        for(int j=0;j<11;j++)for(int n=0;n<4;n++){
            float u=n*.5f-1,v=j/11.f,w=u+.5f,end=(j+1)/11.f;
            fx.quad(petal(u,v),petal(w,v),petal(w,end),petal(u,end),hue,18,strength*.43f,u,w);
            for(int m=0;m<6;m++)fx.a[fx.a.size()-6+m].v=(m==2||m>3)?end:v;
            if(n==0)fx.tube(petal(u,v),petal(u,end),.037f,.029f,hue,4,19,strength*.77f,false);
        }
    }
    fx.panel(center,X*21,Y*18,gold,Halo,strength*2.5f);
    for(int i=0;i<84;i++){
        float v=fmodf(.133f*age+random01(k+i),1.f);
        V p=center+radial(i*1.572f+age*.74f)*((2+9*random01(i))*v)+Y*(v*14);
        fx.panel(p,X*.937f,Y*1.43f,i%2?gold:orchid,Halo,strength*2.3f*sinf(PI*v));
    }
}
// On still evenings, tiny moths climb out of the planted beds, circle a
// street light and settle back into the leaves before the next visit.
void gardenFlight(Batch& fx,float t){
    float hour=cityHour(t);
    if(hour<18||hour>=23||rainfall(t)>.01f)return;
    int visit=int(t/73.f);
    unsigned seed=bits(eventSeed+visit*467);
    float age=t-73*visit-5-26*random01(seed);
    if(age<=0||age>31)return;
    float sign=seed%2?1.f:-1.f;
    V root={sign*16.41f,1.19f,8.18f},lamp={sign*22.41f,6.37f,7.61f};
    for(int i=0;i<16;i++){
        unsigned key=bits(seed+i);
        float u=(age-random01(key)*6)/25;
        if(u<=0||u>=1)continue;
        float a=TAU*(u*(4+random01(key+71)*5)+random01(key+103));
        float lift=ease(u*3)*ease((1-u)*3);
        V p=root+(lamp-root)*lift+radial(a)*(.54f+.46f*sinf(.57f*a))+Y*(.39f*cosf(1.3f*a));
        float size=.094f*sinf(PI*u);
        for(float side:{-1.f,1.f}){
            V wing=(radial(a)*(.91f*side)+Y*sinf(27*t+i))*size;
            V tangent=radial(a+PI*.5f)*size;
            fx.quad(p,p+wing-tangent*.33f,p+wing+tangent*.67f,p+tangent*.31f,
                    i%3?rgb(0xffcb63):mint,19,.78f);
        }
        fx.panel(p,X*.44f,Y*.44f,amber,Halo,.72f*sinf(PI*u));
    }
}
void localShows(Batch& b,Batch& fx,float t){
    roofBloom(fx,t);
    gardenFlight(fx,t);
    for(int s:{-1,1}){
        float interval=s<0?84.7f:61.21f;
        int visit=int(t/interval);
        float span=s<0?23.f:29.f;
        float start=3+(interval-span-8)*random01(eventSeed+visit*279+s*61);
        if(!eventSeed&&!visit)start=s<0?1.5f:28.2f;
        float age=fmodf(t,interval)-start;
        float power=ease(min(age,span-age)*.63f);
        V base=plazaCenter(s),f=plazaAxis(s),r={f.z,0,-f.x};
        if(s<0){
            Shift shop(t);
            power*=shop.power();
            if(power<=0)continue;
        }
        // A visitor lifts the phone, holds a shot, then lowers it again.
        V visitor=base+r*(s<0?-1.39f:2.19f)-f*3.38f;
        float shot=ease((age-1.12f)*.8f)*ease((7.14f-age)*1.04f);
        V look=unit(f+r*(s<0?.381f:-.56f));
        if(s>0){
            footTraffic.push_back({visitor,{}});
            drawWalker(b,fx,visitor,look,4260,t,0,0,1,0,0,-1,shot);
        }else{
            Shift shop(t);
            float departure=max(0.f,10-min(shop.sinceOpen,shop.untilClose));
            bool leaving=shop.untilClose<shop.sinceOpen;
            float travel=rampDistance(departure,.65f)*1.5f;
            visitor=visitor-Z*travel;
            float walk=ease(departure/.65f);
            V dir=unit(look*(1-walk)+Z*(walk*(leaving?-1.f:1.f)));
            footTraffic.push_back({visitor,dir*(walk*1.5f)});
            drawWalker(b,fx,visitor,dir,8991,t,leaving?travel:-travel,walk,1.5f,0,0,-1,shot*(1-walk));
        }
        if(s>0)power=1.f;
        else if(age<0||age>span)continue;
        fx.quad(base+Y*3.24f-r*.17f,base+Y*3.24f+r*.17f,base+Y*6+r*.89f,
                base+Y*6-r*.89f,s<0?amber:cyan,34,power*.18f);
        fx.panel(base+Y*.027f-f*2.24f,r*7.1f,f*5.1f,s<0?amber:cyan,Halo,power*.127f);
        if(s<0)koiShow(fx,base,r,f,age,power);
        else{
            V center=base+Y*6.24f;
            fx.panel(center,r*5.26f,Y*4.98f,mint,MetroMap,power);
            fx.panel(center-Y*2.49f,r*4.41f,Y*1.12f,cyan,Halo,power*.64f);
        }
    }
}
