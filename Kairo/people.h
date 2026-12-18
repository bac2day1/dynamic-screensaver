// Locomotion, clothing and gestures.
// Footfall phase runs from heel strike to the next heel strike of the same foot.
// During stance the world-space pivot stays put as weight rolls from heel to toe.
struct Step{
    V ankle,toe,up;
    float air;
};
Step footfall(float cycle,float stride,float side,float motion,float turnout,bool run){
    float u=cycle-floorf(cycle);
    // Heel contact, load, flat stance, toe-off and swing. The foot rolls
    // about its ground contact until the opposite leg has taken the load.
    float stance=run?.354f:.598f;
    float airborne=ease((u-stance)/.128f)*(1-ease((u-.715f)/.239f));
    float release=ease((u-stance+.181f)/.252f)*(1-ease((u-stance-.071f)/.184f));
    float pitch=motion*(.668f*release-.218f*(1-ease(u/.085f)+ease((u-.874f)/.119f)));
    float swing=clamp((u-stance)/(1-stance),0.f,1.f);
    if(run){
        // Roll off the planted toe, fold the heel up behind the thigh,
        // then lower the foot under the knee before taking weight.
        float lift=sinf(PI*swing);
        airborne=lift*lift*(1.f+.89f*cosf(PI*swing));
        float toeOff=ease((u-.196f)/.264f)*(1-ease((u-.46f)/.316f));
        pitch=motion*(.99f*toeOff-.085f*(1-ease(u/.091f)+ease((u-.832f)/.168f)));
    }
    float pivot=pitch<0?-.086f:.203f;
    float c=cosf(pitch),s=sinf(pitch);
    // Smooth return with zero velocity at both ground contacts.
    float advance=ease(swing);
    float z=((run?.169f:.240f)-u+advance)*stride*motion+.064f*side*(1-motion);
    V fore=unit(V{side*turnout,0,1});
    V toe=fore*c-Y*s,up=Y*c+fore*s;
    V flat={side*(.109f-motion*(.047f-.017f*airborne)),.004f+(run?.192f:.047f)*airborne*motion,z};
    V ankle=flat+(fore-toe)*pivot+up*.074f;
    return {ankle,toe,up,airborne*motion};
}
V solveKnee(V hip,V ankle,float side){
    V d=hip-ankle;
    float r=sqrtf(d.x*d.x+d.y*d.y+d.z*d.z);
    V axis=d*(1/r);
    V plane=unit(cross(X-Z*(side*.11f),axis));
    constexpr float thigh=.456f,shin=.443f;
    float along=.5f*(r+(shin*shin-thigh*thigh)/r);
    // Soften full extension through mid-stance, avoiding a snapping knee.
    float bend=shin*shin-along*along;
    return ankle+axis*along+plane*sqrtf(.00076f+.5f*(bend+sqrtf(bend*bend+.000012f)));
}
// Conservative horizontal bounds include the moving eye, shadows and the
// reflected camera. Steering continues even when a walker is out of shot.
static float walkLeft=4.17f,walkRight=4.17f;
bool inWalkView(V pos,float margin=0){
    return pos.z>=-24-margin&&pos.z<=129&&abs(pos.x)<=128
        &&pos.x>=-walkLeft*(pos.z+25)-6-margin&&pos.x<=walkRight*(pos.z+25)+4+margin;
}
void drawWalker(Batch& b,Batch& fx,V pos,V f,unsigned key,float t,float traveled,float walk,float pace,float talk=-1,float show=0,float canopy=-1,float photo=0,float sip=0,float cheer=0){
    if(!inWalkView(pos))return;
    size_t first=b.a.size();
    float dist2=pos.x*pos.x+(pos.z+24)*(pos.z+24);
    bool nearView=dist2<476,mid=dist2<1225;
    int n=nearView?16:mid?10:dist2<3600?6:4;
    static const V coats[]={rgb(0x183940),rgb(0x211833),rgb(0x333544),rgb(0x734255),rgb(0xb47532),
        rgb(0x26272b),rgb(0x181725),rgb(0xb6272c),rgb(0x0a656a),rgb(0xada191),
        rgb(0xd9c9ad),rgb(0x477c60),rgb(0x546190),rgb(0xbf5e37),rgb(0x925b8a),
        rgb(0x264c87),rgb(0x7c2935),rgb(0x47737c),rgb(0xe0a14f),rgb(0x775e49),
        rgb(0xb6c6cd),rgb(0x546333),rgb(0x4d3662),rgb(0x317f83)};
    V coat=coats[bits(key+187)%24]*(.73f+.46f*random01(key+44));
    V pants=rgb(0x111521)+coats[bits(key+17)%24]*(.04f+.21f*random01(key+13));
    V fabric=coats[bits(key+733)%24];
    V skin=rgb(0xe79871)*(.41f+.64f*random01(key+44));
    bool run=pace>2.14f,shared=canopy>1;
    bool carryCase=talk<0&&!run&&key%7==0;
    bool slim=key%3==0,umbrella=canopy>0;
    float gripSide=shared||key%7==0||random01(key+91)>.409f?1.f:-1.f;
    V grip{};
    talk=max(talk,0.f);
    int outfit=run?6:bits(key+341)%16;
    bool longCoat=outfit==0||outfit==5||outfit==8||outfit==11||outfit==14;
    bool bag=!run&&(outfit==3||(key%7==1&&!longCoat&&outfit!=9));
    V accent=signColor(bits(key+112));
    if(outfit==2||outfit==9)coat=coat*.63f+steel*.37f;
    if(outfit==4||outfit==6)coat=coat*.52f+black*.48f;
    V sleeve=outfit==10||outfit==12||outfit==15?fabric:coat;
    float scale=.902f+.146f*random01(key+10);
    float width=(slim?.791f:.902f)+.247f*random01(key+70);
    float build=.795f+.368f*random01(key+89);
    float stride=run?1.89f+.173f*random01(key+76):clamp(1.319f+.41f*(pace-1.36f)+.164f*(random01(key+76)-.5f),1.12f,1.68f);
    float cycle=traveled/(scale*stride)+random01(key+75);
    float phi=TAU*(cycle-floorf(cycle));
    float idle=.64f*sinf(t*.86f+key%31)+.36f*sinf(t*1.77f+key%19);
    float swingWeight=.022f+.012f*random01(key+59);
    float settle=(key%2?1.f:-1.f)*(.029f+.019f*idle);
    float sway=walk*swingWeight*sinf(phi-.074f)+settle*(1-walk);
    float check=(key%3==1&&key%7!=0&&!umbrella&&!run)?ease((sinf(t*.697f+key%41)+.18f)*1.61f)*(1.f-.56f*walk):0;
    float listen=(key%13==3&&!umbrella&&!run)?ease((sinf(.63f*t+key%39)-.12f)*2):0;
    float breath=.005f*sinf(t*2+key%35);
    float bob=(-.021f*cosf(2*phi-.59f)-.073f*(stride-1.46f)*cosf(phi)*cosf(phi))*walk;
    float lean=(.022f+.048f*random01(key+46))*walk+.017f*idle*(1-walk);
    float laugh=talk*ease((sinf(t*.93f+key%37)-.49f)*2.13f);
    if(run){
        lean=(.104f+.031f*random01(key+46))*walk+.013f*idle*(1-walk);
        bob=walk*(-.039f-.042f*cosf(2*phi-1.92f));
        sway*=.58f;
    }
    breath+=laugh*.018f*sinf(17*t);
    float rotation=walk*cosf(phi+(run?.42f:-.135f));
    V hips={sway,.957f-.016f*walk+bob,.004f*sinf(2*phi)*walk};
    float shoulderLag=walk*sinf(phi-.55f)*.009f;
    V neck=hips+V{-.49f*sway+shoulderLag,.514f+.042f*random01(key+176)+breath-.46f*bob-.014f*check,.016f+lean+.045f*check};
    V chest=neck-Y*.176f-Z*.023f,waist=hips+V{0,.162f,.019f};
    V shoulderAxis=unit(V{1,-.045f*sinf(phi)*walk,-.138f*rotation});
    V spine=unit(cross(shoulderAxis,Y));
    b.frame(pos,f);b.scale=scale;
    fx.panel(pos+Y*.013f,X*.93f,Z*1.23f,{0,0,0},Shade,.73f);
    // The shoulder line slopes towards the deltoids. Continue the coat over the hips.
    float w=width,hem=longCoat?.22f+.144f*random01(key+80):.041f+.064f*random01(key+30);
    // Fit the hem to the same two thighs as the trousers, including the forward knee.
    float turnout=.054f+.136f*random01(key+92);
    Step feet[2]; V joints[2],knees[2];
    for(int i=0;i<2;i++){
        float s=i?-1.f:1.f;
        feet[i]=footfall(cycle+i*.5f,stride,s,walk,turnout,run);
        joints[i]=hips+V{s*.096f*w,.008f+s*.006f*sinf(phi)*walk,s*.043f*rotation};
        knees[i]=solveKnee(joints[i],feet[i].ankle,s);
    }
    float wind=.53f*sinf(1.41f*t+.21f*pos.x+.13f*pos.z)+.27f*sinf(2.17f*t+.14f*pos.z);
    float trail=longCoat?1.f:.24f;
    auto drape=[&](int i,float y){
        V d=circle.p[n][i],leg[2];
        float freeEdge=clamp(-y/hem,0.f,1.f);
        for(int k=0;k<2;k++){
            V h=joints[k],v=knees[k]-h;
            leg[k]=h+v*clamp((h.y-hips.y-y)/max(.1f,-v.y),0.f,1.f);
        }
        // Wrap around both moving thighs, then let the loose edge lag the
        // hips. The knee on the advancing side lifts the front of the coat.
        float phase=phi-.91f*freeEdge;
        float lag=walk*sinf(phase)*trail;
        float pleat=cosf(TAU*i*(nearView?5.f:3.f)/n+.68f*wind+.64f*lag);
        float swing=freeEdge*freeEdge*trail;
        float back=max(0.f,-d.z);
        V p=(leg[0]+leg[1])*.5f;
        p.x+=d.x*(.195f*w+.033f*freeEdge+.014f*pleat*freeEdge)+swing*(.028f*wind+.031f*lag);
        p.z+=d.z*(.151f+.015f*pleat*freeEdge+.5f*abs(leg[0].z-leg[1].z));
        p.z+=swing*(.043f*d.x*walk*cosf(phase)-back*(.059f*walk+.029f*wind));
        p.y=hips.y+y+swing*(.012f*pleat+.021f*d.x*lag+.039f*walk*max(0.f,d.z*d.x*cosf(phi)));
        V top=hips+Y*y+shoulderAxis*(.193f*w*d.x)+spine*(.146f*d.z);
        return p+(top-p)*ease((y+.012f)/.064f);
    };
    int rows=longCoat&&mid?8:3;
    surface(b,n,rows,true,coat,outfit==2||outfit==4?Shell:Cloth,[&](int i,int j){
        return drape(i,j==rows-1?.052f:-hem*(1.f-float(j)/(rows-2)));
    });
    if(!mid)loft(b,coat,Cloth,n,{{hips+Y*.052f,.193f*w,.146f},{waist,.16f*w,.117f*build},
        {neck-Y*.086f,.216f*w,.116f},{neck+Y*.031f,.074f,.079f}},shoulderAxis,spine);
    else{
        float twist=walk*sinf(phi-.56f);
        V tuck=waist+Y*.031f+X*(.012f*twist);
        V fold=waist+Y*.061f-X*(.009f*twist);
        loft(b,coat,outfit==2||outfit==4?Shell:Cloth,n,{{hips+Y*.052f,.193f*w,.146f},
            {waist,.158f*w,.117f*build},{tuck,.169f*w,.128f*build},{fold,.164f*w,.116f*build},
            {chest,.189f*w,.129f*build},{neck-Y*.114f,.205f*w,.115f*build},{neck-Y*.068f,.213f*w,.094f},
            {neck-Y*.038f,.174f*w,.083f},{neck,.084f,.072f},{neck+Y*.02f,.061f,.061f}},shoulderAxis,spine);
    }
    if(mid)loft(b,skin*.79f,Coat,n,{{neck-Y*.011f,.069f,.068f},{neck+Y*.092f,.053f,.06f}});
    float glance=(.47f-.31f*walk)*idle+.037f*rotation;
    float look=sinf(.51f*t+key%67);
    glance+=(key%2?.469f:-.517f)*ease((look-.65f)/.34f);
    float pitch=.027f+.063f*idle+.081f*talk*sinf(t*5.6f+key%21)-.12f*show-.021f*walk*cosf(2*phi-.93f)+.264f*check;
    float roll=.026f*walk*sinf(phi-.4f)+.045f*idle-.10f*listen;
    pitch-=laugh*(.16f+.092f*sinf(t*12));
    roll+=.089f*laugh;
    glance=(glance*(1-check)-.214f*check+(shared?.29f:0))*(1-photo);
    pitch=pitch*(1-photo)-.48f*photo-.137f*sip;
    if(dist2<3600)portrait(b,neck,glance,key,skin,coat,nearView,t,pitch,roll);
    else{
        oval(b,neck+Y*.145f+Z*.03f,{.096f,.143f,.11f},skin,Coat,5);
        oval(b,neck+Y*.202f-Z*.013f,{.106f,.104f,.111f},black,Hair,5);
    }
    if(mid){
        // Fitted yoke follows the shoulder line rather than hanging from the neck.
        V collar=outfit==2?steel*.55f:coat*.44f;
        float rise=outfit==4?.018f:outfit==0?.095f:.056f;
        auto shell=[&](int i,int j){
            V d=circle.p[16][i];
            float a=j*.25f;
            float top=rise-.043f*d.z+.015f*d.x;
            float bottom=-.091f-.019f*d.z;
            if(outfit==2||outfit==4)bottom=-.071f+.016f*d.x;
            if(outfit==1||outfit==8)bottom-=.044f*(1-d.z);
            float x=.213f*(1-a)+a*.099f+.013f*sinf(a*PI);
            float z=.128f*(1-a)+a*.091f;
            float pleat=.009f*cosf(i*2.4f+walk*sinf(phi+1.1f))*(1-a);
            x+=pleat;z+=pleat;
            return neck+shoulderAxis*(d.x*w*x)+spine*(d.z*z-.014f)+Y*(bottom+(top-bottom)*a);
        };
        surface(b,16,5,true,outfit==1?fabric:collar,outfit==3?Shell:Cloth,shell,float(outfit));
        if(nearView&&outfit!=2){
            for(int i:{2,6,10,14}){
                for(int j=0;j<4;j++)b.tube(shell(i,j),shell(i,j+1),.004f,.004f,black,4,Coat,0,false);
            }
        }
        surface(b,16,2,true,black,Coat,[&](int i,int j){
            return j?neck+(shell(i,4)-neck)*.65f:shell(i,4);
        });
        if(outfit==2||outfit==3||outfit==6||outfit==9){
            surface(b,16,2,true,accent,PublicLamp,[&](int i,int j){
                V p=shell(i,4);
                return p+(p-neck)*.018f+Y*(.011f*j);
            },outfit==2?.54f:1.06f);
        }
        V start=drape(0,-hem)+Z*.004f;
        V stop=chest+spine*(.139f*build)+shoulderAxis*.074f;
        V fastener=neck+spine*.149f-shoulderAxis*.049f-Y*.079f;
        b.tube(start,stop,.009f,.008f,black,4,0,0,false);
        b.tube(stop,fastener,.006f,.007f,metal,4,Trim,0,false);
        if(nearView){
            // Recessed shoulder fasteners and a tiny segmented status strip.
            V pin=neck+shoulderAxis*.135f+spine*.127f-Y*.091f;
            if(outfit==1||outfit==3)for(int i=0;i<3;i++){
                V q=pin-Y*(i*.017f);
                b.tube(q,q+shoulderAxis*(.038f-.007f*i),.005f,.005f,accent,4,PublicLamp,.97f,false);
            }
            if(outfit==3||outfit==4){
                for(float s:{-1.f,1.f}){
                    V pocket=hips+V{.17f*s,.063f,.023f};
                    loft(b,black,Shell,8,{{pocket-Y*.095f,.035f,.061f},{pocket-Y*.072f,.06f,.082f},
                        {pocket+Y*.056f,.06f,.081f},{pocket+Y*.084f,.038f,.065f}});
                    b.panel(pocket+X*(s*.061f),Z*.066f,Y*.011f,accent,PublicLamp,.94f);
                }
            }
        }
        if(bag){
            V pack=chest-Z*.179f-Y*.101f;
            loft(b,fabric*.54f,Shell,n,{{pack-Y*.215f,.101f,.055f},{pack-Y*.189f,.154f,.091f},
                {pack+Y*.092f,.157f,.128f},{pack+Y*.17f,.122f,.101f},{pack+Y*.209f,.056f,.058f}});
            oval(b,pack-Z*.084f-Y*.074f,{.129f,.099f,.052f},black,Cloth);
            for(int j=0;j<4;j++)b.panel(pack-Z*.143f+Y*(j*.027f-.059f),X*(.114f-.017f*j),Y*.009f,accent,PublicLamp,1.38f);
            for(float s:{1.f,-1.f}){
                V strap=neck+V{.14f*s,-.031f,-.02f};
                b.tube(strap,pack+Y*.065f,.022f,.021f,black,5);
                b.tube(strap,waist+V{.114f*s,0,.087f},.023f,.016f,black,5);
            }
        }
    }
    if(mid&&outfit>=10){
        if(outfit==10||outfit==14){
            // Soft cowl with a rolled lip and a tucked scarf end.
            loft(b,fabric,Cloth,n,{{neck-Y*.103f,.157f,.147f},{neck-Y*.054f,.189f,.151f},
                {neck-Y*.031f,.149f,.153f},{neck,.158f,.132f},{neck+Y*.034f,.116f,.118f}},shoulderAxis,spine);
            V knot=neck+spine*.139f-shoulderAxis*.073f-Y*.051f;
            loft(b,fabric,Cloth,8,{{knot,.052f,.032f},{knot-Y*.116f,.044f,.023f},
                {knot-Y*.234f+X*(.034f*rotation),.051f,.012f}},shoulderAxis,spine);
        }
        if(outfit==11||outfit==13||outfit==14){
            loft(b,fabric*.41f,Coat,n,{{waist-Y*.027f,.178f*w,.143f*build},
                {waist+Y*.021f,.178f*w,.143f*build}},shoulderAxis,spine);
            b.box(waist+spine*(.146f*build),{.064f,.046f,.023f},steel,Trim);
        }
        if(outfit==12||outfit==13){
            V flap=chest+spine*(.137f*build);
            for(float s:{-1.f,1.f}){
                V pocket=flap+shoulderAxis*(s*.087f)-Y*.041f;
                b.panel(pocket,shoulderAxis*.116f,Y*.108f,fabric*.72f,Cloth);
                b.panel(pocket+spine*.004f+Y*.038f,shoulderAxis*.124f,Y*.028f,fabric,Coat);
                oval(b,pocket+spine*.011f+Y*.028f,{.009f,.009f,.007f},steel,Trim,5);
            }
        }
        if(outfit==11||outfit==15){
            for(float s:{-1.f,1.f}){
                V lapel=neck+shoulderAxis*(.12f*s)-Y*.047f+spine*.079f;
                V point=chest+spine*(.155f*build)-Y*.075f;
                b.quad(lapel,lapel+shoulderAxis*(.045f*s)-Y*.074f+spine*.044f,
                    point,lapel-shoulderAxis*(.043f*s),fabric,Cloth);
            }
        }
    }
    if(dist2<2010&&outfit>=6&&outfit<10){
        // Running harness, quilted flight vest, piped raincoat, and
        // a cross-body medical satchel with its own instrument strip.
        if(outfit==7){
            for(int j=0;j<5;j++){
                V p=hips+(chest-hips)*(.22f*j+.21f);
                float r=w*(.196f+.018f*cosf(1.27f*j));
                loft(b,j==4?fabric:coat,Shell,n,{{p-Y*.048f,r*.89f,.121f},
                    {p,r,.159f},{p+Y*.047f,r*.92f,.132f}},shoulderAxis,spine);
            }
        }else if(outfit==9){
            V pouch=waist-X*.131f+Z*.116f;
            b.tube(neck+X*.11f+Z*.088f,pouch,.024f,.032f,black,6,Cloth);
            oval(b,pouch,{.128f,.091f,.071f},fabric,Shell,10);
            b.panel(pouch+Z*.071f,X*.133f,Y*.028f,accent,PublicLamp,1.68f);
        }else if(outfit==8){
            surface(b,n,2,true,accent,PublicLamp,[&](int i,int j){
                return drape(i,-hem+.021f*j)+circle.p[n][i]*.004f;
            },.86f);
        }else{
            for(float s:{-1.f,1.f}){
                V a=neck+shoulderAxis*(s*.145f)-Y*.061f;
                for(float face:{-1.f,1.f}){
                    V from=a+Z*(face*.127f),to=waist+Z*(face*.139f)+X*(s*.03f);
                    b.tube(from,to,.019f,.012f,accent,5,PublicLamp,1.21f,false);
                }
                V ear=neck+V{s*.103f,.125f,.028f};
                oval(b,ear,{.031f,.061f,.057f},metal,Shell,9);
                oval(b,ear+X*(s*.024f),{.009f,.041f,.034f},accent,PublicLamp,7,1.58f);
            }
        }
    }
    // Retain each shoe's velocity through the shutter interval, including zero at stance.
    size_t shoeStart[2]{},shoeEnd[2]{};
    float shoeVelocity[2]{};
    for(float s:{1.f,-1.f}){
        int side=s<0?1:0;
        float phase=cycle+side*.5f;
        Step step=feet[side];
        V foot=step.ankle,hip=joints[side],knee=knees[side];
        V thigh=hip-knee,shin=knee-foot;
        if(!mid){
            loft(b,pants,Cloth,n,{{foot,.056f,.068f},{knee,.075f,.081f},{hip,.103f*w,.11f}});
        }else if(run){
            // Orient each trouser leg around its bone. Horizontal slices
            // collapse to a sliver when the runner folds the calf back.
            loft(b,pants,Cloth,n,{{foot,.053f,.059f},{foot+shin*.19f,.062f,.068f},
                {knee-shin*.36f,.079f,.086f},{knee,.076f,.08f},{knee+shin*.11f,.052f,.054f}},
                X,unit(cross(X,shin)));
            loft(b,pants,Cloth,n,{{knee-thigh*.096f,.058f,.062f},{knee,.079f,.084f},
                {knee+thigh*.58f,.096f*w,.108f},{hip,.078f*w,.08f},{hip+Y*.022f,.05f,.05f}},
                X,unit(cross(X,thigh)));
        }else loft(b,pants,Cloth,n,{{foot,.049f,.061f},{foot+shin*.13f,.064f,.068f},
            {foot+shin*.21f,.058f,.067f},{foot+shin*.64f-Z*.013f,.073f,.081f},
            {knee-shin*.11f,.066f,.069f},{knee,.073f,.081f},{knee+thigh*.089f,.07f,.075f},
            {knee+thigh*.58f,.087f*w,.102f},{hip,.078f*w,.08f},{hip+Y*.022f,.05f,.05f}});
        if(mid&&(outfit==2||outfit==3||outfit==4)){
            V normal=unit(cross(X,shin));
            V joint=knee+unit(normal+unit(cross(X,thigh)))*.063f;
            oval(b,joint,{.064f,.098f,.043f},metal*.51f,Shell);
            // A fitted gaiter and piping share the same tapered cross section.
            loft(b,black,Shell,10,{{foot,.061f,.066f},{foot+shin*.19f,.064f,.072f},
                {foot+shin*.34f,.071f,.074f},{foot+shin*.56f,.079f,.086f},
                {foot+shin*.63f,.08f,.091f},{foot+shin*.67f,.077f,.086f}},X,normal);
            loft(b,accent,PublicLamp,10,{{foot+shin*.57f,.081f,.089f},
                {foot+shin*.593f,.082f,.091f}},X,normal,.42f);
            if(nearView&&outfit==2){
                V outer=X*(s*.065f);
                b.tube(foot+outer+shin*.23f,foot+outer*1.21f+shin*.536f,.012f,.018f,metal,5,Trim);
            }
        }
        shoeStart[side]=b.a.size();
        V shoe=foot-step.up*.074f,toe=step.toe;
        if(mid){
            Step next=footfall(phase+.006f,stride,s,walk,turnout,run);
            shoeVelocity[side]=pace*walk*(1.f+(next.ankle.z-foot.z)/(.006f*stride));
        }else shoeVelocity[side]=pace*walk;
        V sole=run?white*.79f:key%6?black*.31f:steel;
        if(!mid){
            loft(b,black,Cloth,n,{{shoe+toe*.055f,.062f,.149f},{foot+step.up*.027f,.053f,.077f}},X,toe);
        }else{
            loft(b,sole,Coat,n,{{shoe+toe*.051f,.052f,.137f},{shoe+toe*.057f+step.up*.011f,.061f,.148f},
                {shoe+toe*.057f+step.up*.024f,.062f,.15f}},X,toe);
            loft(b,black*.57f,Cloth,n,{{shoe+toe*.054f+step.up*.023f,.062f,.147f},
                {shoe+toe*.053f+step.up*.049f,.059f,.138f},{shoe+toe*.031f+step.up*.068f,.057f,.111f},
                {foot+step.up*.02f,.054f,.082f},{foot+step.up*.048f,.053f,.063f}},X,toe);
        }
        shoeEnd[side]=b.a.size();
        if(mid){
            V contact=b.world(shoe+toe*.045f);contact.y=pos.y+.009f;
            fx.panel(contact,b.right*.237f,f*.462f,{0,0,0},Shade,.86f-.76f*step.air);
        }
        float swing=s*walk*cosf(phi-.117f)+.078f*idle*(1-walk);
        V shoulder=neck+shoulderAxis*(s*.183f*w)-Y*.102f-Z*.024f;
        float amplitude=(.212f+.132f*random01(key+74))*clamp(.74f*pace,.64f,1.22f);
        if(carryCase&&s<0)amplitude*=.46f;
        float angle=-.168f-amplitude*swing-.036f*walk*sinf(2.f*phi);
        V elbow=shoulder+V{s*.042f,-.307f*cosf(angle),.307f*sinf(angle)};
        float elbowAngle=.203f+random01(key+78)*.221f-s*amplitude*walk*cosf(phi-.362f)+.072f*walk;
        V hand=elbow+V{-.021f*s,-.255f*cosf(elbowAngle),.255f*sinf(elbowAngle)};
        bool holding=umbrella&&s==gripSide;
        if(run){
            float drive=(.59f+.12f*random01(key+59))*s*rotation;
            float back=-.143f-.237f*walk-drive;
            float bend=.28f+1.227f*walk-1.19f*drive-.088f*s*walk*sinf(phi+.42f);
            elbow=shoulder+V{.046f*s,-.298f*cosf(back),.298f*sinf(back)};
            hand=elbow+V{-s*(.022f+.062f*walk-.046f*drive),-.254f*cosf(bend),.254f*sinf(bend)};
        }else if(holding){
            float high=random01(key+80);
            elbow=shoulder+V{.059f*s,-.263f+.042f*high,.079f+.044f*high};
            hand=neck+V{s*(shared?.278f:.146f+.085f*random01(key+23)),
                -.279f+.189f*high+.021f*idle,.254f+.083f*random01(key+45)};
        }else if(s<0&&check>0){
            V target=shoulder+V{-.046f,-.243f,.156f};
            elbow=elbow*(1-check)+target*check;
            hand=hand*(1-check)+(target+V{.125f,.142f,.187f})*check;
        }else if(s>0&&listen>0){
            V target=shoulder+V{.079f,-.148f,.218f};
            elbow=elbow*(1-listen)+target*listen;
            hand=hand*(1-listen)+(neck+V{.135f,.077f,.09f})*listen;
        }
        if(!holding&&(show>0||talk>0)){
            float beat=s*sinf(t*5.6f+key%21);
            float amount=max(show,talk*(s>0?1.f:.31f));
            V target=shoulder+V{.036f*s,-.271f,.102f};
            V palm=target+V{s*.083f*beat,.063f+.096f*beat,.228f};
            elbow=elbow*(1-amount)+target*amount;
            hand=hand*(1-amount)+palm*amount;
        }
        if(cheer>0){
            float lift=.119f+.034f*sinf(t*5+key%9);
            elbow=elbow*(1-cheer)+(shoulder+V{.14f*s,lift,.151f})*cheer;
            hand=hand*(1-cheer)+(neck+V{.21f*s,lift+.246f,.194f})*cheer;
        }
        if(photo>0){
            elbow=elbow*(1-photo)+(shoulder+V{.024f*s,.023f,.286f})*photo;
            hand=hand*(1-photo)+(neck+V{s*.103f,.145f,.342f})*photo;
        }
        if(s>0&&sip>0){
            elbow=shoulder+V{.082f,-.228f+.118f*sip,.192f};
            hand=neck+V{.174f-.102f*sip,-.248f+.268f*sip,.373f-.163f*sip};
        }
        V upper=shoulder-elbow,arm=hand-elbow;
        if(!mid){
            loft(b,coat,Cloth,n,{{shoulder+Y*.044f,.069f,.071f},{elbow,.071f,.072f},{hand,.039f,.052f}});
            if(holding)grip=hand;
            continue;
        }
        loft(b,sleeve,Cloth,n,{{shoulder+Y*.081f,.014f,.028f},{shoulder+Y*.059f,.065f,.072f},
            {shoulder,.079f,.088f},{elbow+upper*.56f,.074f,.081f},{elbow+upper*.13f,.066f,.071f},
            {elbow-Y*.007f,.064f,.076f},{elbow-Y*.046f,.031f,.037f}},X,run?unit(cross(X,upper)):Z);
        V axis=unit(cross(X,arm));
        V upperDir=unit(upper),foreDir=unit(arm);
        float compression=.009f*(1+upperDir.x*foreDir.x+upperDir.y*foreDir.y+upperDir.z*foreDir.z);
        loft(b,sleeve,Cloth,n,{{elbow-arm*.11f,.056f,.061f},{elbow+arm*.074f,.067f,.073f},
            {elbow+arm*.21f,.058f,.063f},{elbow+arm*.29f,.065f+compression,.068f+compression},
            {elbow+arm*.38f,.061f,.066f},{elbow+arm*.47f,.064f,.069f},
            {elbow+arm*.83f,.054f,.056f},{hand,.045f,.049f},{hand+arm*.02f,.032f,.037f}},X,axis);
        V palm=hand+arm*(run?.124f:.168f);
        if(holding){
            palm=hand+unit(arm)*.026f;
            grip=palm+V{-.012f*s,0,.014f};
            for(int j=0;j<4;j++){
                V knuckle=grip+Y*(j*.017f-.027f);
                b.tube(knuckle+X*(s*.031f),knuckle-X*(s*.022f)+Z*.019f,.011f,.009f,key%3==2?black:skin,4,Coat);
            }
        }
        oval(b,palm,{.032f,.055f,.039f},key%3==2?black:skin,Coat,mid?7:5);
        if(s>0&&sip>0){
            V cup=palm-X*.055f;
            V up=unit(Y-Z*(.67f*sip));
            b.tube(cup-up*.082f,cup+up*.074f,.043f,.069f,rgb(0xd85723),10,Paint);
            b.tube(cup+up*.071f,cup+up*.088f,.073f,.072f,white,10,Trim);
            b.tube(cup,cup+up*.014f,.061f,.064f,amber,10,Light,1.4f,false);
        }
        if(s<0&&photo>0){
            V phone=palm+X*.095f;
            V up=unit(Y-Z*(.59f*photo));
            b.panel(phone,X*.192f,up*.113f,black,Trim);
            b.panel(phone-Z*.005f,X*.183f,up*.096f,cyan,Light,.78f);
            b.panel(phone-Z*.009f,X*.154f,up*.073f,accent,Light,.41f);
        }
        if(nearView){
            if(s<0&&key%3==1&&key%7!=0&&!umbrella&&!run){
                V screen=palm+V{.035f,.045f*check,.004f};
                V phoneAxis=unit(Y*(.19f+.75f*check)-Z*(.91f-.44f*check));
                b.panel(screen,X*.078f,phoneAxis*.145f,black,Trim);
                b.panel(screen-Z*.003f,X*.069f,phoneAxis*.126f,cyan,Light,.025f+.68f*check);
            }
            if(!holding&&!run&&walk>.1f&&key%3!=2)for(int j=0;j<4;j++){
                V finger=palm+V{-.008f*s,-.036f,(j-1.5f)*.014f};
                b.tube(finger,finger+V{-.01f*s,-.035f+.004f*abs(j-1),.007f},.009f,.006f,skin,4,Coat);
            }
            loft(b,black,Coat,8,{{hand-arm*.137f,.056f,.061f},{hand,.048f,.051f}},X,axis);
            oval(b,palm-X*(s*.024f)+Z*.022f,{.021f,.036f,.021f},key%3==2?black:skin,Coat,6);
            if(outfit==3||outfit==2||outfit==5){
                loft(b,black,Shell,10,{{elbow+arm*.38f,.064f,.067f},{elbow+arm*.46f,.077f,.078f},
                    {hand-arm*.136f,.062f,.064f},{hand-arm*.115f,.058f,.062f}},X,axis);
                V cuff=hand-arm*.34f+X*(.063f*s);
                oval(b,cuff,{.012f,.038f,.031f},metal,Trim,7);
                oval(b,cuff+X*(s*.011f),{.005f,.028f,.018f},accent,PublicLamp,7,1.38f);
            }
            if(outfit==2||outfit==4){
                // Flexible overlapping plates flex with the upper sleeve.
                V sideAxis=unit(cross(X,upper));
                for(int j=0;j<3;j++){
                    V p=shoulder+X*(s*.046f)-upper*(.102f*j);
                    loft(b,j==1?black:coat*.56f,Shell,8,{{p-upper*.138f,.057f,.092f},
                        {p-upper*.098f,.064f,.095f},{p+upper*.054f,.046f,.088f},
                        {p+upper*.098f,.031f,.069f}},X,sideAxis);
                }
                V mark=shoulder+X*(s*.109f)-upper*.176f;
                b.panel(mark,sideAxis*.078f,upper*.044f,accent,PublicLamp,1.23f);
            }
            if(outfit==4||outfit==0){
                V a=elbow+upper*(outfit==4?.61f:.72f)+X*(s*.076f);
                V c=elbow+upper*.16f+X*(s*.063f);
                b.tube(a,c,.008f,.006f,accent,4,PublicLamp,1.12f,false);
            }
        }
        if(carryCase&&s<0){
            V p=palm-Y*.214f-Z*(.054f*walk*cosf(phi-.73f));
            for(float end:{-1.f,1.f})b.tube(palm,p+V{0,.086f,.097f*end},.008f,.012f,black,4);
            loft(b,fabric,Cloth,8,{{p-Y*.122f,.077f,.151f},{p-Y*.081f,.092f,.179f},
                {p+Y*.094f,.08f,.166f},{p+Y*.115f,.036f,.136f}});
        }
    }
    if(umbrella){
        V peak=neck+V{shared?.343f:gripSide*(.036f+.102f*random01(key+77))+.036f*idle,
                         shared?.83f:.598f+.107f*random01(key+46),.111f+.061f*idle};
        V axis=unit(peak-grip);
        b.tube(grip-axis*.139f,peak+axis*.034f,.013f,.009f,steel,6);
        b.tube(grip-axis*.118f,grip+axis*.079f,.021f,.017f,black,7,Trim);
        b.tube(grip-axis*.129f,grip-axis*.108f,.023f,.023f,accent,6,PublicLamp,1.2f);
        float radius=shared?.918f:.484f+random01(key+21)*.11f;
        constexpr float drop=.248f;
        V tint=key%3?fabric*.61f:signColor(key)*.36f;
        int steps=mid?24:8;
        surface(b,steps,5,true,tint,Cloth,[&](int i,int j){
            float r=.01f+.2475f*j;
            V d=circle.p[steps][i];
            float sag=(i%3!=0&&mid)?.025f:0.f;
            return peak+d*(r*(radius-sag))+Y*(r*(d.x*.059f+d.z*.058f)-r*r*(drop+sag));
        });
        if(mid&&(shared||key%5==2))for(int i=0;i<steps;i++){
            auto rim=[&](int k){
                V d=circle.p[steps][k%steps];
                float sag=k%3!=0?.025f:0.f;
                return peak+d*(radius-sag)+Y*(d.x*.059f+d.z*.058f-drop-sag);
            };
            b.tube(rim(i),rim(i+1),.008f,.008f,accent,4,PublicLamp,1.7f,false);
        }
        if(nearView)for(int i=0;i<8;i++){
            V d=circle.p[8][i];
            V tip=peak+d*radius+Y*(d.x*.059f+d.z*.058f-drop);
            V rib=peak+(tip-peak)*.5f+Y*.063f;
            b.tube(tip,rib,.003f,.004f,steel,3,0,0,false);
            b.tube(rib,peak,.004f,.004f,metal,3,0,0,false);
        }
    }
    if(show>0&&key%2==0){
        for(int i=0;i<3;i++){
            float a=fmodf((t*5.6f+key%21)/TAU+i/3.f,1.f);
            float h=4*a*(1-a);
            V p={.244f*cosf(TAU*a),neck.y-.235f+h*.858f*show,.401f};
            oval(b,p,{.052f,.052f,.052f},signColor(i+1),Light,8,3.6f);
            fx.panel(b.world(p),X*.71f,Y*.71f,signColor(i+1),Halo,.56f);
        }
    }else if(show>0){
        // Two silk streamers follow the performer's hands with increasing lag.
        for(float side:{-1.f,1.f}){
            auto ribbon=[&](float u,float width){
                float phase=t*5.6f+key%21-4.1f*u;
                float wave=phase*side;
                V point={side*(.225f+.46f*u*cosf(wave)),neck.y-.32f+.17f*side*cosf(phase)+
                    u*(.48f+.64f*sinf(wave)),.387f+.31f*u+.076f*sinf(phase)};
                return b.world(point+V{cosf(wave),sinf(wave),0}*width);
            };
            for(int i=0;i<22;i++){
                float a=i/22.f,v=(i+1)/22.f;
                fx.quad(ribbon(a,-.041f),ribbon(a,.041f),ribbon(v,.041f),ribbon(v,-.041f),
                        side<0?cyan:amber,19,show*(.95f-.78f*a));
            }
        }
    }
    b.motion(first,f*(pace*walk));
    for(int side=0;side<2;side++)for(size_t i=shoeStart[side];i<shoeEnd[side];i++){
        b.a[i].vx=f.x*shoeVelocity[side];b.a[i].vz=f.z*shoeVelocity[side];
    }
    b.scale=1;b.frame();
}
// Integrate the same smooth velocity ramp used to blend the standing pose.
float rampDistance(float t,float duration){
    float u=clamp(t/duration,0.f,1.f);
    return max(0.f,t-duration)+duration*u*u*u*(1-.5f*u);
}
// Keep walking paths inside the clear pavement. Bend around planters, signal
// masts, utility cabinets and bridge piers before reaching their footprints.
float clearance(float along,float obstacle,float radius){
    return 1-ease((abs(along-obstacle)-radius)*.48f);
}
// The ticket hall is diagonal: its rear corner reaches closer to the kerb
// than its entrance. Reserve its footprint even during crowd separation.
float stationVerge(V p){
    return p.z<0&&p.z>-13.f?clearance(p.x,18.17f,2.41f):0.f;
}
const V plazaBed={13.86f,0,-12.74f};
const V clockBed={-12.32f,0,-11.92f};
float plazaLimit(float x){
    return -plazaBed.z+1.48f-2.81f*clearance(x,plazaBed.x,.55f);
}
V pavement(V p,bool vertical){
    float x=abs(p.x),z=abs(p.z);
    if(vertical && z>9.55f && x<11.7f){
        float width=9.82f;
        float trees=max(clearance(z,18.3f,.53f),clearance(z,31.7f,.59f));
        if(p.z>0)x+=trees*(min(x,width)-x);
        float pier=p.z>0?max(clearance(z,59,1.36f),clearance(z,124,1.36f)):0;
        float verge=8.84f+1.57f*pier;
        x+=ease((z-9.55f)/.99f)*max(0.f,verge-x);
    }
    if(!vertical && x>12){
        if(p.z<0)z=min(z,plazaLimit(x));
        z-=stationVerge(p)*max(0.f,.61f*(z-7.92f));
        float planter=p.z>0?max(clearance(x,16.41f,.47f),clearance(x,39.81f,.45f)):clearance(x,23.61f,.55f);
        float cabinet=p.z>0?clearance(x,22.41f+19*clamp(roundf((x-22.41f)/19),0.f,4.f),.58f):0;
        z=max(z,8.28f+1.88f*planter);
        z=max(z,8.28f+1.31f*cabinet);
    }
    return {copysignf(x,p.x),0,copysignf(z,p.z)};
}
// Deck, controls and rider share the same suspended frame. Only the
// contact shadow and the light reflected on the road stay at ground level.
void hoverRide(Batch& b,Batch& fx,V pos,V f,unsigned key,float t,V velocity,bool seated){
    size_t first=b.a.size();
    V paint=key%3==0?rgb(0xfe632c):key%3==1?rgb(0x1a7683):rgb(0xe3e1d5);
    V light=key%2?cyan:mint;
    float speed=sqrtf(velocity.x*velocity.x+velocity.z*velocity.z);
    float lift=(seated?.295f:.157f)+.017f*sinf(3.73f*t+key%29);
    V origin=pos+Y*lift;
    b.frame(origin,f);fx.frame(pos,f);
    fx.panel(Y*.017f,X*(seated?1.68f:.84f),Z*(seated?3.51f:1.62f),black,Shade,.89f);
    V bar=seated?V{0,.683f,.467f}:V{0,1.049f,.308f};
    float span=seated?.334f:.226f;
    b.tube(bar-X*span,bar+X*span,.021f,.021f,black,8);
    if(seated){
        loft(b,paint,Paint,18,{{{0,.436f,-1.32f},.042f,.035f},{{0,.367f,-1.02f},.205f,.124f},
            {{0,.212f,-.43f},.253f,.211f},{{0,.177f,.12f},.197f,.186f},
            {{0,.287f,.56f},.302f,.285f},{{0,.256f,1.09f},.236f,.136f},
            {{0,.241f,1.34f},.031f,.023f}},X,Y);
        oval(b,{0,.429f,-.296f},{.208f,.074f,.436f},black,Upholstery,16);
        oval(b,{0,.441f,.269f},{.218f,.157f,.31f},paint,Paint,14);
        oval(b,{0,.517f,.748f},{.223f,.192f,.272f},black,Glass,14);
        for(float s:{-1.f,1.f}){
            b.tube(bar+X*(s*.22f),{s*.15f,.364f,.771f},.032f,.056f,steel,8);
            b.tube({s*.234f,.19f,-.548f},{s*.266f,.193f,.647f},.048f,.034f,metal,8);
            b.panel({s*.249f,.298f,-.756f},Z*.416f+Y*(-.108f),Y*.061f,light,Strip,.56f);
            oval(b,{s*.138f,.317f,1.166f},{.106f,.036f,.077f},white,Light,10,5.8f);
            oval(b,{s*.105f,.448f,-1.154f},{.083f,.035f,.074f},red,Light,10,speed<.5f?5.6f:2.17f);
        }
        fx.panel({0,lift+.31f,1.26f},X*1.75f+Z*.41f,Y*.73f,white,Halo,1.11f);
        fx.panel({0,.028f,2.62f},X*2.46f,Z*4.81f,white,Halo,.37f);
    }else{
        loft(b,paint,Paint,12,{{{0,.041f,-.557f},.041f,.024f},{{0,.019f,-.39f},.143f,.058f},
            {{0,.022f,.419f},.132f,.061f},{{0,.098f,.533f},.056f,.027f}},X,Y);
        b.tube({0,.042f,.436f},bar,.041f,.029f,metal,8);
        b.tube({0,.168f,.43f},{0,.853f,.346f},.019f,.014f,light,6,Light,1.83f);
        oval(b,bar+Z*.041f,{.069f,.045f,.032f},white,Light,8,3.41f);
        b.box({0,.062f,-.512f},{.143f,.032f,.036f},red,Light,2.73f);
    }
    for(float s:{-1.f,1.f}){
        float z=s*(seated?.861f:.367f),r=seated?.296f:.114f;
        V motor=Z*z;
        if(seated){
            oval(b,motor+Y*.124f,{.332f,.212f,.381f},black,Trim,12);
            b.tube(motor-Y*.081f,motor+Y*.073f,r,r*1.13f,paint,14,Paint);
        }
        b.tube(motor-Y*(.41f*r),motor-Y*(.255f*r),r*.86f,r,light,14,Light,3.7f);
        fx.panel({0,.034f,z},X*(r*5),Z*(r*6),light,Halo,.93f);
    }
    V jacket=key%2?rgb(0x213950):rgb(0x753545);
    float lean=seated?.21f+.12f*ease(speed/10.f):.092f;
    V hips=seated?V{0,.559f,-.163f}:V{0,.979f,-.098f};
    V neck=hips+V{.013f*sinf(1.6f*t),seated?.437f:.519f,lean};
    loft(b,jacket,Cloth,14,{{hips-Y*.084f,.159f,.131f},{hips,.196f,.154f},
        {hips+(neck-hips)*.41f,.172f,.142f},{neck-Y*.117f,.218f,.154f},{neck,.106f,.089f}});
    for(float s:{-1.f,1.f}){
        V shoulder=neck+V{s*.184f,-.077f,0};
        V grip=bar+X*(s*span);
        V elbow=(shoulder+grip)*.5f+V{s*.063f,-.106f,-.061f};
        b.tube(shoulder,elbow,.082f,.062f,jacket,9,Coat);
        b.tube(elbow,grip,.069f,.043f,jacket,9,Coat);
        oval(b,grip,{.057f,.055f,.067f},black,Trim,8);
        V foot=seated?V{s*.261f,.134f,-.198f}:V{s*.062f,.139f,.179f*s-.055f};
        V knee=seated?V{s*.246f,.391f,.176f}:V{s*.107f,.56f,.117f+.078f*s};
        b.tube(hips+X*(s*.092f),knee,.116f,.084f,black,9,Coat);
        b.tube(knee,foot,.086f,.056f,black,9,Coat);
        oval(b,foot+Z*.052f,{.073f,.063f,.142f},metal,Trim,9);
        b.tube(shoulder,shoulder+Z*.085f,.021f,.015f,light,6,PublicLamp,1.74f);
    }
    b.tube(neck-Y*.036f,neck+Y*.125f,.079f,.073f,black,9);
    oval(b,neck+Y*.161f,{.143f,.159f,.162f},paint,Paint,16);
    oval(b,neck+V{0,.15f,.084f},{.134f,.084f,.124f},black,Glass,16);
    b.motion(first,velocity);
    b.frame();fx.frame();
}
void courier(Batch& b,Batch& fx,V pos,V f,unsigned key,float travel,V velocity){
    size_t first=b.a.size();
    V ceramic=key%3==0?rgb(0xfac44c):key%3==1?rgb(0xece6cf):rgb(0xe86d47);
    V accent=key%2?mint:cyan;
    b.frame(pos,f);
    fx.panel(pos+Y*.012f,X*1.47f,Z*1.47f,black,Shade,.94f);
    loft(b,black,Trim,14,{{Y*.092f,.174f,.271f},{Y*.14f,.262f,.389f},{Y*.32f,.296f,.401f}});
    loft(b,ceramic,Paint,16,{{Y*.235f,.24f,.356f},{Y*.277f,.309f,.423f},
         {Y*.523f,.321f,.435f},{Y*.579f,.303f,.414f},{Y*.59f,.27f,.387f}});
    loft(b,black,Trim,16,{{Y*.58f,.31f,.413f},{Y*.615f,.313f,.427f},{Y*.625f,.265f,.379f}});
    loft(b,ceramic,Paint,16,{{Y*.618f,.307f,.42f},{Y*.657f,.281f,.379f},{Y*.68f,.174f,.235f},{Y*.681f,.001f,.001f}});
    oval(b,{0,.46f,.382f},{.207f,.102f,.069f},black,Glass,12);
    for(float s:{-1.f,1.f}){
        oval(b,{s*.077f,.472f,.447f},{.024f,.044f,.012f},accent,Light,8,2.34f);
        b.panel({s*.31f,.416f,0},Z*(s*.291f),Y*.113f,black,Display,45);
        b.box({s*.125f,.329f,-.399f},{.084f,.041f,.024f},red,Light,1.68f);
        for(int i=-1;i<=1;i++){
            V hub={s*.245f,.126f,.26f*i};
            b.tube(hub-X*(s*.042f),hub+X*(s*.072f),.126f,.126f,black,12);
            V rim=hub+X*(s*.075f);
            b.tube(rim,rim+X*(s*.011f),.083f,.084f,steel,10,Trim);
            float spin=travel/.126f;
            b.panel(rim+X*(s*.013f),Y*(.12f*cosf(spin))+Z*(.12f*sinf(spin)),
                    Z*(.026f*cosf(spin))-Y*(.026f*sinf(spin)),accent,Light,.71f);
        }
    }
    V mast={0,.86f,-.221f};
    b.tube(mast-Y*.215f,mast,.019f,.018f,black,6);
    oval(b,mast,{.096f,.061f,.078f},black,Trim,10);
    b.tube(mast,mast+Y*.021f,.099f,.096f,accent,10,Light,1.28f);
    b.motion(first,velocity);
    b.frame();
}
// Gather nearby walkers before posing them. Passing shoulders, stationary
// queues and oncoming walkers all need room, even where their routes meet.
struct RoadUser{V p,velocity;};
static vector<RoadUser> roadUsers;
struct Pedestrian{
    V p,f;
    unsigned key;
    float travel,walk,pace,talk,show,canopy;
    float crossing=0,photo=0,cheer=0;
    int plaza=0;
    float lane=0;
};
static vector<Pedestrian> pedestrians;
static vector<RoadUser> footTraffic;
static vector<V> waitingObstacles;
static vector<RoadUser> boarders;
void walker(V p,V f,unsigned key,float t,float travel,float walk,float pace,
            float talk=-1,float show=0,float canopy=-1,float crossing=0,float photo=0,float cheer=0,
            int plaza=0,float lane=0){
    // Resolve once so both the crowd clearance and the pose use the same canopy.
    if(rainfall(t)<=0.f)canopy=-2;
    else if(canopy==-1&&pace<=2.14f&&talk<0&&random01(key+9)<.271f)canopy=1;
    // Start steering just outside the picture so new arrivals are already
    // moving with the flow when they enter a rider's braking corridor.
    if(inWalkView(p,7.f))
        pedestrians.push_back({p,f,key,travel,walk,pace,talk,show,canopy,crossing,photo,cheer,plaza,lane});
    else footTraffic.push_back({p,f*(pace*walk)});
}
// Walkers remember their velocity and accumulated step distance. Look ahead
// before contact, then constrain the small residual separation error.
struct Track{
    unsigned key;
    V p,velocity,f,goal;
    float travel,walk,pace;
    float canopy;
    int plaza;
    float lane;
    bool matched=false;
};
static vector<Track> tracks;
float dotXZ(V a,V b){return a.x*b.x+a.z*b.z;}
float lengthXZ(V v){return sqrtf(dotXZ(v,v));}
float clockClearance(V p){return p.x<0&&p.z<0?lengthXZ(p-clockBed):1000.f;}
V limitXZ(V v,float maximum){
    v.y=0;
    return v*min(1.f,maximum/max(.0001f,lengthXZ(v)));
}
// Through routes cut diagonally across the plaza. Signed distance is zero
// halfway round the bend. The two straight legs are tangent to the arc.
struct PlazaPath{
    int side,edge;
    static constexpr float radius=6.24f,halfArc=radius*PI*.25f;
    float curb() const{return edge>0?10.09f:9.47f;}
    float alongX(float x) const{return x-9.58f-radius+halfArc;}
    float stationApproach(float x) const{
        return edge<0?clearance(x,20.5f,4.5f):0.f;
    }
    float twoWay(float x,float z) const{
        if(edge<0)return clearance(x,21.55f,6.2f);
        if(z>40)return clearance(z,59,2.41f);
        return max(clearance(x,19.f,4.85f),clearance(x,40.f,2.6f));
    }
    V normal(float distance) const{
        float a=clamp(distance/radius+PI*.25f,0.f,PI*.5f);
        return {side*cosf(a),0,edge*sinf(a)};
    }
    V point(float distance,float lane=0,float direction=0) const{
        if(direction&&edge<0&&distance>0){
            float x=distance-alongX(0);
            lane+=(direction-lane)*stationApproach(x);
        }
        V center={side*(9.58f+radius+max(0.f,distance-halfArc)),0,
                  edge*(curb()+radius+max(0.f,-distance-halfArc))};
        // Fan the two walking lanes around the street side of the clock bed.
        if(side<0&&edge<0&&abs(distance)<halfArc){
            float bend=1-ease((abs(distance+.2f)-.8f)/3.4f);
            lane-=bend*(.86f+.36f*lane);
        }
        V straight=center-normal(distance)*(radius-lane);
        V p=straight;
        float lateral=distance>0?curb():9.58f;
        if(lateral+lane<7.67f)return straight;
        // Keep separate paths through narrow sections rather than clamping
        // every lane onto one line in front of a tree, pier or doorway.
        if(distance<0&&edge>0){
            float x=abs(p.x);
            float planter=max(clearance(p.z,18.3f,1.f),clearance(p.z,31.7f,1.f));
            x+=planter*(8.98f+.51f*lane-x);
            x+=clearance(p.z,59,2.1f)*(10.83f+.5f*clamp(lane,-1.f,1.f)-x);
            p.x=side*x;
        }else if(distance>0){
            float x=abs(p.x),z=abs(p.z);
            if(edge>0){
                float planter=max(clearance(x,16.41f,.91f),clearance(x,39.81f,.93f));
                z+=planter*(10.68f+.53f*clamp(lane,-1.f,1.f)-z);
                float cabinet=22.41f+19*clamp(roundf((x-22.41f)/19),0.f,4.f);
                z+=clearance(x,cabinet,.72f)*(10.36f+.57f*lane-z);
            }else{
                // Beyond the kiosks the planter has an open apron behind
                // it. Use its full width rather than squeezing into one lane.
                float file=clamp(lane,-1.f,1.f);
                float apron=ease((x-19.56f)/3.14f)*(1-ease((x-25.25f)/4.67f));
                z+=clearance(x,18.91f,.97f)*(8.55f+.46f*file-z);
                z+=apron*(11.88f+lane-z);
            }
            p.z=edge*z;
        }
        return straight+(p-straight)*ease((lateral+lane-7.67f)/.39f);
    }
    float progress(V p) const{
        float x=9.58f+radius-side*p.x,z=curb()+radius-edge*p.z;
        if(x<=0)return halfArc-x;
        if(z<=0)return z-halfArc;
        return radius*(atan2f(z,x)-PI*.25f);
    }
};
float yieldSpeed(V pos,V heading,float speed,const RoadUser& other,float gap){
    V delta=other.p-pos;
    float ahead=dotXZ(delta,heading);
    if(ahead<0||ahead>gap+speed*1.8f)return speed;
    V closing=heading*speed-other.velocity;
    float time=clamp(dotXZ(delta,closing)/max(.01f,dotXZ(closing,closing)),0.f,1.8f);
    if(lengthXZ(delta-closing*time)>=gap)return speed;
    float clearance=ahead-gap-.24f;
    if(clearance<=0.f)return 0;
    return min(speed,sqrtf(2.f*2.18f*clearance));
}
// Test the lane as well as the diagonal path into it. Keep a clear buffer
// around oncoming traffic, planters, poles and the shop frontage.
bool clearSidewalk(V p,float radius){
    float x=abs(p.x),z=abs(p.z);
    if(min(x,z)<7.67f+radius||clockClearance(p)<.79f+radius)return false;
    float frontage=p.z<0&&x>20.8f&&x<31.5f?14.61f:11.85f;
    if(x>14.32f&&z>frontage-radius)return false;
    if(z>14.32f&&x>11.86f-radius)return false;
    if(x<=14.32f&&z<=14.32f&&x+z>27.94f-radius*1.42f)return false;
    if(p.z<0&&z>plazaLimit(x)&&x>11.55f&&x<16.3f)return false;
    if(p.z<0&&x>14&&x<25&&z>9.06f+max(1.43f*(x-18.9f),-.64f*(x-18.9f)))return false;
    if(x>12&&z<12){
        float tree=p.z>0?min(abs(x-16.41f),abs(x-39.81f)):abs(x-23.61f);
        float dz=z-(p.z>0?8.18f:8.51f);
        if(tree*tree+dz*dz<(1.18f+radius)*(1.18f+radius))return false;
        float cabinet=22.41f+19*clamp(roundf((x-22.41f)/19),0.f,4.f);
        if(p.z>0&&abs(x-cabinet)<.4f+radius&&z<8.73f+radius)return false;
    }
    if(p.z>12&&x<12){
        float tree=min(abs(z-18.3f),abs(z-31.7f));
        if(tree*tree+(x-11.41f)*(x-11.41f)<(1.18f+radius)*(1.18f+radius))return false;
        if(abs(z-59)<1+radius&&abs(x-9.1f)<.69f+radius)return false;
    }
    if(abs(x-8.12f)<radius+.17f&&abs(z-10.92f)<radius+.17f)return false;
    return true;
}
bool openMerge(V p,V target,const RoadUser& other,float gap,float duration){
    V d=other.p-p;
    V closing=target-p-other.velocity*duration;
    float progress=clamp(dotXZ(d,closing)/max(.001f,dotXZ(closing,closing)),0.f,1.f);
    return lengthXZ(d-closing*progress)>=min(gap,lengthXZ(d))-.001f;
}
bool clearRoad(V p,V dir){
    for(const auto& vehicle:roadUsers){
        V d=vehicle.p-p;
        float along=dotXZ(d,dir);
        float lateral=abs(d.x*dir.z-d.z*dir.x);
        float closing=8.6f-dotXZ(vehicle.velocity,dir);
        if(lateral<3.1f&&abs(along)<(along<0?18.f:14.f)+max(0.f,copysignf(1.f,along)*closing)*3.5f)
            return false;
    }
    return true;
}
// Keep one curbside strip clear on each east-west crossing. The decision
// to leave the curb is latched: do not stop a courier in a live traffic lane.
constexpr float courierCurb=8.64f,crossSpeed=2.36f;
float crossProgress(float age){
    return crossSpeed*rampDistance(age,.86f);
}
bool canDispatch(float t,int edge,int sign){
    float age=t-walkStart(int(floorf(t/57)),false);
    if(age<1.65f||crossProgress(14-age)<2*courierCurb+1.32f)return false;
    for(auto& user:roadUsers){
        if(abs(user.p.x)<11.7f&&abs(user.p.z-edge*9.97f)<2.4f)return false;
    }
    for(auto& person:tracks){
        if(abs(person.p.z-edge*10.08f)>.57f)continue;
        float x=sign*person.p.x;
        if(x> -9.2f&&x<7.91f)return false;
    }
    return true;
}
void crossDeliveries(Batch& b,Batch& fx,float t,float dt,bool reset){
    struct Trip{float distance,depart,speed;int number;};
    static Trip trips[2]{};
    for(int i=0;i<2;i++){
        Trip& trip=trips[i];
        int edge=i?1:-1,sign=-edge;
        if(reset){
            trip={i?-52.f:-courierCurb,-1,0,0};
        }
        auto point=[&](float distance){
            V p={distance*sign,0,edge*10.08f};
            float blend=ease((abs(distance)-10.f)/3.5f);
            p=p+(pavement(p,false)-p)*blend;
            PlazaPath path{p.x<0?-1:1,edge};
            float x=abs(p.x);
            float approach=path.stationApproach(x);
            if(approach>0){
                V lane=path.point(path.alongX(x),distance>0?1.f:-1.f);
                p=p+(lane-p)*approach;
            }
            return p;
        };
        V p=point(trip.distance),f=unit(point(trip.distance+.05f)-point(trip.distance-.05f));
        if(trip.depart<0&&trip.distance>=-courierCurb&&trip.distance<courierCurb&&canDispatch(t,edge,sign))
            trip.depart=t;
        if(trip.depart>=0){
            trip.distance=-courierCurb+crossProgress(t-trip.depart);
            trip.speed=crossSpeed*ease((t-trip.depart)/.86f);
            if(trip.distance>=courierCurb)trip.depart=-1;
        }else if(!reset){
            float allowed=1.83f;
            for(auto& board:boarders)
                allowed=min(allowed,yieldSpeed(p,f,1.83f,board,1.04f));
            for(auto& person:tracks)
                allowed=min(allowed,yieldSpeed(p,f,1.83f,{person.p,person.velocity},.89f));
            if(trip.distance>=-courierCurb&&trip.distance<courierCurb)allowed=0;
            trip.speed=min(allowed,trip.speed+dt*1.62f);
            trip.distance+=trip.speed*dt;
            if(trip.distance>-courierCurb&&trip.distance<courierCurb){
                trip.distance=-courierCurb;
                trip.speed=0;
            }
        }
        if(trip.distance>130){trip={-130,-1,0,trip.number+1};continue;}
        p=point(trip.distance);
        if(!inWalkView(p))continue;
        if(trip.speed<.15f)waitingObstacles.push_back(p);
        footTraffic.push_back({p,f*trip.speed});
        courier(b,fx,p,f,bits(eventSeed+7529+i+trip.number*3),trip.distance,f*trip.speed);
    }
}
#include "sidewalk.h"
V keepClear(V p,const Pedestrian& route){
    float x=abs(p.x),z=abs(p.z);
    if(x<8.58f&&z<10.8f&&abs(route.f.x)>.66f)z=clamp(z,7.84f,10.11f);
    if(z<8.58f&&x<10.8f&&abs(route.f.z)>.66f)x=clamp(x,7.84f,10.18f);
    if(z>10.11f&&x>7.3f&&x<11.6f){
        x=max(x,8.26f);
        if(p.z>0){
            float limit=11.63f-1.8f*clearance(z,18.3f,.52f);
            x=min(x,limit);
        }
    }
    if(p.z>0&&abs(z-18.3f)<1.57f){
        float d=hypotf(x-11.41f,z-18.3f);
        if(d<1.55f){
            x=11.41f+(x-11.41f)*1.55f/max(.001f,d);
            z=18.3f+(z-18.3f)*1.55f/max(.001f,d);
        }
    }
    if(x>12&&z<11.7f){
        float planter=p.z>0?clearance(x,16.41f,.45f):clearance(x,23.61f,.84f);
        float cabinet=p.z>0?clearance(x,22.41f,.65f):0;
        z=max(z,max(8.09f+2.07f*planter,8.02f+1.54f*cabinet));
    }
    if(p.z<0&&z<13&&x>14&&x<25){
        // Follow the two diagonal sides of the station, keeping the tightest
        // clearance at the rear corner rather than narrowing the entire walk.
        float edge=x-18.9f;
        z=min(z,9.11f+max(1.43f*edge,-.64f*edge));
    }
    if(p.z<0&&x>11.55f&&x<16.3f)z=min(z,plazaLimit(x));
    if(x<11.7f&&z>9.88f){
        float d=hypotf(x-8.13f,z-10.92f);
        if(d<.67f){
            x=8.13f+(x-8.13f)*.67f/max(.001f,d);
            z=10.92f+(z-10.92f)*.67f/max(.001f,d);
        }
    }
    V result={copysignf(x,p.x),route.p.y,copysignf(z,p.z)};
    float room=clockClearance(result);
    if(room<1.12f){
        V away=result-clockBed;
        away.y=0;
        result=result+(room>.001f?unit(away):X)*(1.12f-room);
    }
    return result;
}
struct CrowdMesh{Batch body,effects;};
using CrowdMeshes=CrowdMesh[8];
void passers(CrowdMeshes& meshes,float t){
    static float previous=-1;
    static vector<Track> next;
    auto& last=tracks;
    float dt=t-previous;
    if(previous<0||dt<=0||dt>1.f){last.clear();dt=1.f/30;}
    previous=t;
    next.clear();
    for(auto& a:pedestrians){
        Track step={a.key,a.p,a.f*(a.pace*a.walk),a.f,a.p,a.travel,a.walk,a.pace,a.canopy,a.plaza,a.lane};
        for(auto& old:last)if(old.key==a.key){
            step=old;
            step.pace=a.pace;
            step.canopy=a.canopy;
            old.matched=true;
            break;
        }
        next.push_back(step);
    }
    // A scheduled route can finish before a delayed walker reaches the
    // edge of the frame. Keep following the last exit until actually hidden.
    for(auto& old:last){
        if(old.matched||!inWalkView(old.p,7.f))continue;
        bool lobby=abs(old.goal.x)>15&&abs(old.goal.x)<18&&old.goal.z>15&&old.goal.z<18;
        if(lobby&&lengthXZ(old.p-old.goal)<.25f)continue;
        V exit=old.goal;
        if(!lobby){
            if(exit.z< -18)exit.z=-33;
            else if(exit.z>abs(exit.x))exit.z=132;
            else exit.x=copysignf(131.f,exit.x);
        }
        pedestrians.push_back({exit,unit(exit-old.p),old.key,old.travel,1,old.pace,-1,0,
                               rainfall(t)>0?old.canopy:-2.f,0,0,0,old.plaza,old.lane});
        next.push_back(old);
    }
    static vector<V> planned;
    planned.resize(next.size());
    for(size_t i=0;i<next.size();i++){
        auto& a=next[i];
        const auto& route=pedestrians[i];
        V desired=limitXZ((route.p-a.goal)*(1.f/dt),route.pace*1.22f);
        if(last.empty())desired=a.velocity;
        a.goal=route.p;
        V error=route.p-a.p;
        float lag=ease((lengthXZ(error)-.49f)/1.44f);
        desired=desired*(1-.56f*lag)+limitXZ(error*1.96f,1.67f);
        // A queued walker owns a space through the crossing. Through traffic
        // negotiates around the queue, never the other way round.
        if(route.crossing>=1.f){
            planned[i]=route.p;
            continue;
        }
        bool distant=abs(a.p.x)>42||a.p.z>38;
        bool boardNear=false;
        for(auto& board:boarders)if(dotXZ(board.p-a.p,board.p-a.p)<225){boardNear=true;break;}
        if(distant&&!boardNear){
            planned[i]=a.p+limitXZ(desired,route.pace*1.22f)*dt;
            continue;
        }
        // Steer along the remaining route, not the heading of a person who
        // would already be around the corner had they not had to wait.
        float x=abs(a.p.x),z=abs(a.p.z);
        V direction=lengthXZ(error)>1.26f?unit(error):route.f;
        PlazaPath path{a.p.x>0?1:-1,a.p.z>0?1:-1};
        bool through=route.plaza||(route.talk<0&&route.show==0&&
            ((abs(route.f.x)>.6f&&abs(route.p.z)<11.4f&&z<14.4f)||(z>40&&x<12)));
        float neck=through?path.twoWay(x,z):0.f;
        if(route.plaza!=0){
            float progress=path.progress(a.p);
            float lead=clamp(1.44f+lengthXZ(a.velocity)*.49f,1.5f,3.f);
            float exit=progress+lead*route.plaza;
            V aim=path.point(exit,route.lane);
            // Where there is sight of the exit, cut the corner along the
            // longest clear chord rather than following the arc point by point.
            if(abs(progress)<7.f){
                V shortcut=path.point(progress+route.plaza*5.2f,route.lane);
                bool clear=true;
                for(int j=1;j<=6;j++){
                    if(!clearSidewalk(a.p+(shortcut-a.p)*(j/6.f),.34f)){clear=false;break;}
                }
                if(clear)aim=shortcut;
            }
            // Reserve the rider's corridor before the paths converge at a
            // tree or doorway, while there is still room to separate.
            if(!neck&&boardNear)for(const auto& board:boarders){
                V d=board.p-a.p;
                if(dotXZ(d,d)>100||dotXZ(d,board.velocity)>1)continue;
                float lateral=dotXZ(board.p-path.point(progress),path.normal(progress));
                float lane=route.lane;
                if(abs(lane-lateral)<.96f)lane=lateral+(lane<lateral?-1.f:1.f)*1.06f;
                V alternative=path.point(exit,lane);
                if(clearSidewalk(alternative,.33f))aim=alternative;
            }
            direction=unit(aim-a.p);
            desired=direction*(route.pace+.18f*lag);
        }
        V side={direction.z,0,-direction.x};
        float shift=0,yield=0,followSpeed=3.53f;
        bool obstruction=false;
        for(auto& other:next){
            if(&a==&other)continue;
            V d=other.p-a.p;
            if(dotXZ(d,d)>10)continue;
            float ahead=dotXZ(d,direction);
            if(ahead<-.25f)continue;
            V relative=desired-other.velocity;
            float horizon=clamp(dotXZ(d,relative)/max(.023f,dotXZ(relative,relative)),0.f,1.48f);
            V miss=d-relative*horizon;
            float risk=(1-ease((lengthXZ(miss)-.38f)/.59f))*(1-ease(horizon/1.48f));
            float lateral=dotXZ(side,d);
            float passing=abs(lateral)>.12f?(lateral>0?-1.f:1.f):1.f;
            // Head-on pairs in the crossing keep to their own halves, even
            // when a third pedestrian has pushed one across the centre.
            if(dotXZ(direction,other.f)<-.71f){
                if(abs(a.p.x)<7.87f)passing=-1.f;
                else if(abs(a.p.z)<7.87f)passing=1.f;
                else if(abs(lateral)<.36f)passing=1.f;
            }
            bool following=dotXZ(direction,other.f)>.75f&&abs(lateral)<.44f&&dotXZ(other.velocity,direction)>.24f;
            if(ahead>0&&ahead<1.96f&&abs(lateral)<.49f&&dotXZ(other.velocity,direction)<route.pace*.81f)
                obstruction=true;
            if(!following)shift+=passing*risk;
            else if(ahead>0)followSpeed=min(followSpeed,max(0.f,dotXZ(other.velocity,direction)+1.87f*(ahead-.74f)));
            yield=max(yield,risk*ease((ahead+.16f)/.64f));
        }
        // Reserve a boarder's intended line before choosing a walking lane.
        if(boardNear)for(auto& board:boarders){
            V d=board.p-a.p;
            if(dotXZ(d,d)>225)continue;
            V closing=desired-board.velocity;
            float at=clamp(dotXZ(d,closing)/max(.01f,dotXZ(closing,closing)),0.f,2.6f);
            V miss=d-closing*at;
            if(lengthXZ(miss)>1.42f||at<=0)continue;
            float pass=dotXZ(miss,side)>0?-1.f:1.f;
            if(!clearSidewalk(a.p+side*(pass*.78f),.31f))pass=-pass;
            shift+=pass*3.5f*ease((1.42f-lengthXZ(miss))/.86f)*ease((2.6f-at)/1.56f);
            obstruction=true;
        }
        for(V obstacle:waitingObstacles){
            V d=obstacle-a.p;
            float ahead=dotXZ(d,direction),lateral=dotXZ(d,side);
            if(ahead>0&&ahead<2.1f&&abs(lateral)<.81f){
                float pass=lateral>0?-1.f:1.f;
                if(abs(obstacle.x)<9&&abs(side.x)>.72f)pass=copysignf(1.f,side.x*obstacle.x);
                if(abs(obstacle.z)<8.9f&&abs(side.z)>.72f)pass=copysignf(1.f,side.z*obstacle.z);
                shift+=pass*ease((2.1f-ahead)/1.41f);
            }
        }
        desired=desired*(1-.31f*yield)+side*(1.14f*tanhf(shift)*route.walk);
        desired=desired-direction*max(0.f,dotXZ(desired,direction)-followSpeed);
        if(obstruction&&route.walk>.6f&&route.crossing==0&&x>8.14f&&z>8.14f&&neck<.5f){
            float best=0;
            for(float lane:{.81f,-.81f,1.41f,-1.41f}){
                V pass=a.p+side*lane+direction*(lengthXZ(a.velocity)<.24f?.22f:1.04f);
                if(!clearSidewalk(pass,.32f)||!clearSidewalk(pass+direction*.97f,.32f))continue;
                bool clear=true;
                for(auto& other:next){
                    if(&a==&other||dotXZ(other.p-a.p,other.p-a.p)>16)continue;
                    if(!openMerge(a.p,pass,{other.p,other.velocity},.61f,.86f)){clear=false;break;}
                }
                if(!clear)continue;
                for(auto& board:boarders)if(!openMerge(a.p,pass,board,.98f,.86f)){clear=false;break;}
                if(!clear)continue;
                for(V p:waitingObstacles)if(!openMerge(a.p,pass,{p,{}},.77f,.86f)){clear=false;break;}
                if(!clear)continue;
                float score=2.f-.38f*abs(lane)+dotXZ(a.velocity,side)*lane*.24f;
                if(score>best){best=score;desired=unit(pass-a.p)*route.pace;}
            }
        }
        // Aim for the opening before heading across a kerb or around a
        // corner. A direct line to a distant target can run into a bollard.
        if(x>8.46f&&x<12.2f&&z>9.47f&&abs(route.p.x)<8.45f){
            desired.z=-copysignf(min(1.87f,(z-9.28f)*2.6f),a.p.z);
        }
        if(x>9.73f&&z>8.34f&&z<12.1f&&abs(route.p.z)<8.42f)
            desired.x=-copysignf(min(1.76f,(x-9.53f)*2.5f),a.p.x);
        if(!route.plaza&&x>12&&z<11.4f){
            float ahead=x+copysignf(1.f,a.p.x)*desired.x*.84f;
            float verge=a.p.z>0?clearance(ahead,16.41f,.67f):clearance(ahead,23.61f,.86f);
            if(verge>0&&z<10.22f)
                desired.z+=copysignf(verge*min(2.f,(10.22f-z)*3.f),a.p.z);
            // Leave a clear inward lane around the planters at the shops.
            if(a.p.z>0&&abs(route.f.x)>.57f&&route.walk>.1f){
                float lane=a.p.x*route.f.x>0?10.93f:10.18f;
                float blend=clearance(x,16.41f,1.48f);
                desired.z+=(clamp((lane-z)*3.f,-1.63f,1.63f)-desired.z)*blend*.88f;
            }
        }
        if(z>9.5f&&z<11.58f&&x<8.84f&&abs(route.p.z)>10.11f)
            desired.x=copysignf(1.64f,a.p.x);
        // Two opposite streams fit past the back of the kiosks, but a
        // last-second pass here blocks both. Sort into files upstream.
        if(neck>0&&route.walk>.2f&&route.crossing<1){
            if(z<12.f||(a.p.z<0&&z<14.4f)){
                bool outbound=route.plaza?route.plaza>0:route.f.x*a.p.x>0;
                float file=outbound?1.f:-1.f;
                V aim=path.point(path.alongX(x)+file*.82f,file);
                V flow=unit(aim-a.p)*(route.pace+.18f*lag);
                flow.x=copysignf(min(abs(flow.x),followSpeed),flow.x);
                float weight=neck*(a.p.z<0?1.f:.78f);
                desired=desired+(flow-desired)*weight;
            }else if(a.p.z>0&&x<12){
                float lane=route.f.z>0?10.32f:11.3f;
                desired.x+=(copysignf(1.f,a.p.x)*clamp((lane-x)*3.7f,-1.55f,1.55f)-desired.x)*neck;
            }
        }
        V v=a.velocity+limitXZ(desired-a.velocity,dt*4.26f);
        v=limitXZ(v,route.pace>2.14f?3.53f:2.44f);
        if(boardNear&&neck<.5f)for(auto& board:boarders){
            V d=board.p-a.p;
            if(dotXZ(d,d)>25.f)continue;
            V along=unit(board.velocity);
            V across={along.z,0,-along.x};
            float lateral=dotXZ(d,across);
            float forward=dotXZ(d,along);
            if(forward<.36f&&abs(lateral)<.96f&&route.walk>.2f){
                float pass=lateral<0?1.f:-1.f;
                if(!clearSidewalk(a.p+across*(.47f*pass),.31f)){
                    if(abs(lateral)<.24f)pass=-pass;
                    else continue;
                }
                float separate=ease((.96f-abs(lateral))/.41f)*ease((5.f+forward)/3.2f);
                v=v+across*((pass*1.36f-dotXZ(v,across))*separate);
            }
        }
        v=a.velocity+limitXZ(v-a.velocity,dt*4.26f);
        planned[i]=keepClear(a.p+v*dt,route);
    }
    // Correct the actual step, including the approach to the crossing.
    for(size_t i=0;i<next.size();i++){
        const auto& route=pedestrians[i];
        planned[i]=planned[i]+(route.p-planned[i])*route.crossing;
        if(route.crossing<=0||last.empty())continue;
        V p=next[i].p;
        if(max(abs(p.x),abs(p.z))<12.6f)continue;
        // A late approach still has to pass a stopped cart, not cut through
        // it to regain its scheduled place. Leave the crossing itself alone.
        V delta=planned[i]-p;
        V along=unit(delta),side={along.z,0,-along.x};
        float nearest=2.1f,shift=0;
        for(int j=0;j<16;j++){
            V gap=riders[j].position()-p;
            float ahead=dotXZ(gap,along),offset=dotXZ(gap,side);
            if(ahead<=0||ahead>=nearest||abs(offset)>.76f)continue;
            float turn=offset>0?-1.f:1.f;
            if(!clearSidewalk(p+along*ahead+side*(offset+turn*.78f),.3f))turn=-turn;
            if(!clearSidewalk(p+along*ahead+side*(offset+turn*.78f),.3f))continue;
            nearest=ahead;
            shift=offset+turn*.78f;
        }
        if(shift!=0){
            float step=min(lengthXZ(delta),dt*2.53f);
            planned[i]=p+unit(along*nearest+side*shift)*step;
        }
    }
    // Only near neighbours can need correction in subsequent iterations.
    static vector<pair<size_t,size_t>> pairs;
    pairs.clear();
    for(size_t i=0;i<next.size();i++){
        if(abs(planned[i].x)>43||planned[i].z>39)continue;
        for(size_t j=0;j<i;j++){
            if(pedestrians[i].crossing>=1&&pedestrians[j].crossing>=1)continue;
            V d=planned[i]-planned[j];
            if(dotXZ(d,d)<2.25f)pairs.emplace_back(i,j);
        }
    }
    for(int k=0;k<(last.empty()?12:5);k++){
        for(auto [i,j]:pairs){
            V d=planned[i]-planned[j];
            // Separation is planar even where the lobby floor meets the pavement.
            d.y=0;
            if(dotXZ(d,d)>.79f)continue;
            float gap=pedestrians[i].canopy>.5f&&pedestrians[j].canopy>.5f?.71f:.526f;
            float dist=lengthXZ(d);
            if(dist>=gap)continue;
            V dir=dist>.0001f?d*(1/dist):X;
            // Take back the motion into the gap instead of shoving a
            // stopped person or a leading walker out of their lane.
            float a=max(0.f,dotXZ(next[i].p-planned[i],dir));
            float bStep=max(0.f,dotXZ(planned[j]-next[j].p,dir));
            if(last.empty()){a=bStep=gap;}
            if(pedestrians[i].crossing>=1)a=0;
            if(pedestrians[j].crossing>=1)bStep=0;
            float factor=min(1.f,(gap-dist)/max(.0001f,a+bStep));
            planned[i]=planned[i]+dir*(a*factor);
            planned[j]=planned[j]-dir*(bStep*factor);
        }
        for(size_t i=0;i<next.size();i++)if(pedestrians[i].crossing<1&&abs(planned[i].x)<43&&planned[i].z<39)
            planned[i]=keepClear(planned[i],pedestrians[i]);
        auto avoid=[&](V obstacle,float gap){
            for(size_t i=0;i<next.size();i++){
                if(pedestrians[i].crossing>=1)continue;
                V d=planned[i]-obstacle;
                if(dotXZ(d,d)>gap*gap)continue;
                d.y=0;
                V n=unit(d);
                planned[i]=planned[i]+n*min(gap-lengthXZ(d),max(0.f,dotXZ(next[i].p-planned[i],n)));
            }
        };
        for(auto& board:boarders)avoid(board.p,.77f);
        for(int j=0;j<16;j++)avoid(riders[j].position(),.61f);
        for(V p:waitingObstacles)avoid(p,.71f);
    }
    for(size_t i=0;i<next.size();i++){
        auto& a=next[i];
        const auto& route=pedestrians[i];
        float limit=route.pace>2.14f?3.53f:2.44f;
        if(!last.empty())planned[i]=a.p+limitXZ(planned[i]-a.p,dt*(limit+.17f));
        planned[i].y=route.p.y;
        V delta=planned[i]-a.p;
        float distance=lengthXZ(delta);
        if(!last.empty()){
            a.velocity=limitXZ(delta*(1.f/dt),limit);
            a.travel+=distance;
            float blend=1-expf(-dt*9.1f);
            float activity=ease(lengthXZ(a.velocity)/max(.52f,route.pace*.78f));
            a.walk+=(activity-a.walk)*blend;
            V facing=unit(route.f*(1-.78f*activity)+unit(a.velocity)*(.81f*a.walk*activity));
            if(route.crossing>=1&&route.walk<.1f)facing=route.f;
            float angle=atan2f(a.f.x,a.f.z);
            float turn=remainderf(atan2f(facing.x,facing.z)-angle,TAU);
            angle+=clamp(turn*blend,-dt*3.44f,dt*3.44f);
            a.f={sinf(angle),0,cosf(angle)};
        }
        a.p=planned[i];
    }
    // Steering is complete. Workers only build their own CPU geometry;
    // all uploads and draws stay on the thread owning the GL context.
    for_each(execution::par,begin(meshes),end(meshes),[&](CrowdMesh& mesh){
        for(size_t i=&mesh-meshes;i<next.size();i+=size(meshes)){
            const auto& a=next[i];
            const auto& route=pedestrians[i];
            drawWalker(mesh.body,mesh.effects,a.p,a.f,a.key,t,a.travel,a.walk,a.pace,
                       route.talk,route.show,route.canopy,route.photo,0,route.cheer);
        }
    });
    last.swap(next);pedestrians.clear();
}
// Both facing and stride follow the local tangent, including the curved approaches.
template<class Path> void follow(Path route,unsigned key,float t,float dist,float motion,float pace,float canopy=-1,float crossing=0){
    V a=route(dist-.154f),c=route(dist+.154f);
    bool vertical=abs(c.z-a.z)>abs(c.x-a.x);
    V p=pavement(route(dist),vertical);
    if(p.z<-24||p.z>129||abs(p.x)>128)return;
    V delta=pavement(c,vertical)-pavement(a,vertical);
    V heading=unit(delta);
    if(crossing>=1&&motion<.1f)heading=vertical?Z*copysignf(1.f,delta.z):X*copysignf(1.f,delta.x);
    walker(p,heading,key,t,dist,motion,pace,-1,0,canopy,crossing);
}
void crowd(float t){
    for(int side:{-1,1}){
        for(int i=0;i<234;i++){
            unsigned id=bits(eventSeed+i+side*199);
            int edge=i%4<2?1:-1;
            float speed=id%16==1?2.88f+.48f*random01(id+7):1.286f+.794f*random01(id);
            float offset=random01(id+1)*256;
            float dist=t*speed+offset+.39f*sinf(.398f*t+id%47);
            int trip=int(floorf(dist/256));
            float d=dist-trip*256;
            unsigned key=bits(id+trip);
            float cornerTime=(trip*256.f+128.f-offset)/speed;
            if(random01(key+524)*234.f>=145.f*cityDemand(cornerTime))continue;
            PlazaPath path{side,edge};
            int direction=i%2?1:-1;
            float lane=direction*(.54f+.42f*random01(key+7));
            float progress=direction*(d-128);
            V p=path.point(progress,lane);
            V f=unit(path.point(progress+.15f*direction,lane)-p);
            walker(p,f,key,t,d,1.f,speed,-1,0,-1,0,0,0,direction,lane);
        }
    }
    // Launch small groups in staggered pairs. On each side of the street
    // the walks widen into the sidewalk before the first bollard.
    int period=int(t/57.f);
    for(int cycle=period-2;cycle<=period+2;cycle++)for(int dir=0;dir<2;dir++)for(int s:{1,-1})for(int edge:{-1,1}){
        unsigned stream=bits(eventSeed+cycle*1723+dir*359+s*7+edge);
        float green=walkStart(cycle,dir!=0);
        float u=t-green;
        // A parallel walk can follow all-walk by only 19 seconds. Let
        // the preceding rows leave before reserving the same curb spaces.
        float earliest=max(-20.f,walkStart(cycle-1,dir!=0)-green+5.5f);
        int count=min(10,groupSize(5+int(stream%4),green,stream));
        float lead[2]={500,500};
        float departure=.12f+.46f*random01(stream+31);
        for(int i=0;i<count;i++){
            unsigned key=bits(stream+71*i);
            // Partners take the same departure, speed and route offsets, but
            // retain independent gait phases and body proportions.
            bool pair=dir==0&&s==edge&&i<2&&(stream%3!=1||(!eventSeed&&s<0));
            unsigned timing=pair?stream:key;
            int row=i/2;
            float setback=(dir?9.34f:8.21f)+row*.704f+.042f*random01(timing+39);
            float arrive=max(earliest,-20.f+random01(stream+92)*9.4f)+row*1.63f+random01(timing+5);
            float start=u-departure-.357f*row-.477f*random01(timing+4),remaining=arrive-u;
            float speed=max((setback+8.65f)/(13.52f+start-u),(pair?1.82f:i%2?1.85f:1.80f)+.183f*random01(timing+51));
            float approach=1.27f+.654f*random01(timing+88);
            float launch=.38f+.42f*random01(timing+163);
            float distance=-setback-rampDistance(remaining,.79f)*approach+rampDistance(start,launch)*speed;
            // Smooth minimum keeps a faster walker behind the person in front.
            int file=i%2;
            float delta=distance-(lead[file]-.814f);
            if(delta>-.438f&&start>0){
                float blend=clamp(.5f+delta/.876f,0.f,1.f);
                distance-=delta*blend+.438f*blend*(1-blend);
            }
            lead[file]=distance;
            if(abs(distance)>129)continue;
            auto route=[&](float d){
                float lane=(i%2?.811f:.274f)+.014f*sinf(.449f*d+timing%29);
                float shift=(dir?8.96f:8.64f)*edge+s*lane;
                float outer=9.43f+(.33f*(i%2?1:-1))*edge*s+.211f*sinf(.22f*d+timing%13);
                // Two perpendicular queues share each corner. Stagger their
                // footprints diagonally, then blend back into the crosswalk.
                float wait=dir?9.02f:8.09f;
                float target=wait+.637f*(i%2)+.024f*random01(key+6);
                float queue=ease((-d-5.12f)/3.02f)*(1-ease((-d-11.28f)/2.21f));
                shift+=(edge*outer-shift)*ease((abs(d)-6.83f)/3.52f);
                shift+=(edge*target-shift)*queue;
                return dir?V{shift,0,s*d}:V{s*d,0,shift};
            };
            float canopy=-1;
            if(pair)canopy=i?2.f:-2.f;
            else if(key%17==4)canopy=1;
            float motion=ease(max(remaining/.79f,start/launch));
            float crossing=ease((distance+18.f)/5.5f)*ease((13.5f-distance)/3.f);
            follow(route,key,t,distance,motion,start<0?approach:speed,canopy,crossing);
        }
    }
}
