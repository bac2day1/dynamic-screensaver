// The market and Link entrance face the walking lanes on the near plazas.
V plazaCenter(int side){return {17.86f*side,0,-13.76f};}
V plazaAxis(int side){return unit({side*.84f,0,.54f});}
constexpr float gateLane=.887f;
constexpr float landing=-.24f,wellEnd=2.76f,tread=.43f;
float stepHeight(float z){return -.61f*max(0.f,z-landing-tread*.67f);}

void stationFloor(Batch& street,Batch& b){
    V base=plazaCenter(1),f=plazaAxis(1),r={f.z,0,-f.x};
    // Join the four corners of the diagonal stairwell to the street boundary.
    V hole[]={base-r*(2*gateLane)+f*landing,base+r*(2*gateLane)+f*landing,
              base+r*(2*gateLane)+f*wellEnd,base-r*(2*gateLane)+f*wellEnd};
    V center=base+f*((landing+wellEnd)*.5f);
    float left=center.x-8,right=center.x+8,front=center.z-8,back=center.z+8;
    V outer[]={{left,0,back},{left,0,front},{right,0,front},{right,0,back}};
    street.panel({0,0,(front-40)*.5f},X*800,Z*(front+40),white,Asphalt);
    street.panel({0,0,(back+360)*.5f},X*800,Z*(360-back),white,Asphalt);
    street.panel({(left-400)*.5f,0,center.z},X*(left+400),Z*16,white,Asphalt);
    street.panel({(right+400)*.5f,0,center.z},X*(400-right),Z*16,white,Asphalt);
    for(int i=0;i<4;i++){
        int j=(i+1)%4;
        street.quad(outer[i],outer[j],hole[j],hole[i],white,Asphalt);
    }
    b.frame(base,f);
    b.box({0,-1.37f,landing-.04f},{3.56f,2.72f,.08f},black);
    b.panel({0,.008f,landing-.15f},X*3.56f,Z*.30f,steel,Trim);
    b.panel({0,.014f,landing-.047f},X*3.56f,Z*.064f,amber,Paint);
    b.box({0,-1.36f,4.63f},{3.56f,2.72f,.12f},black);
    b.box({0,-2.73f,2.1f},{3.56f,.08f,4.96f},black);
    for(int i=-1;i<=1;i++){
        float x=i*2*gateLane;
        b.box({x,-1.36f,2.15f},{.105f,2.72f,4.81f},metal,Grill);
        V a={x,.956f,landing},d={x,.956f+stepHeight(3.47f),3.47f};
        V bend={x,.946f,.48f};
        b.quad(a,bend,bend-Y*1.06f,a-Y*1.06f,metal,Paint);
        b.quad(bend,d,d-Y*1.06f,bend-Y*1.06f,metal,Paint);
        b.tube(a,bend,.076f,.076f,black,10);
        b.tube(bend,d,.076f,.076f,black,10);
        V trim=i>0?mint:i<0?rgb(0xff6957):white;
        b.tube(a-Y*.123f,bend-Y*.123f,.021f,.021f,trim,6,Light,.93f);
        b.tube(bend-Y*.123f,d-Y*.123f,.021f,.021f,trim,6,Light,.93f);
    }
    b.frame();
}
#include "plazaclock.h"
void plazas(Batch& b,Batch& street){
    stationFloor(street,b);
    plazaClock(b);
    for(int side:{-1,1}){
        // The corner beds occupy the wedge between the pedestrian routes.
        b.frame();
        V bed=side<0?clockBed:plazaBed;
        loft(b,metal,Paint,18,{{bed,.57f,.53f},{bed+Y*.51f,.79f,.71f},{bed+Y*.58f,.78f,.7f}});
        b.tube(bed+Y*.56f,bed+Y*.611f,.722f,.713f,black,18);
        if(side>0)planting(b,bed+Y*.61f,1.21f,173+side,1);
        for(int j=0;j<6;j++)
            planting(b,bed+Y*.612f+circle.p[6][j]*.49f,.53f,388+j,side<0?0:3);
        b.frame(plazaCenter(side),plazaAxis(side));
        size_t first=b.a.size();
        bool food=side<0;
        V trim=food?rgb(0xff5322):mint;
        V roof={0,2.94f,0};
        b.box(roof,{5.71f,.26f,3.22f},metal,Paint);
        b.box(roof+Y*.132f,{5.28f,.19f,2.97f},black,Grill);
        b.panel(roof-Z*1.68f,X*5.69f,Y*.25f,trim*3.33f,PublicStrip,.272f);
        for(float s:{-1.f,1.f}){
            V pot={s*2.36f,0,-1.54f};
            b.box(pot+Y*.307f,{.67f,.614f,.62f},metal,Paint);
            planting(b,pot+Y*.614f,.79f,73+int(s),food?0:3);
            V trough={s*1.96f,3.23f,-.98f};
            b.box(trough,{1.59f,.23f,.58f},black,Paint);
            for(int j=-2;j<=2;j++)
                planting(b,trough+X*(j*.308f)+Y*.116f,.43f+.14f*random01(56+j),29+j,food?2:1);
            if(food&&s<0){
                b.box({s*2.71f,2.53f,.4f},{.18f,.78f,2.7f},metal,Paint);
                b.box({s*2.71f,1.07f,1.29f},{.18f,2.14f,.92f},metal,Paint);
                b.box({s*2.71f,1.07f,-.692f},{.18f,2.14f,.516f},metal,Paint);
            }else b.box({s*2.71f,1.46f,.4f},{.18f,2.92f,2.7f},metal,Paint);
            b.box({s*2.64f,1.49f,-1.04f},{.082f,2.71f,.11f},trim,PublicLamp,1.69f);
            b.box({s*1.21f,2.801f,0},{1.951f,.05f,1.68f},food?amber:white,PublicLamp,1.57f);
        }
        b.tube(roof+Y*.14f,roof+Y*.35f,.96f,.77f,metal,20,Grill);
        b.tube(roof+Y*.35f,roof+Y*.38f,.76f,.76f,trim,20,Light,2.65f);
        if(food){
            b.box({0,1.29f,1.49f},{5.3f,2.62f,.24f},rgb(0x572314),Grill);
            b.box({0,.51f,-.77f},{5.38f,.966f,.62f},rgb(0x512916),Paint);
            b.box({0,.99f,-.77f},{5.39f,.106f,.87f},steel,Paint);
            b.panel({0,.83f,-1.09f},X*5.34f,Y*.19f,amber*3.73f,PublicStrip,.19f);
            for(int j=-12;j<=12;j++)
                b.box({j*.213f,.428f,-1.09f},{.14f,.719f,.043f},rgb(0x853621),Cloth);
            for(int j=0;j<2;j++){
                b.box({0,1.39f+.674f*j,1.22f},{5.19f,.067f,.377f},metal,Paint);
                for(int k=0;k<21;k++){
                    V p={k*.241f-2.371f,1.43f+.674f*j,1.21f};
                    float h=.121f+random01(k*17+j)*.231f;
                    b.tube(p,p+Y*h,.071f,.06f,signColor(k+j)*.61f,6,Paint);
                    b.tube(p+Y*h,p+Y*(h+.056f),.044f,.032f,steel,6,Trim);
                }
            }
            for(int j=0;j<3;j++){
                V menu={1.62f*(j-1),2.414f,1.04f};
                b.panel(menu,X*1.49f,Y*.513f,amber,Display,float(j==0?13:j==1?15:29));
                b.panel(menu-Y*.288f,X*1.48f,Y*.104f,amber*1.93f,PublicStrip,.183f);
            }
            for(int j=-2;j<=2;j++){
                V p={j*.84f,1.04f,-.74f};
                b.tube(p,p+Y*.132f,.12f,.197f,white,12,Paint);
                b.tube(p+Y*.13f,p+Y*.136f,.163f,.186f,amber,12,Light,.61f);
                b.tube(p+Y*.136f,p+V{.145f,.371f,.03f},.013f,.01f,metal,5);
                b.tube(p+Y*.136f,p+V{.204f,.371f,.01f},.013f,.01f,metal,5);
            }
            for(int j:{-1,1}){
                V p={j*2.22f,2.14f,-1.1f};
                b.tube(p,p+Y*.67f,.012f,.013f,black,4);
                oval(b,p,{.199f,.321f,.199f},amber,PublicLamp,12,1.84f);
                for(int k:{-1,1})b.tube(p+Y*(k*.281f),p+Y*(k*.328f),.107f,.106f,black,10);
            }
            marquee(b,{-.867f,2.62f,-1.56f},X,3.34f,.632f,amber,shop(45));
            marquee(b,{1.78f,2.62f,-1.56f},X,1.76f,.554f,pink,shop(44));
            shopCircuit(b,first,0);
        }else{
            // The staircase continues below the rear wall.
            b.box({0,1.49f,2.94f},{5.26f,3.03f,.19f},black);
            for(float s:{-1.f,1.f}){
                V bay={s*.93f,1.12f,2.79f};
                b.panel(bay,X*1.66f,Y*2.31f,rgb(0x103949),Glass);
                b.panel(bay+Y*.83f-Z*.032f,X*1.43f,Y*.25f,s<0?cyan:rgb(0xffd036),Display,s<0?27.f:10.f);
                b.panel(bay+Y*.571f-Z*.066f,X*1.52f,Y*.17f,mint*1.17f,Strip,.22f);
                for(int j=0;j<3;j++){
                    V p=V{s*1.42f,1.84f,-.92f+j*1.24f};
                    b.tube(p,p+V{s*.671f,.657f,0},.067f,.067f,cyan,6,Light,1.68f);
                }
            }
            for(int j=0;j<6;j++){
                V p={0,2.651f,-.82f+j*.649f};
                b.box(p,{5.28f,.064f,.072f},cyan,Light,1.54f);
                for(float s:{-1.f,1.f})
                    b.box(p+V{2.17f*s,-1.26f,0},{.087f,2.51f,.072f},metal,Trim);
            }
            for(int j=-1;j<=1;j++){
                V gate={j*1.774f,.517f,-.994f};
                b.box(gate,{.33f,1.03f,1.31f},steel,Paint);
                b.box(gate+Y*.509f,{.35f,.074f,1.34f},black,Trim);
                b.panel(gate+V{0,.41f,-.665f},X*.24f,Y*.149f,mint,Light,2.82f);
                b.panel(gate+V{0,.559f,-.37f},X*.256f,Z*.31f,cyan,Light,1.76f);
            }
            marquee(b,{0,2.58f,-1.56f},X,4.63f,.699f,mint,shop(46));
        }
    }
    b.frame();
}
bool commuterSlot(int slot,bool outbound){
    float h=cityHour(float(slot));
    bool peak=outbound?(h>=6.5f&&h<9):(h>=16&&h<19);
    int interval=peak?2:(h<6?36:cityDemand(float(slot))>1?6:12);
    return slot%interval==0;
}
// Use separate gate lanes. Bend onto the sidewalk outside the hall and
// decelerate before the first stair; reverse the route for arriving riders.
void stationRiders(Batch& b,Batch& fx,float t){
    V base=plazaCenter(1),f=plazaAxis(1),r={f.z,0,-f.x};
    for(int j=0;j<9;j++)for(float s:{-1.f,1.f}){
        float order=s>0?float(j):8.f-j;
        V at=base+r*(s*gateLane)+Y*.019f+f*(-3.49f+j*.39f);
        fx.panel(at,r*.31f,f*.14f,s>0?mint:rgb(0xff7065),GateLight,order);
    }
    for(int j=0;j<2;j++){
        float u=j?-t:t;
        float lane=j?-gateLane:gateLane;
        // The rider and the step under their feet share one continuous phase.
        b.frame(base,f);
        for(int i=-1;i<=11;i++){
            float z=landing+tread*(i+u-floorf(u));
            float lo=max(landing,z-tread*.5f),hi=min(4.55f,z+tread*.5f);
            if(hi<=lo)continue;
            float y=stepHeight(z);
            b.panel({lane,y,(lo+hi)*.5f},X*1.69f,Z*(hi-lo),steel,Grill);
            b.panel({lane,y-.14f,hi},X*1.69f,Y*.28f,metal,Grill);
            if(hi-lo>.046f)b.panel({lane,y+.004f,hi-.023f},X*1.61f,Z*.032f,amber,Paint);
        }
        b.frame();
        int now=int(floorf(t));
        for(int slot=now-15;slot<=now+15;slot++){
            if(!commuterSlot(slot,j!=0))continue;
            unsigned key=bits(eventSeed+581u*slot+j+3412);
            float pace=1.51f+.14f*random01(key+84);
            float ride=j?slot-t:t-slot;
            float z=landing+tread*ride-(pace-tread)*rampDistance(-ride,1.47f);
            if(z>4.03f||z< -18.8f)continue;
            V p=base+r*lane+f*z,dir=f;
            if(z< -5.3f){
                float radius=3.91f-lane;
                float bend=atan2f(f.x,f.z);
                float d=-5.3f-z;
                float a=max(0.f,bend-d/radius);
                dir={sinf(a),0,cosf(a)};
                p=base-f*5.3f+r*3.91f-V{dir.z,0,-dir.x}*radius-Z*max(0.f,d-bend*radius);
            }
            float travel=(j?-1.f:1.f)*min(z-landing,0.f);
            V heading=dir*(j?-1.f:1.f);
            float walk=ease(-ride/1.47f);
            if(z<landing)footTraffic.push_back({p,heading*(tread+(pace-tread)*walk)});
            drawWalker(b,fx,p+Y*stepHeight(z),heading,key,t,travel,walk,pace,0);
        }
    }
}
void plazaLife(Batch& b,Batch& fx,float t){
    clockHands(b,cityHour(t));
    for(int s:{-1,1}){
        V base=plazaCenter(s),f=plazaAxis(s),r={f.z,0,-f.x};
        if(s<0){
            Shift hours(t);
            float clock=min(hours.sinceOpen,hours.untilClose);
            bool leaving=hours.untilClose<hours.sinceOpen;
            shutter(b,base+Y*2.31f-f*1.39f,r,f*(-1),5.29f,1.29f,hours);
            float door=ease((clock+13)/2)*(1-ease((clock+1.8f)/1.8f));
            b.box(base-r*2.71f+Y*1.07f+f*(.198f+1.32f*door),{.13f,2.14f,.13f},metal,Paint);
            b.panel(base-r*2.71f+Y*1.07f+f*(.198f+1.32f*door),f*1.27f,Y*2.14f,metal,Grill);
            for(int i:{-1,1}){
                float age=-clock-3.f-(i>0?1.42f:0.f);
                if(age>13)continue;
                V cook=base+r*(1.22f*i+.227f*sinf(t*.912f+i))+f*.219f;
                float dist=1.42f*rampDistance(age,.5f);
                float end=3.39f+1.22f*i;
                V p=cook-r*min(dist,end)-Z*max(.0f,dist-end);
                V dir=unit(r*(ease((dist-end+.31f)/.62f)-1)-Z*ease((dist-end+.31f)/.62f));
                if(!leaving)dir=dir*(-1);
                float walk=ease(age/.5f);
                drawWalker(b,fx,p,unit(dir*walk-f*(1-walk)),12755+381*i,t,leaving?dist:-dist,walk,1.42f,
                           (1-walk)*(.67f+.28f*sinf(t*2+i)));
            }
            if(clock<=0)continue;
            fx.panel(base-f*.74f+Y*1.62f,r*.72f,Y*.92f,rgb(0xffcdae),Vapour,.61f*ease(clock/3));
            for(int i=0;i<4;i++){
                float age=max(0.f,13+1.31f*i-clock);
                V p=base+r*(-1.83f+1.19f*i)-f*(1.81f+.24f*(i%2));
                float dist=rampDistance(age,.59f)*1.47f;
                p=p-f*dist;
                float moving=ease(age/.59f);
                footTraffic.push_back({p,f*(leaving?-1.47f:1.47f)*moving});
                float chat=.5f+.5f*sinf(t*1.62f+i*PI);
                V dir=unit(f+r*((i%2?-1:1)*(.4f+.81f*chat)));
                float sip=i==2?.045f+.928f*ease((sinf(.68f*t)-.51f)/.44f):0;
                drawWalker(b,fx,p,unit(dir*(1-moving)+f*((leaving?-1.f:1.f)*moving)),4918+i*552,
                           t,leaving?dist:-dist,moving,1.47f,chat*(1-moving),0,-1,0,sip*(1-moving));
            }
        }else stationRiders(b,fx,t);
    }
}
