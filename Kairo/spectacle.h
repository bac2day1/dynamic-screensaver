// A pulsing bell with travelling waves along its rim. Each trailing strand
// follows an earlier phase of the same pulse as the bell climbs.
void medusa(Batch& fx,V pos,float r,float phase,V color,float power){
    float breath=.94f+.11f*sinf(phase);
    auto bell=[&](float u,float v){
        float a=TAU*u;
        float radius=sinf(v*1.81f)*breath*(1+.064f*v*v*cosf(12*a+phase));
        float h=cosf(v*1.53f)*(1.79f-breath)+v*v*.078f*sinf(12*a+phase);
        return pos+V{radius*cosf(a),h,radius*sinf(a)}*r;
    };
    for(int j=0;j<10;j++)for(int i=0;i<48;i++){
        float u=i/48.f,w=(i+1)/48.f,v=j*.1f,q=v+.1f;
        fx.quad(bell(u,v),bell(w,v),bell(w,q),bell(u,q),color,18,power*.64f,2*u-1,2*w-1);
        for(int k=0;k<6;k++)fx.a[fx.a.size()-6+k].v=(k==2||k>3)?q:v;
    }
    fx.panel(pos+Y*(.32f*r),X*(r*3.3f),Y*(r*2.72f),color,Halo,power*2.6f);
    for(int i=0;i<18;i++){
        float u=i/18.f,k=random01(i+27);
        V root=bell(u,1);
        float h=(i%3?1.61f:3.03f)+k*.47f;
        V last=root;
        for(int j=1;j<=19;j++){
            float v=j/19.f;
            float wave=8*v-phase*.86f+u*TAU;
            V p=pos+(root-pos)*(1-.68f*v)+V{.34f*sinf(wave)+.47f*v,-h,.35f*cosf(wave)}*(r*v);
            float thickness=r*(i%3?.009f:.021f)*(1-.87f*v);
            fx.tube(last,p,thickness,thickness,color,4,19,power*(1-.71f*v),false);
            last=p;
        }
    }
}
void jellyfish(Batch& fx,float t){
    // Independent drift with a quiet interval on both sides of a ray visit.
    int visit=int(t/287.f);
    unsigned k=bits(eventSeed^0xa6377u^(visit*881u));
    float at=visit*287.f+60+154*random01(k);
    for(int i=int(at/169)-1;i<=int(at/169)+1;i++){
        float gap=at-rayVisit(i);
        if(abs(gap)<39.f)at=rayVisit(i)+copysignf(39.f,gap);
    }
    float age=t-at,side=k%2?1.f:-1.f;
    if(abs(age)<10){
        float power=ease((10-abs(age))*.44f);
        V pos={side*4.68f*sinf(.28f*age),30.63f+1.49f*age-.55f*cosf(age*1.78f),38-3.21f*age};
        fx.panel({pos.x,.026f,pos.z},X*19,Z*19,rgb(0x557eff),Halo,power*.104f);
        medusa(fx,pos,6.81f,age*1.78f,rgb(0x38e4ff),power);
        medusa(fx,pos+V{-9.19f,6.07f,4.4f},3.43f,age*1.94f+2,rgb(0xf666ce),power*.92f);
        medusa(fx,pos+V{8.23f,-2.22f,8.77f},2.67f,age*2.07f,rgb(0x7b8aff),power);
    }
}

