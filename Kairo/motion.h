// Unwrap the local minute hand so midnight never rewinds a trip in progress.
float liveCityTime(double localSeconds,double expected){
    double phase=fmod(localSeconds,3600.);
    double cycles=max(0.,round((expected-phase)/3600.));
    return float(phase+cycles*3600.);
}
// The host can change the calendar without changing the time base for
// walking, vehicles, camera movement, signals or the real Metro timetable.
struct CityDay{
    int milliseconds=3600000;
    double offset=0;
    bool rebuildCrowd=false;
    void align(int duration,double localSeconds,float motionTime){
        double nextOffset=round((localSeconds-motionTime)/3600.)*3600.;
        if(milliseconds!=duration||fmod((nextOffset-offset)*1000.,duration)!=0)
            rebuildCrowd=true;
        milliseconds=duration;
        offset=nextOffset;
    }
    float secondsPerHour() const{return milliseconds/24000.f;}
    float hour(float t) const{
        double day=(offset+t)*1000./milliseconds;
        return float((day-floor(day))*24.);
    }
};
static CityDay cityDay;
float cityHour(float t){return cityDay.hour(t);}
// Sample demand when a trip reaches the district, never change the size
// of a group already in view.
float cityDemand(float t){
    float hour=cityHour(t);
    auto window=[&](float start,float end){
        constexpr float shoulder=.24f;
        return ease((hour-start+shoulder)/shoulder)*ease((end+shoulder-hour)/shoulder);
    };
    float rush=window(8,10)+window(11.75f,13.5f)+window(17,21);
    return .81f+.61f*rush-.69f*window(.5f,6);
}
int groupSize(int usual,float t,unsigned key){
    return int(usual*cityDemand(t)+random01(key+481));
}
// Protected parallel phases alternate with all-walk cycles. Never feed a
// turning driver into an enabled crossing, including the patrol shortcut.
bool parallelWalk(int cycle){return cycle%3==1||cycle%3==-2;}
float walkStart(int cycle,bool alongZ){
    return cycle*57.f+(parallelWalk(cycle)?(alongZ?0.f:19.f):38.f);
}
bool walkSignal(float t,bool alongZ){
    int cycle=int(floorf(t/57.f));
    float age=t-walkStart(cycle,alongZ);
    return age>=0&&age<14;
}
// Each shop has a short staff-only interval on both sides of trading hours.
struct Shift{
    float sinceOpen,untilClose;
    explicit Shift(float t,int circuit=0){
        float hour=cityHour(t);
        if(hour<4)hour+=24;
        float seconds=cityDay.secondsPerHour();
        sinceOpen=((hour-8)-(circuit?19.f*(circuit-1)/150.f:0))*seconds;
        untilClose=((24-hour)-(circuit?36.f*(circuit-1)/150.f:0))*seconds;
    }
    float gate() const{return ease((min(sinceOpen,untilClose)+5.f)/5.f);}
    float power() const{return ease((min(sinceOpen,untilClose)+10.f)/3.f);}
};
#include "portrait.h"
#include "weather.h"
#include "people.h"
#include "streetlife.h"
#include "traffic.h"
#include "rail.h"
#include "express.h"
#include "transit.h"
#include "airlanes.h"
#include "projection.h"
#include "spectacle.h"
#include "plaza.h"
#include "localshows.h"
void animate(Batch& b,Batch& fx,Batch& panes,CrowdMeshes& meshes,float t){
    // A new calendar changes which trips exist. Never carry unmatched
    // walkers or their old reservations into the replacement population.
    if(cityDay.rebuildCrowd)tracks.clear();
    traffic(b,fx,panes,t);
    crowd(t);
    streetLife(t);
    storefrontLife(b,fx,t);
    plazaLife(b,fx,t);
    localShows(b,fx,t);
    sidewalkTraffic(b,fx,t,true);
    passers(meshes,t);
    petals(b,t);
    transit(b,fx,t);
    highTransit(b,fx,t);
    expressPods(b,panes,t);
    projection(fx,t);
    skyEvents(b,fx,t);
    sidewalkTraffic(b,fx,t,false);
    cityDay.rebuildCrowd=false;
    downpour(fx,t);
}
