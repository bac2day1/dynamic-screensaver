// Seconds since the west/south terminal departure. Five 24 s dwells
// plus three 150 s and three 110 s runs make a 15 minute one-way trip.
struct MetroSchedule{
    static constexpr int arrival[]={0,150,324,498,632,766,900};
    static constexpr int dwell=24,turnaround=60,leg=arrival[6]+turnaround;
    static constexpr int trains=8,spacing=2*leg/trains;
    static constexpr int inbound=leg+arrival[6]-arrival[3]-dwell;
    static_assert((inbound-arrival[3])%spacing==120);
    float cars[4][trains][4]{};
    float eta[2][4]{};

    explicit MetroSchedule(float seconds){
        constexpr int offset[]={0,60,37,91};
        for(int line=0;line<4;line++){
            float clock=seconds+arrival[3]-offset[line];
            for(int i=0;i<trains;i++){
                float phase=fmodf(clock+i*spacing,2.f*leg);
                bool forward=phase<leg;
                // Mirror the same timetable for the return journey.
                float t=forward?phase:leg+arrival[6]-phase;
                int stop=0;
                while(stop<6&&t>=arrival[stop+1])++stop;
                float depart=float(arrival[stop]+(stop?dwell:0));
                bool waiting=forward ? stop==6||(stop>0&&t<depart)
                                     : t<=0||(stop>0&&stop<6&&t>arrival[stop]&&t<=depart);
                float u=waiting||stop==6?0.f:max(0.f,t-depart)/(arrival[stop+1]-depart);
                // Integrate a smooth acceleration ramp at each end of the run.
                constexpr float ramp=.17f;
                float edge=min(u,1.f-u);
                float progress=rampDistance(edge,ramp)/(1.f-ramp);
                auto& car=cars[line][i];
                car[0]=stop+(u>.5f?1.f-progress:progress);
                car[1]=forward?1.f:-1.f;
                car[2]=waiting?1.f:0.f;
                car[3]=ease(edge/.052f);
            }
            if(line<2){
                // Only the blue and yellow lines call at the central hub.
                float since=fmodf(clock-arrival[3]+spacing,spacing);
                bool returnTrip=since>=spacing/2;
                if(returnTrip)since-=spacing/2;
                bool boarding=since<dwell;
                eta[line][0]=boarding?0.f:ceilf(spacing/2-since);
                eta[line][1]=(boarding!=returnTrip)?1.f:-1.f;
            }
        }
    }
};