void skyEvents(Batch& b,Batch& fx,float t){
    jellyfish(fx,t);
    // Alternating visits with variable start times. Fixed capture
    // times keep each event easy to inspect in the short sample film.
    int slot=int(t/137);
    unsigned key=bits(eventSeed+slot*797);
    int scene=(slot+int(bits(eventSeed)%2))%2;
    float age=t-slot*137-21-92*random01(key+5);
    if(!eventSeed&&!slot){
        scene=t<40?0:1;
        age=t-(scene==0?12.f:66.f);
    }
    float side=key%2?-1.f:1.f;
    if(scene==0&&age> -12&&age<9){
        // A staggered formation fits between the two viaducts, below the tube.
        for(int i=0;i<3;i++){
            float elapsed=age-.742f*i;
            V pos={side*(i==0?0.f:i==1?-3.38f:3.38f),15.47f,12-19*elapsed};
            if(pos.z< -40||pos.z>230)continue;
            V f=Z*(-1);
            size_t first=b.a.size();
            shuttle(b,fx,pos,f,i?2:3,t+i*.143f);
            b.motion(first,f*19);
            for(int s:{-1,1}){
                V tint=i?(s>0?red:rgb(0x205aff)):amber;
                float flash=i?(s*sinf(14*t+2*i)>0?3.4f:.39f):.69f;
                V start=pos-X*(s*1.82f)-Y*.24f-f*2.91f;
                fx.panel(start,X*5,Y*4,tint,Halo,flash);
                fx.tube(start,start-f*5.62f,.129f,.002f,tint,6,19,flash*.51f,false);
            }
        }
    }
    // The small vertiport stays on the parapet between flights.
    V pad={13.65f,20.03f,15.68f};
    b.tube(pad+V{1.69f,-3.16f,.97f},pad-Y*.35f,1.04f,3.64f,metal,24,Paint);
    for(int s:{-1,1})
        b.tube(pad+V{2.12f,-3.f,1.4f},pad+V{2.62f*s,-.41f,-2.64f},.16f,.105f,steel,8,Trim);
    b.tube(pad-Y*.38f,pad,4.46f,4.46f,black,32,Grill);
    b.tube(pad-Y*.26f,pad-Y*.19f,4.48f,4.48f,cyan,32,Light,2,false);
    for(int j=0;j<12;j++){
        V p=pad+circle.p[12][j]*3.53f;
        b.tube(p-Y*.49f,p-Y*.37f,.123f,.234f,metal,8,Trim);
        b.tube(p-Y*.458f,p-Y*.508f,.114f,.099f,j%3?white:amber,8,Light,2.1f);
    }
    if(scene!=1||abs(age)>16.4f)return;
    bool out=age>0;
    float u=max(0.f,(abs(age)-2.5f)/10.f);
    float yaw=PI*(1+ease((age+2.1f)/4.2f));
    // Level off after takeoff and continue into the distant skyline.
    float climb=14*u*u+17*u*u*u;
    if(climb>20)climb=20+18*(1-expf(-(climb-20)/18));
    V pos=pad+V{-.78f-12.8f*ease(u*1.87f),1.67f+climb,123*u*u*u-1.21f};
    V f={sinf(yaw),0,cosf(yaw)};
    shuttle(b,fx,pos,f,7,t);
    float gear=ease((.55f-u)*4);
    if(gear>.01f){
        b.frame(pos,f);
        for(int s:{-1,1})for(int k:{-1,1}){
            V strut={s*.72f,-.23f,1.58f*k};
            V foot=strut+V{.56f*s,-1.35f,0}*gear;
            b.tube(strut,foot,.09f,.061f,steel,7,Trim);
            b.box(foot,{.26f,.178f,.48f},black,Paint);
            b.box(foot-Z*.25f,{.17f,.062f,.064f},amber,Light,1.95f);
        }
        b.frame();
    }
    for(int j=0;j<12;j++){
        V rim=pad+circle.p[12][j]*4.32f;
        float chase=.26f+powf(.5f+.5f*cosf(j*PI/6-t*4),7);
        fx.panel(rim,X*2,Y*1.4f,out?mint:amber,Halo,2*chase*ease((1-u)*4));
        float wash=ease(4*u)*ease((.58f-u)*4);
        if(wash>0)fx.panel(rim+Y*.61f,X*3,Z*1.4f+Y*1.4f,cyan*wash,Steam,float(j));
    }
}
