// Continuous-section alloy shells, recessed observation windows and rubber
// gangways. Both elevated lines use the same construction at different scales.
void coach(Batch& b,V center,float length,float height,float width,V stripe,int end,bool lead,int seed){
    float l=length*.5f,h=height*.5f,w=width*.5f;
    b.frame(center);
    const float span[]={-1,-.979f,-.936f,-.78f,.78f,.936f,.979f,1};
    const float bevel[]={.002f,.84f,.986f,1,1,.986f,.84f,.002f};
    surface(b,24,8,true,rgb(0xa6b6c2),30,[&](int i,int j){
        V p=circle.p[24][i];
        auto curve=[](float d){return copysignf(powf(abs(d),.354f),d);};
        float y=curve(p.x),z=curve(p.z);
        float nose=max(0.f,span[j]*end-.78f)/.22f;
        float taper=bevel[j]*(1-.14f*nose);
        return V{span[j]*l-end*nose*h*.26f*(.72f+y),y*h*taper,z*w*taper};
    });
    b.box({0,-h,0},{length*.82f,h*.32f,width*.76f},black,Grill);
    b.box({0,h,0},{length*.64f,.17f,width*.66f},metal,Grill);
    for(int s:{-1,1}){
        if(s!=end)b.box({s*l,0,0},{.205f,h*1.58f,width*.78f},black,Grill);
        b.box({s*l*.61f,-h*.934f,0},{length*.21f,h*.41f,width*.89f},metal,Paint);
        float band=length*(end?.805f:.927f);
        float x=-end*l*.083f;
        V p={x,.115f*h,s*(w+.016f)};
        // Keep the light strips on a continuous side panel even below one pixel.
        b.panel({x,0,p.z},X*band,Y*(h*1.82f),stripe,31,float(seed));
        for(int k:{-1,1}){
            if(k==end)continue;
            float door=min(1.13f,length*.15f);
            V at={l*k*.729f,-.064f*h,p.z+s*.026f};
            b.panel(at,X*door,Y*(1.62f*h),metal,Paint);
            b.panel(at+Y*.19f*h+Z*(s*.01f),X*(door*.81f),Y*(.81f*h),black,Glass);
            b.panel(at+Z*(s*.02f),X*.034f,Y*(1.62f*h),black);
            b.panel(at+Y*(h*.652f)+Z*(s*.02f),X*(door*.76f),Y*.31f,amber*1.96f,Strip,.22f);
        }
    }
    if(end){
        b.panel({end*(l-h*.272f),.19f*h,0},Z*(w*1.43f),V{-end*.27f*h,h*.99f,0},black,Glass);
        for(int s:{-1,1})b.box({end*(l-.058f*h),-.427f*h,s*w*.512f},{.134f,.129f,w*.44f},lead?white:red,Light,6);
    }
    b.frame();
}
