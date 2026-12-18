void shutter(Batch& b,V top,V right,V front,float width,float height,const Shift& shift){
    float drop=height*(1-shift.gate());
    if(drop<.004f)return;
    V bottom=top-Y*drop;
    b.panel(top-Y*(drop*.5f),right*width,Y*drop,rgb(0x465567),Grill);
    b.panel(bottom+front*.015f+Y*.04f,right*width,Y*.083f,steel,Trim);
    if(drop>.78f){
        V lock=bottom+front*.031f+Y*.39f;
        b.panel(lock,right*.83f,Y*.229f,black,Paint);
        b.panel(lock+front*.012f,right*.704f,Y*.138f,rgb(0x8b7362),Display,
                shift.sinceOpen<0&&shift.sinceOpen>-16?222.f:221.f);
        b.panel(lock+front*.014f+right*.386f,right*.039f,Y*.039f,
                drop>height-.01f?red:amber,Light,1.35f);
    }
}
void storefrontLife(Batch& b,Batch& fx,float t){
    for(auto& shop:shops){
        Shift shift(t,shop.shift);
        V f=shop.forward,r={f.z,0,-f.x};
        shutter(b,shop.center+Y*3.49f-f*1.25f,r,f*(-1),5.39f,3.47f,shift);
        // Staff from the street-facing bays use a service door at the edge
        // of the shop, then join the outbound sidewalk lane.
        if(shop.center.z<0||abs(shop.center.x)>39||shop.center.z>45)continue;
        float clock=min(shift.sinceOpen,shift.untilClose);
        if(clock>-.28f||clock< -77.f)continue;
        bool leaving=shift.untilClose<shift.sinceOpen;
        float age=-clock-.28f;
        float side=shop.center.x>0?1.f:-1.f;
        V exit=f.z!=0?X*side:Z;
        float speed=1.56f+.34f*random01(shop.tenant+77);
        float travel=age*speed;
        V door=shop.center+r*(2.37f*side);
        V p=door-f*(-.15f+min(travel,2.49f))+exit*max(0.f,travel-2.49f);
        V dir=unit(exit*ease(travel/2.49f)-f*(1-ease(travel/2.49f)));
        p=pavement(p,f.z==0);
        V heading=dir*(leaving?1.f:-1.f);
        footTraffic.push_back({p,heading*speed});
        drawWalker(b,fx,p,heading,bits(shop.tenant+873451),t,leaving?travel:-travel,1,speed,0);
    }
    for(int s:{-1,1}){
        V d=lobbyAxis(s);
        shutter(b,entrance(s)+Y*3.29f-d*.13f,{d.z,0,-d.x},d*(-1),4.21f,3.26f,Shift(t));
    }
}
// Store customers, small conversations and the occasional street act.
// Each visit starts behind a lobby wall. Travellers slow before turning
// towards the speaker, then turn back before setting off for the door.
void streetLife(float t){
    for(int s:{-1,1}){
        V d=lobbyAxis(s),r={d.z,0,-d.x},door=entrance(s);
        float phase=t+(s<0?16.4f:36.f)+18.f*random01(eventSeed+71*s);
        float interval=s<0?46.13f:58.73f;
        int round=int(phase/interval);
        unsigned visit=bits(eventSeed+1729*round+61*s);
        float now=fmodf(phase,interval);
        float opening=t-now;
        Shift hours(opening);
        float hour=cityHour(opening);
        float finish=hour+interval/cityDay.secondsPerHour();
        bool lunch=hour>=11&&finish<=15;
        bool evening=hour>=17&&finish<=23;
        bool act=(evening&&visit%3!=0)||(lunch&&visit%4==0);
        static int lastVisit[2]={-1,-1};
        static bool space[2]{};
        int site=s>0;
        V table=door-d*(act?.68f:1.12f)+r*(.54f*s);
        if(cityDay.rebuildCrowd||lastVisit[site]!=round){
            int present=0;
            for(auto& guest:pedestrians)if(lengthXZ(guest.p-table)<2.2f)present++;
            // Decide once per visit, never cancel a performance mid-act.
            space[site]=present<=12;
            lastVisit[site]=round;
        }
        act=act&&space[site];
        bool available=hours.sinceOpen>=0&&hours.untilClose>interval;
        int count=available?min(8,groupSize(act?7:2+int(visit%3),opening+interval*.5f,visit)):0;
        for(int i=0;i<count;i++){
            unsigned key=bits(visit+179*i);
            float start=1.48f*i+.37f*random01(key);
            float end=interval-1.51f*(count-1-i)-.5f;
            float age=now-start,left=end-now;
            if(age<0||left<0)continue;
            float a=act?PI+.15f+(PI-.30f)*(i-1)/max(1,count-2):i*TAU/count+.62f;
            V aim=table+(r*cosf(a)+d*sinf(a))*(act?1.64f:.786f);
            if(act&&i==0)aim=table;
            V other=act&&i==0?d*(-1):unit(table-aim);
            V from=door+d*2.65f+r*((i%2?.32f:-.32f));
            float speed=1.29f+.48f*random01(key+11);
            V offset=aim-from;
            float length=sqrtf(offset.x*offset.x+offset.z*offset.z);
            float eta=length/speed+.34f;
            float u=min(age,left);
            float dist=max(0.f,length-speed*rampDistance(eta-u,.68f));
            float walk=ease((eta-u)/.68f);
            float q=dist/length,bend=4*q*q*(1-q);
            float shift=(i%2?.54f:-.54f);
            V p=from+offset*q+r*(bend*shift);
            V tangent=unit(offset+r*(shift*q*(8-12*q)))*(age<left?1.f:-1.f);
            float attention=ease((u-eta+.17f)/.79f);
            float angle=atan2f(tangent.x,tangent.z);
            angle+=remainderf(atan2f(other.x,other.z)-angle,TAU)*attention;
            float talking=attention*ease((sinf(t*1.8f+key%37)+.14f)*1.21f);
            float photo=act&&i>0&&i%3==1?attention*ease((sinf(.47f*now+i)+.27f)*1.64f):0;
            float cheer=act&&i>0&&i%3!=1?attention*ease((sinf(now*1.31f+.18f*i)-.51f)*2.4f):0;
            walker(p,{sinf(angle),0,cosf(angle)},key,t,age<left?dist:2*length-dist,
                   walk,speed,talking,act&&i==0?attention:0,-1,0,photo,cheer);
        }
        // Staff retreat through the inner door before the grille drops.
        Shift shiftHours(t);
        float closing=min(shiftHours.sinceOpen,shiftHours.untilClose);
        if(closing>0)for(int i:{-1,1}){
            float shift=.216f*sinf(.87f*t+i);
            float exit=1-ease(closing/2.4f);
            V p=door+r*((1.529f*i+shift)*(1-.64f*exit))+d*(1.126f+1.64f*exit)+Y*.057f;
            V look=unit(d*((shiftHours.untilClose<shiftHours.sinceOpen?2*exit:0)-1)+r*(.48f*i));
            walker(p,look,bits(eventSeed+491*s+23*i),t,exit*1.91f,4*exit*(1-exit),1,.5f+.5f*sinf(t*1.6f+i));
        }
        // Through traffic takes a curved path past the group to the shops.
        float period=13.4f+1.29f*s;
        for(int i=0;i<2;i++){
            float phase2=t+5.721f*i+11.69f*s+20;
            float age=fmodf(phase2,period);
            int trip=int(phase2/period);
            for(int k=0;k<9;k++){
                unsigned id=bits(eventSeed+(trip-k)*671+i*29+41*s);
                float speed=1.49f+.34f*random01(id+7);
                float travel=(age+k*period)*speed;
                Shift tripHours(t-age-k*period);
                if(tripHours.sinceOpen<0||tripHours.untilClose<6||random01(id+91)>cityDemand(t-age-k*period))continue;
                if(travel>121)continue;
                auto route=[&](float x){
                    float q=clamp(x/8.57f,0.f,1.f);
                    V p0=door+d*2.57f+r*(s*(i?.33f:-.33f));
                    V p1=door-d*4.46f+r*(s*(i?.33f:-.33f));
                    V p2=i?V{s*17.86f,0,10.14f}:V{s*9.08f,0,17.86f};
                    V p=p0*((1-q)*(1-q))+p1*(2*q*(1-q))+p2*(q*q);
                    float extra=max(0.f,x-8.57f);
                    p=p+(i?X*float(s):Z)*extra;
                    float blend=ease(extra/4.7f);
                    float target=9.64f+.21f*sinf(.39f*x);
                    if(i)p.z+=(target-p.z)*blend;else p.x+=(s*target-p.x)*blend;
                    return pavement(p,!i);
                };
                V p=route(travel);
                V f=unit(route(travel+.13f)-route(travel-.13f));
                walker(p,f,id,t,travel,1,speed,0);
            }
        }
    }
}
