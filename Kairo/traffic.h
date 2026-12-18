// Cross sections of a vehicle shell, with chamfered corners and different front and rear rake.
void shell(Batch& b,float y,float w,float run,float center,float y1,float w1,float run1,float c1,V paint,int mat){
    static const V outline[]={{-.77f,0,-1},{.77f,0,-1},{1,0,-.84f},{1,0,.78f},
                               {.76f,0,1},{-.76f,0,1},{-1,0,.78f},{-1,0,-.84f}};
    auto point=[](int i,float a,float l,float z,float h){
        V p=outline[i%8];return V{p.x*a,h,p.z*l+z};
    };
    for(int i=0;i<8;i++){
        V a=point(i,w,run,center,y),d=point(i,w1,run1,c1,y1);
        V c=point(i+1,w1,run1,c1,y1);
        b.quad(a,point(i+1,w,run,center,y),c,d,paint,mat);
        b.quad(d,c,{0,y1,c1},{0,y1,c1},paint,mat);
    }
}
#include "automotive.h"
#include "cabin.h"
// Paired headlamps and rear lamps for the part of the road visible at street level.
struct RoadLights{ float x,z,dx,dz,length,height,warm,brake; };
static RoadLights lights[32];
static int lightCount;
void vehicle(Batch& b,Batch& fx,Batch& panes,V origin,V forward,unsigned key,float speed,float t,float mileage,bool patrol,bool turn){
    const V palette[]={rgb(0x56677a),rgb(0x493730),rgb(0xdce1df),rgb(0x152133),
        rgb(0x154139),rgb(0x0f121a),rgb(0x781118),rgb(0x232427),rgb(0xb04d1f),rgb(0x183d79),
        rgb(0x90877d),rgb(0x375368),rgb(0xc5cbd3),rgb(0x282835),rgb(0x5f151c),rgb(0x242024)};
    bool cab=key%9==0&&!patrol;
    Model model=patrol?Crossover:cab?(key%3==0?Touring:Saloon):Model(bits(key+3)%ModelCount);
    const Profile& shape=fleet[model];
    bool utility=model==Delivery||model==Crossover||model==Pickup||model==ShuttleVan;
    bool sport=model==Berlinetta||model==Roadster||model==Fastback||model==Spyder;
    V c=patrol?steel:cab?rgb(0xe28d15):palette[bits(key+104)%16];
    if(model==Delivery)c=key%2?rgb(0xb5bfbe):rgb(0x2b4360);
    float nose=shape.length,top=shape.height;
    b.frame(origin,forward);fx.frame(origin,forward);
    fx.panel({0,.022f,0},X*3.7f,Z*(nose*2.96f),{0,0,0},Shade,.97f);
    fx.panel({0,.021f,0},X*2.83f,Z*(nose*2.62f),{0,0,0},Shade,.84f);
    float range=origin.x*origin.x+(origin.z+24)*(origin.z+24);
    bool detail=range<1200;
    Coachwork car{b,c,nose,top,sport,utility,cab,key,model,shape};
    if(range<3470){
        car.hull(detail);
        panes.frame(origin,forward);
        car.cabin(panes,detail);
        car.interior(t,detail,range<622);
        car.equipment();
        float phase=mileage/car.tyre();
        for(float s:{-1.f,1.f})for(float e:{-1.f,1.f}){
            car.wheel(s,e,phase,detail);
            fx.panel({s*.89f,.012f,e*car.axle()},X*.59f,Z*.74f,{0,0,0},Shade,.96f);
        }
    }else{
        shell(b,.21f,.92f,nose-.1f,0,.887f,.955f,nose,0,c,Paint);
        shell(b,.887f,.878f,1.681f,-.23f,top,.695f,.829f,-.391f,black,Glass);
    }
    car.fascia(fx,speed<.4f,detail);
    if(lightCount<32&&abs(origin.x)<25&&origin.z>-24&&origin.z<29){
        lights[lightCount++]={origin.x,origin.z,forward.x,forward.z,nose,car.waist(nose)-.108f,
            key%3==2?1.f:key%3==1?0.f:.46f,speed<.4f?1.f:.34f};
    }
    if(detail&&speed>2.f){
        tyreWater(fx,origin,forward,car.axle(),speed,t,key);
        // Two short wakes of spray, anchored at the rear tyre contact patches.
        for(float side:{1.f,-1.f})for(int i=0;i<3;i++){
            float age=fmodf(t*1.84f+i*.33333f+random01(key+13),1.f);
            V p={side*(.904f+.231f*age),.114f+.205f*age,-car.axle()-age*speed*.39f};
            fx.panel(p,(X*.83f+Z*1.29f)*(.69f+age),Y*(.47f+age),V{.34f,.42f,.51f}*(speed*.07f),Spray,age);
        }
    }
    if(turn&&mileage<-.58f&&sinf(8.69f*t)>0){
        for(float e:{1.f,-1.f}){
            V p={.863f*car.breadth(nose),car.waist(e*nose)-.134f,e*(nose-car.cap(.863f)+.083f)};
            oval(b,p,{.076f,.028f,.038f},amber,Light,8,7);
            fx.panel(p,X*1.2f+Z*.35f,Y*.84f,amber,Halo,.73f);
        }
    }
    if(cab){
        oval(b,{0,top+.032f,-.37f},{.315f,.101f,.159f},black,Trim);
        b.panel({0,top+.058f,-.527f},X*.462f,Y*.107f,amber,Display,33);
        b.panel({0,top+.058f,-.211f},X*(-.462f),Y*.107f,amber,Display,33);
    }
    if(patrol){
        for(float s:{-1.f,1.f}){
            b.panel({s*1.015f,.774f,0},Z*1.81f,Y*.24f,white*.79f,Paint);
            b.panel({s*1.02f,.746f,0},Z*1.83f,Y*.086f,rgb(0x1542bb),Coat);
            V hue=s>0?red:rgb(0x0a4aff);
            float flash=sinf(13.5f*t)*s>0?1.f:.055f;
            oval(b,{s*.313f,top+.045f,-.29f},{.347f,.067f,.126f},hue,Light,12,flash*7);
            fx.panel({s*.35f,top+.11f,-.28f},X*6+Z*2,Y*3,hue,Halo,flash*1.91f);
            fx.panel({0,.043f,-.4f},X*8,Z*10,hue,Halo,flash*.53f);
        }
    }
    b.frame(); fx.frame();
}
// Integrate a smooth launch or braking curve in metres.
float roll(float t,float vmax,float ramp){
    if(t<=0)return 0;
    return t<ramp?vmax*t*t/(2*ramp):vmax*(t-.5f*ramp);
}
struct Drive {float distance,speed;};
void traffic(Batch& b,Batch& fx,Batch& panes,float t){
    lightCount=0;
    roadUsers.clear();
    for(int axis=0;axis<2;axis++)for(int s:{-1,1})for(int lane=0;lane<2;lane++){
        V f=(axis==0?Z:X)*float(s),r={f.z,0,-f.x};
        int base=int(floorf((t-19*axis)/57));
        for(int cycle=base-1;cycle<=base+1;cycle++){
            float u=t-57*cycle-19*axis;
            unsigned stream=bits(eventSeed+cycle*163+axis*37+s*9+lane);
            unsigned dispatch=bits(eventSeed+cycle*743+16);
            bool priority=!parallelWalk(cycle)&&axis==1&&lane==0&&dispatch%4==0&&s==((dispatch&8)?1:-1);
            float flow=(lane?8.81f:11.81f)+2.64f*random01(stream);
            int n=min(8,groupSize(3+int(bits(stream)%(lane?4:5)),57.f*cycle+19*axis,stream));
            float arrival=-27+9*random01(stream+10);
            Drive ahead={999.f,0.f};
            float begin=.17f+1.07f*random01(stream+1);
            for(int i=0;i<n;i++){
                unsigned key=bits(stream+i*73);
                arrival+=1.66f+1.08f*random01(key);
                if(i)begin+=.371f+.81f*random01(key+17);
                float temperament=random01(key+43);
                float ramp=2.38f+2.69f*(1-temperament)+.42f*random01(key+7);
                float stop=-14.16f-i*7.04f+.73f*(random01(key+5)-.5f);
                // A cautious driver can take longer to launch. Leave enough
                // time to clear the last crossing before opposing traffic.
                float minimum=(13.f-stop)/(16.19f-begin-ramp*.5f);
                float vmax=max(minimum,flow+4.18f*(temperament-.5f));
                float speed=vmax*clamp(max(arrival-u,u-begin)/ramp,0.f,1.f);
                float distance=stop-roll(arrival-u,vmax,ramp)+roll(u-begin,vmax,ramp);
                float cruise=max(0.f,u-begin-ramp);
                float drift=.87f+random01(key+53);
                distance+=drift*(1-cosf(cruise*.833f));
                speed+=drift*.833f*sinf(cruise*.833f);
                bool patrol=priority&&i==0;
                if(patrol){
                    // The cross traffic clears first. A patrol passes on red,
                    // shortly before the waiting cars receive their green.
                    speed=14.4f;
                    distance=(u+1.03f)*speed;
                }
                // Smoothly limit distance and speed to preserve a moving headway.
                float excess=distance-(ahead.distance-6.13f-.49f*ahead.speed);
                if(excess>-1.52f){
                    float w=clamp(.5f+excess/3.04f,0.f,1.f);
                    distance-=excess*w+1.52f*w*(1-w);
                    speed+=(ahead.speed-speed)*w;
                }
                ahead={distance,speed};
                V heading=f;
                float offset=(lane?5.41f:1.79f)+.312f*(random01(key+39)-.5f);
                bool turn=!parallelWalk(cycle)&&lane&&i==n-1&&n<=6&&bits(stream+96)%3==1;
                V p=f*distance+r*offset;
                if(turn){
                    // The last outer-lane driver slows into a tangent quarter
                    // circle, then accelerates away on the perpendicular road.
                    float radius=5.73f,entry=-offset-radius,arc=.5f*PI*radius;
                    float factor=clamp(5.31f/vmax,.36f,.67f);
                    float d=distance-entry;
                    if(d> -9){
                        float k=clamp((d+9)/9.f,0.f,1.f);
                        d-=(1-factor)*(4.5f*k*k+max(0.f,d));
                        speed*=1-k*(1-factor);
                    }
                    if(d>arc){
                        float x=(d-arc)/factor;
                        float k=clamp(x/17.f,0.f,1.f);
                        d+=(1-factor)*(8.5f*k*k+max(0.f,x-17));
                        speed*=1+k*(1/factor-1);
                    }
                    float a=clamp(d/radius,0.f,PI*.5f);
                    heading=f*cosf(a)+r*sinf(a);
                    p=f*(entry+min(0.f,d)+radius*sinf(a))
                      +r*(offset+radius*(1-cosf(a))+max(0.f,d-arc));
                    distance=entry+d;
                }
                if(p.z<-26||p.z>172||fabsf(p.x)>96)continue;
                roadUsers.push_back({p,heading*speed});
                size_t first=b.a.size(),glassStart=panes.a.size();
                if(!patrol&&bits(key+831)%11==0)
                    hoverRide(b,fx,p,heading,key,t,heading*speed,true);
                else vehicle(b,fx,panes,p,heading,key,speed,t,distance,patrol,turn);
                b.motion(first,heading*speed);
                panes.motion(glassStart,heading*speed);
            }
        }
    }
}
