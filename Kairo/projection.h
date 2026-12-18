// Public light installation. A travelling wave bends the wings about the spine.
float rayVisit(int event){
    unsigned key=bits(eventSeed+event*407);
    return event*169.f+(event?36+88*random01(key):23+10*random01(key));
}
void projection(Batch& fx,float t){
    float age=t-rayVisit(int(t/169.f));
    if(age< -10||age>11)return;
    float strength=clamp(min((age+10)*.36f,(11-age)*.31f),0.f,1.f);
    float wave=age*1.53f,bank=.137f*sinf(.61f*age);
    float x=2.32f*sinf(age*.45f+.5f);
    // Descend on a shallow glide above the tube's projected upper edge,
    // including the low wingtip on the near end of the diagonal span.
    float z=29-age*6.21f;
    float rise=.5f*(z-22+sqrtf((z-22)*(z-22)+36));
    V center={x,36.7f+.503f*rise+.92f*cosf(age*.65f),z};
    V tint=bits(eventSeed+unsigned(t/169.f)*407)%3?cyan:rgb(0x32ffed);
    fx.panel({center.x,.026f,center.z},X*24,Z*17,tint,Halo,.097f*strength);
    auto point=[&](float u,float v){
        float a=fabsf(u),span=11.84f*u;
        float front=-5.16f*sqrtf(1-a)+2.32f*a+.72f*powf(a,4);
        float rear=front+(.23f+10.24f*powf(1-a,1.13f))*(1-.17f*sinf(PI*a));
        float h=4.24f*a*a*sinf(wave-1.83f*a-v*1.4f)+span*bank;
        h-=1.41f*expf(-a*a*11)*sinf(PI*v);
        h+=.64f*sinf(PI*a)*cosf(PI*v);
        return center+V{span,h,front+(rear-front)*v};
    };
    for(int j=0;j<26;j++)for(int i=0;i<68;i++){
        float u=float(i)/34-1,w=float(i+1)/34-1,v=j/26.f,end=(j+1)/26.f;
        fx.quad(point(u,v),point(w,v),point(w,end),point(u,end),tint,18,strength,u,w);
        for(int k=0;k<6;k++)fx.a[fx.a.size()-6+k].v=(k==2||k>3)?end:v;
    }
    V tail=point(0,1);
    for(int i=1;i<=45;i++){
        float s=i/45.f;
        V p=point(0,1)+V{1.62f*s*sinf(s*6-wave),.72f*sinf(s*7-wave)*s,s*12};
        fx.tube(tail,p,.105f-.083f*s,.1f-.084f*s,tint,6,19,strength,false);
        tail=p;
    }
    for(int s:{-1,1}){
        V p=point(s*.127f,.012f);
        for(int j=1;j<=13;j++){
            float a=j/13.f;
            V q=point(s*.127f,.012f)+V{s*.53f*sinf(4*a),-.72f*sinf(PI*a),-2.62f*a};
            fx.tube(p,q,.48f-.32f*a,.45f-.33f*a,tint,9,19,strength,false);
            p=q;
        }
        V eye=point(s*.148f,.067f)-Y*.25f;
        fx.panel(eye,X*1.3f,Y*1.38f,white,Halo,2.4f*strength);
    }
    for(int j=0;j<460;j++){
        float s=fmodf(t*.29f+random01(j+3),1.f);
        float u=random01(j+137)*2-1;
        V p=point(u,.96f)+V{u*1.61f*s,s*(4.7f-2.7f*random01(j+4)),s*10};
        float a=.031f+.077f*random01(j+18);
        fx.panel(p,X*a,Y*(a*1.37f),tint,19,strength*(1-s));
    }
}
