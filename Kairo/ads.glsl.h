R"GLSL(
in vec2 uv;
in vec3 P,N,C;
flat in int kind;
flat in float id;
in vec2 shutter;
layout(location=0) out vec4 pixel;
layout(location=1) out vec2 velocity;
float boxDist(vec2 p,vec2 s){return max(abs(p.x)-s.x,abs(p.y)-s.y);}
vec3 lettering(int index,vec2 q,vec2 center,vec2 size){
    vec2 p=(q-center)/size;
    vec2 at=(vec2(index%8,index/8)+.5+clamp(p,-.499,.499))/vec2(8,32);
    float mip=log2(max(length(dFdx(q/size)*vec2(512,128)),length(dFdy(q/size)*vec2(512,128))));
    vec3 k=textureLod(letters,at,clamp(mip-.42,0.,4.)).rgb;
    return k*(1.-step(.5,max(abs(p.x),abs(p.y))));
}
float label(int index,vec2 q,vec2 center,vec2 size){
    return lettering(index,q,center,size).r;
}
float ring(vec2 p,float radius,float thick){return 1.-smoothstep(thick,thick+.004,abs(length(p)-radius));}
)GLSL"
#include "portrait.glsl.h"
#include "orbits.glsl.h"
#include "films.glsl.h"
#include "brands.glsl.h"
#include "commercials.glsl.h"
#include "products.glsl.h"
#include "campaigns.glsl.h"
#include "campaigns2.glsl.h"
R"GLSL(
vec3 advert(int design,vec2 q,float t){
    if(design==0)return sunset(q,t);
    if(design==1)return orbital(q,t);
    if(design==2)return pursuit(q,t);
    if(design==3)return irisFilm(q,t);
    if(design==4)return koiFilm(q,t);
    if(design==5)return bloomFilm(q,t);
    if(design==6)return radio(q,t);
    if(design==7)return chronoSpot(q,t);
    if(design==8)return blueZero(q,t);
    if(design==9)return parfum(q,t);
    if(design==10)return getaway(q,t);
    if(design==11)return arcadeFilm(q,t);
    if(design==12)return echoSpot(q,t);
    if(design==13)return summitSpot(q,t);
    if(design==14)return prismSpot(q,t);
    if(design==15)return nexaSpot(q,t);
    if(design==16)return firepotFilm(q,t);
    if(design==17)return ryftFilm(q,t);
    if(design==18)return lyraFilm(q,t);
    if(design==19)return teaFilm(q,t);
    if(design==20)return linkFilm(q,t);
    if(design==21)return axisFilm(q,t);
    if(design==22)return heliosFilm(q,t);
    if(design==23)return vantaFilm(q,t);
    return tideFilm(q,t);
}
vec3 display(){
    vec2 q=uv;
    int i=int(id);
    if(i<0)return storefront((-i-1)%256,q,i<=-257);
    if(i>=200){
        float column=clamp(floor(6.*uv.x),0.,5.);
        float digit=mod(floor((id-200.)/pow(10.,5.-column)),10.);
        float ink=label(36,vec2((12.+48.*(fract(uv.x*6.)+digit))/512.,uv.y),vec2(.5),vec2(1.,.79));
        return C*(1.-.98*ink)+.006;
    }
    if(i>=100){
        int j=i-100;
        // Twenty-four panels move through twenty-five campaigns. Begin each
        // wipe only after the next panel has released the incoming title.
        const int reel[25]=int[25](0,11,17,10,19,8,22,16,4,14,1,7,13,20,6,2,21,9,12,15,23,24,5,18,3);
        int lane=(7*j)%24;
        float duration=12.6;
        float clock=T+.49*float(lane)-5.7;
        int slot=int(floor(clock/duration));
        float local=mod(clock,duration);
        int current=(lane+slot+25)%25;
        int passes=local<.48?2:1;
        vec3 films[2];
        for(int k=0;k<passes;k++)
            films[k]=advert(reel[(current+25-k)%25],q,local+duration*k);
        vec3 ad=films[0];
        if(passes==2){
            float edge=local*2.61-.117-q.x+.102*(q.y-.5);
            edge+=.035*(hash(vec2(floor(q.y*86.),float(slot)))-.5);
            ad=mix(films[1],ad,smoothstep(-.041,.041,edge));
            ad+=vec3(.71,1.21,1.67)*ink(edge,.018);
        }
        float scan=1.-smoothstep(.9,3.14,361.*fwidth(q.y));
        return ad*(.945+.055*scan*cos(361.*q.y))*(.92+.18*day());
    }
    float letters=label(i,q,vec2(.5),vec2(.934,.743));
    if((i%3)==0)return C*(.078+1.32*(1.-letters))+.007;
    return vec3(.014,.013,.027)+C*(.03+2.71*letters)+letters*.147;
}
)GLSL"
