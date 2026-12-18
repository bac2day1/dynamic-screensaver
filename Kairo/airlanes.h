void roofSwifts(Batch& b,float t){
    int visit=int(t/193.f);
    unsigned seed=bits(eventSeed+visit*571+82);
    float age=fmodf(t,193.f)-(!eventSeed&&!visit?36.f:15+158*random01(seed));
    if(abs(age)>8)return;
    float side=seed%2?1.f:-1.f;
    int count=11+int(seed%14);
    for(int i=0;i<count;i++){
        unsigned k=bits(seed+73*i);
        float x=age*9.71f+random01(k)*16-8;
        float wave=.11f*x+random01(k+3);
        V p={side*x,42.5f+3.6f*sinf(wave)+6.4f*random01(k+6),42+11*random01(k+8)};
        V ahead=X*side,across=Z*side;
        float span=.39f+.27f*random01(k+9);
        float beat=t*(17+6*random01(k+11))+i*3.7f;
        float flap=ease(.43f+.93f*sinf(.98f*t+k%13));
        size_t first=b.a.size();
        b.tube(p-ahead*.26f,p+ahead*.17f,.017f,.067f,black,5);
        for(float s:{-1.f,1.f}){
            V wrist=p+(across*(.49f*s)+Y*(.154f+.37f*flap*sinf(beat))+ahead*.094f)*span;
            V tip=p+(across*s+Y*(.13f+.76f*flap*sinf(beat-.79f))-ahead*.43f)*span;
            b.quad(p-ahead*.18f,p+ahead*.13f,wrist,wrist-ahead*.196f,metal);
            b.quad(wrist-ahead*.196f,wrist,tip,tip,black);
        }
        b.motion(first,ahead*9.71f);
    }
}
void highTransit(Batch& b,Batch& fx,float t){
    roofSwifts(b,t);
    // Beyond the towers, crossing the moon, a heavy carrier with escort lights.
    int interval=int(floorf((t+37)/118.73f));
    float phase=t+37-interval*118.73f;
    unsigned pick=bits(eventSeed+interval*911+31);
    int sign=pick%2?1:-1;
    float crossing=phase-44.3f-31.f*random01(eventSeed+interval);
    if(abs(crossing)<36){
        V pos={sign*crossing*6.3f,161+29*random01(pick+18),240};
        size_t first=b.a.size();
        b.frame(pos,X*float(sign));fx.frame(pos,X*float(sign));
        V tint=signColor(pick);
        surface(b,28,29,true,tint,Airship,[&](int i,int j){
            float a=PI*(j/28.f-.5f);
            V d=circle.p[28][i];
            float radius=5.44f*cosf(a)*(1+.132f*sinf(a));
            return V{d.x*radius,d.z*radius,19*sinf(a)};
        },float(pick%3));
        for(size_t i=first;i<b.a.size();i++){
            auto& v=b.a[i];
            v.u=(v.p.x-pos.x)/38.f+.5f;
            v.v=(v.p.y-pos.y)/10.88f+.5f;
        }
        loft(b,steel,Paint,16,{{{0,-4,-13},.09f,.11f},{{0,-4.69f,-8},2.51f,1.42f},
            {{0,-4.91f,6},2.92f,1.67f},{{0,-4.1f,13},1.31f,1.18f},{{0,-3.6f,15},.07f,.08f}},X,Y);
        for(int s:{-1,1}){
            b.panel({s*2.89f,-5.47f,.27f},Z*14.6f,Y*1.29f,amber,31,62);
            b.panel({s*2.71f,-6.01f,1.12f},Z*16.8f,Y*.48f,tint*2.61f,Strip,.46f);
            b.quad({0,0,-9},{0,0,-16},{0,s*7.f,-20},{0,s*7.f,-16},metal);
            b.quad({0,-.43f,-9},{0,-.43f,-16},{s*6.4f,-.77f,-20},{s*6.4f,-.77f,-16},steel,Paint);
            b.box({0,s*7.f,-17},{.52f,.517f,1.94f},red,Light,6);
            b.tube({s*4.f,-3,-13},{s*4.f,-3,-6},1.55f,1.354f,black);
            b.box({s*4.f,-3,-13},{2,.72f,.65f},cyan,Light,4);
            for(int j=0;j<3;j++){
                V escort={s*(6.f+j*5),s*(10.f+j*2),-7.f-j*9.f};
                b.tube(escort,escort+Z*4,.52f,.34f,black);
                b.box(escort,{.744f,.38f,.43f},red,Light,5);
            }
        }
        b.motion(first,X*(sign*6.3f));
        b.frame();fx.frame();
    }
    // Coach centres and couplings follow the same level track.
    float period=23.62f;
    int trip=int(floorf((t+4)/period));
    float u=fmodf(t+4,period)-period*.5f;
    int dir=trip%2?1:-1;
    for(int i=-4;i<=4;i++){
        float x=dir*(u*11.f-3.86f*i);
        if(abs(x)>34) continue;
        V p=viaduct(x)+Y*1.15f;
        size_t first=b.a.size();
        coach(b,p,3.81f,1.97f,2.21f,signColor(trip),i==-4?dir:i==4?-dir:0,i==-4,105+i);
        b.motion(first,X*(11.f*dir));
        b.frame();
    }
    for(int i=0;i<12;i++){
        float pace=7.6f+random01(i)*9;
        float d=fmodf(t*pace+random01(i+18)*231,232.f)-116;
        V pos={i%2?d:-d,33+random01(i+43)*39,91+49*random01(i+13)};
        size_t first=b.a.size();
        b.tube(pos-X*1.7f,pos+X*1.7f,.601f,.31f,black,6);
        b.box(pos,{3.14f,.247f,.96f},i%3?cyan:amber,Light,2.38f);
        b.motion(first,X*(i%2?pace:-pace));
    }
}
