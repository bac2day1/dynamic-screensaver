// Face down the avenue: the wide lens stretches objects at the edge.
const V clockAxis=Z;
constexpr float clockShaftTop=5.15f;
const V clockCenter=clockBed+Y*(clockShaftTop+1.04f);
const V clockBrass=rgb(0xe7ad58),clockIron=rgb(0x10232b);

void plazaClock(Batch& b){
    b.frame(clockBed,clockAxis);
    auto collar=[&](float y,float h,float bottom,float top,V tint){
        b.tube(Y*y,Y*(y+h),bottom,top,tint,24,Paint);
    };
    collar(.59f,.14f,.345f,.317f,clockIron);
    collar(.73f,.037f,.316f,.303f,clockBrass);
    collar(.767f,.79f,.293f,.211f,clockIron);
    collar(1.55f,.065f,.226f,.232f,clockBrass);
    collar(1.61f,.21f,.236f,.117f,clockIron);
    collar(1.82f,.041f,.119f,.138f,clockBrass);
    collar(1.86f,clockShaftTop-1.86f,.115f,.096f,clockIron);
    collar(clockShaftTop,.056f,.134f,.141f,clockBrass);
    collar(clockShaftTop+.05f,.247f,.114f,.36f,clockIron);
    collar(clockShaftTop+.28f,.048f,.372f,.38f,clockBrass);
    for(int i=0;i<12;i++){
        V r=circle.p[12][i];
        b.tube(r*.284f+Y*.79f,r*.215f+Y*1.53f,.018f,.013f,metal,6);
        b.tube(r*.113f+Y*1.86f,r*.095f+Y*clockShaftTop,.013f,.011f,metal,6);
    }
    b.frame(clockCenter,clockAxis);
    b.tube(Z*.212f,Z*(-.208f),.866f,.866f,clockIron,64,Paint,0,false);
    for(float side:{-1.f,1.f}){
        V axis=Z*side;
        b.tube(axis*.176f,axis*.218f,.889f,.886f,clockBrass,64,Paint);
        b.tube(axis*.218f,axis*.264f,.866f,.811f,clockIron,64,Paint);
        b.tube(axis*.264f,axis*.287f,.77f,.742f,clockBrass,64,Paint);
        b.tube(axis*.287f,axis*.298f,.714f,.705f,black,64);
        V center=axis*.3f;
        for(int i=0;i<64;i++){
            auto edge=[&](int k){
                float angle=TAU*k/64;
                return center+V{-side*sinf(angle),cosf(angle),0}*.69f;
            };
            b.quad(center,edge(i),edge(i+1),center,white,ClockDial);
            for(size_t j=b.a.size()-6;j<b.a.size();j++){
                auto& v=b.a[j];
                V delta=v.p-clockCenter;
                v.u=-side*dotXZ(delta,b.right)/.69f;
                v.v=delta.y/.69f;
                v.n=b.forward*side;
            }
            if(i%4==0)oval(b,edge(i)*1.154f-axis*.08f,{.023f,.023f,.02f},clockBrass,Paint,6);
        }
        // Cast side brackets, with a rolled brass scroll and acorn finial.
        V post=X*(side*.83f);
        b.tube(post-Y*.53f,post+Y*.56f,.069f,.063f,clockIron,12,Paint);
        for(float s:{-1.f,1.f}){
            V tip=post+Y*(s*.56f);
            oval(b,tip,{.095f,.1f,.095f},clockBrass,Paint,10);
            b.tube(tip,tip+Y*(s*.156f),.072f,.012f,clockIron,10,Paint);
            for(float face:{-1.f,1.f}){
                V prev=tip;
                for(int i=1;i<=20;i++){
                    float u=i/20.f;
                    V p=V{side*.654f,s*.565f,face*.194f}+V{side*cosf(7.7f*u),s*sinf(7.7f*u),0}*(.17f-.13f*u);
                    b.tube(prev,p,.026f,.025f,clockBrass,6,Paint);
                    prev=p;
                }
            }
        }
    }
    collar(.842f,.095f,.177f,.156f,clockIron);
    collar(.932f,.041f,.195f,.194f,clockBrass);
    collar(.969f,.123f,.213f,.061f,clockIron);
    oval(b,Y*1.133f,{.085f,.1f,.085f},clockBrass,Paint,14);
    collar(1.21f,.107f,.045f,.004f,clockBrass);
    oval(b,Y*1.31f,{.031f,.037f,.031f},clockBrass,Paint,10);
    b.frame();
}

void clockHands(Batch& b,float hour){
    for(float side:{-1.f,1.f}){
        b.frame(clockCenter+clockAxis*(side*.3f),clockAxis*(-side));
        auto hand=[&](float turns,float length,float width,float depth){
            float angle=turns*TAU;
            V along={sinf(angle),cosf(angle),0},across={along.y,-along.x,0};
            V hub=Z*(-depth),tip=hub+along*length;
            V shoulder=hub+along*(length*.57f);
            b.quad(hub-along*.107f-across*(width*.52f),hub-along*.107f+across*(width*.52f),
                   shoulder+across*width,shoulder-across*width,black);
            b.quad(shoulder-across*width,shoulder+across*width,tip,tip,black);
            b.panel(shoulder-Z*.002f,across*(width*.58f),along*(length*.21f),clockBrass,Paint);
        };
        hand(hour/12,.411f,.055f,.018f);
        hand(hour-floorf(hour),.594f,.033f,.036f);
        b.tube(Z*(-.01f),Z*(-.055f),.065f,.048f,clockBrass,16,Paint);
        oval(b,Z*(-.056f),{.031f,.031f,.019f},clockIron,Paint,8);
    }
    b.frame();
}
