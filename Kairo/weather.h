float rainfall(float t){
    return ease((cosf(.022f*t+1.57f)+.15f*sinf(.057f*t)-.69f)/.30f);
}
void downpour(Batch& fx,float t){
    float rain=rainfall(t);
    if(rain<=0)return;
    // Drops live in the street volume, so cars, canopies, people and
    // buildings occlude them. Their streaks follow the wind and fall speed.
    float wind=.84f+.46f*sinf(t*.37f);
    for(int i=0;i<8400;i++){
        unsigned key=bits(i+eventSeed);
        float depth=random01(key+1);
        float z=-21.8f+depth*depth*61.f;
        float speed=7.6f+4.3f*random01(key+4);
        float height=min(45.f,6.2f+1.63f*(z+22));
        float drop=t*speed+random01(key+17)*height;
        int turn=int(floorf(drop/height));
        float y=height-(drop-height*turn);
        float x=(random01(key+turn*397)-.5f)*min(92.f,5.56f*(z+24))-1.7f;
        x+=wind*(height-y)/speed;
        if(y<3.2f&&abs(x)>14&&abs(z+13.76f)<3.1f&&abs(x)<21)continue;
        float w=.009f+.013f*random01(key+71);
        V tint=x<0?rgb(0x9bdcff):rgb(0xffbdd5);
        float glow=(.48f+.54f*random01(key+84))*rain;
        V p={x,y,z};
        float exposure=.021f+.013f*random01(key+47);
        fx.panel(p,X*w,V{wind,-speed,.21f}*exposure,tint,Raindrop,glow);
        if(y<.17f&&abs(x)<7.62f&&z<16){
            fx.panel({x,.027f,z},X*.083f,Y*.063f,white,29,glow*.69f);
        }
    }
}
// Sample recent rain so a random start or a capture has the same residual
// water as a continuous session. Sunlit roads lose moisture more quickly.
float roadMoisture(float t){
    float day=ease((.24f-cosf(cityHour(t)*PI/12.f))/.67f);
    float dryingTime=67.f-29.f*day;
    float moisture=0;
    for(int i=0;i<17;i++){
        float u=i/17.f;
        float at=t-u*dryingTime;
        moisture=max(moisture,rainfall(at)*(1-ease(u)));
    }
    return moisture;
}
// These shallow patches share their world coordinates with asphalt().
float waterAt(V p){
    float m=sinf(.87f*p.x+.37f*p.z)+cosf(.45f*p.x-.92f*p.z)+.48f*sinf(p.z*1.68f+p.x);
    return ease((m-.63f)*1.18f);
}
void tyreWater(Batch& fx,V p,V axis,float rear,float speed,float t,unsigned key){
    if(speed<2.6f||p.z>16||abs(p.x)>23)return;
    V right={axis.z,0,-axis.x};
    float wet=roadMoisture(t);
    if(wet<.23f)return;
    for(float side:{-1.f,1.f})for(int i=0;i<31;i++){
        unsigned id=bits(key+173*i+int(side));
        float age=fmodf(t*1.86f+random01(id),1.f)/1.86f;
        float z=(i%3==1?rear:-rear)-age*speed;
        float flood=waterAt(p+axis*z+right*(side*.89f))*wet;
        if(flood<.07f)continue;
        float vy=(1.26f+1.58f*random01(id+27))*min(1.f,speed*.098f)*sqrtf(flood);
        float h=.037f+age*(vy-4.905f*age);
        if(h<.015f)continue;
        float vx=side*(.37f+2.63f*random01(id+3));
        V a={side*.894f+age*vx,h,z+age*speed*.121f};
        V v={vx,vy-9.81f*age,speed*.121f};
        float w=(.007f+.016f*random01(id+44))*flood;
        fx.panel(a,(X+Z*.62f)*w,v*.023f+Y*.021f,white,29,flood);
    }
}
void petals(Batch& b,float t){
    // Distinct gusts and release times for each canopy. Each petal
    // tumbles around its stem, rests on the ground, then shrinks away.
    for(int side:{-1,1})for(int tree=0;tree<5;tree++){
        const V roots[]={{16.41f,5.97f,8.18f},{11.41f,4.76f,18.3f},{11.41f,5.21f,31.7f},
                       {23.61f,7.37f,-8.51f},{39.81f,6.37f,8.16f}};
        V origin=roots[tree];origin.x*=side;
        unsigned seed=bits(eventSeed+315*side+tree);
        float period=26.41f+random01(seed)*46;
        float time=t+random01(seed+3)*period;
        for(int j=0;j<23;j++){
            float clock=time+4.89f*random01(seed+37*j);
            int gust=int(clock/period);
            unsigned id=bits(seed+gust*213+j);
            float age=clock-period*gust;
            float fall=6.71f+random01(id)*5.47f;
            if(age>fall+8||j>8+int(bits(seed+gust*213)%15))continue;
            float u=min(age,fall),settle=ease((age-fall+.659f)/.659f);
            float phase=random01(id+2)*TAU;
            V p=origin+radial(phase)*(1.18f+random01(id+9));
            p.x+=.143f*u+.32f*sinf(phase+u*1.94f);
            p.z+=.51f*sinf(.98f*u+phase);
            p.y=.018f+(1-u/fall)*(p.y+.176f*sinf(u*3.84f));
            if((p.x-origin.x)*(p.x-origin.x)+(p.z-origin.z)*(p.z-origin.z)<1.39f)p.y=max(p.y,.658f);
            float size=.048f*(1-ease((age-fall-5)/3))*ease(age/.47f);
            float angle=phase+u*1.76f;
            V a=radial(angle)*size;
            float tilt=(1-settle)*(u*4.13f+phase);
            V d=(cross(Y,radial(angle))*cosf(tilt)+Y*sinf(tilt))*(size*.582f);
            V tint=canopyTint(side,tree)*(.88f+.69f*random01(id+11));
            b.quad(p-a,p-d,p+a,p+d,tint,17,.97f);
        }
    }
}
