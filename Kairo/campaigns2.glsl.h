R"GLSL(
layout(location=71) uniform int localMinutes;
layout(location=73) uniform vec4 metroCars[32];
layout(location=105) uniform vec4 arrivals[2];
layout(location=107) uniform int currentFPS;
float metroTime(vec2 p,int a,int b){
    float colon=length(vec2(p.x,abs(p.y)-.211));
    return label(196+a/10,p,vec2(-1.49,0),vec2(.98,1.31))
        +label(196+a%10,p,vec2(-.61,0),vec2(.98,1.31))
        +label(196+b/10,p,vec2(.61,0),vec2(.98,1.31))
        +label(196+b%10,p,vec2(1.49,0),vec2(.98,1.31))+ink(colon,.153);
}
// The outer stops follow a clock face. A and B share the central interchange.
vec4 metroMap(vec2 q,bool station,float localAdTime){
    const vec2 stops[23]=vec2[23](
        vec2(13,11),vec2(16,9),vec2(17,6),vec2(16,3),vec2(13,1),vec2(9,.86),
        vec2(5,1),vec2(2,3),vec2(1,6),vec2(2,9),vec2(5,11),vec2(9,11.14),
        vec2(9,6),vec2(3.5,6),vec2(5.9,6),vec2(12.1,6),vec2(14.5,6),
        vec2(9,2.55),vec2(9,4.2),vec2(9,7.8),vec2(9,9.45),vec2(6.5,9.5),vec2(11.5,2.5));
    const int path[28]=int[28](8,13,14,12,15,16,2, 5,17,18,12,19,20,11,
        6,7,13,9,10,21,19, 0,1,16,3,4,22,18);
    const vec3 hue[4]=vec3[4](linkBlue,linkYellow,
        vec3(1.73,.029,.51),vec3(.24,1.62,.51));
    vec2 p=vec2(q.x*18.,station?q.y*16.4-2.2:q.y*12.);
    float aa=clamp(.46*length(fwidth(p)),.036,.146);
    float edge=smoothstep(.0,.6,min(min(p.x,18.-p.x),min(p.y+2.2,14.2-p.y)));
    vec2 grid=abs(fract(p)-.5);
    vec3 image=vec3(.012,.094,.158)*(.39+.57*ink(min(grid.x,grid.y),.056));
    float stopDist=20.;
    int closest=0;
    for(int i=0;i<23;i++){
        float dist=length(p-stops[i]);
        if(dist<stopDist){closest=i;stopDist=dist;}
    }
    vec3 vehicles=vec3(0.);
    vec3 eta=vec3(0.);
    if(station)eta=vec3(1.39)*label(177,p,vec2(1.72,-1.05),vec2(2.18,1.24));
    for(int i=0;i<4;i++){
        float nearest=20.;
        for(int j=0;j<6;j++){
            int k=i*7+j;
            vec2 a=p-stops[path[k]],b=stops[path[k+1]]-stops[path[k]];
            nearest=min(nearest,length(a-b*sat(dot(a,b)/dot(b,b))));
        }
        image+=hue[i]*(.79*(1.-smoothstep(.093-aa,.093+aa,nearest))+.21*exp(-4.*nearest));
        if(nearest<1.){
            for(int n=0;n<8;n++){
                vec4 car=metroCars[i*8+n];
                if(!station){
                    if(n>=2)break;
                    float phase=mod(localAdTime*(1.07+.11*i)+i*1.37+6.*n,12.);
                    float route=6.-abs(phase-6.);
                    car=vec4(floor(route)+smoothstep(.04,.96,fract(route)),phase<6.?1.:-1.,0.,1.);
                }
                int j=min(5,int(car.x)),k=i*7+j;
                vec2 a=stops[path[k]],b=stops[path[k+1]];
                vec2 dir=normalize(b-a)*car.y;
                float gapA=path[k]==12&&i==0?1.12:.52;
                float gapB=path[k+1]==12&&i==0?1.12:.52;
                vec2 alongLine=normalize(b-a);
                vec2 d=p-mix(a+alongLine*gapA,b-alongLine*gapB,car.x-j);
                vec2 side=vec2(dir.y,-dir.x);
                float along=dot(d,dir),across=dot(d,side)-.21;
                float train=length(vec2(along-clamp(along,-.125,.125),across));
                if(car.w<1.){
                    bool start=car.x-j<.5;
                    vec2 at=p-(start?a:b);
                    float outline=length(at)-.55;
                    if(path[start?k:k+1]==12)outline=boxDist(at,vec2(1.08,.57));
                    vehicles+=hue[i]*ink(outline,.117)*(1.-car.w);
                }
                vehicles+=car.w*(hue[i]*exp(-sq(train*5.))+vec3(1.61)*ink(train,.121+aa));
            }
        }
        if(station&&i<2){
            bool forward=arrivals[i].y>0.;
            int direction=i==0?(forward?192:194):(forward?191:193);
            int seconds=int(arrivals[i].x);
            vec2 at=p-vec2(7.41+7.*i,-1.05);
            eta+=hue[i]*label(direction,at,vec2(-3.21,0),vec2(1.13,1.32));
            eta+=hue[i]*(seconds==0?label(195,at,vec2(0),vec2(5.19,1.29)):metroTime(at,seconds/60,seconds%60));
        }
    }
    image+=vehicles;
    vec2 delta=p-stops[closest];
    int glyph=closest<12?178+closest:194+closest;
    vec2 size=vec2(closest>=9&&closest<12?.81:.64,.78);
    float code=label(glyph,delta,vec2(0),size);
    image=mix(image,vec3(.014,.026,.056)+vec3(1.48)*code,1.-smoothstep(.439,.501,stopDist));
    image+=vec3(.21,.39,.56)*ink(stopDist-.473,.076);
    vec2 center=p-vec2(9,6);
    vec3 pair=linkBadge(center+vec2(.53,0),true)+linkBadge(center-vec2(.53,0),false);
    image=mix(image,pair,mask(boxDist(center,vec2(1.025,.49))));
    if(!station)return vec4(image,1.);
    image+=vec3(.46,1.62,1.76)*(label(0,p,vec2(2.82,13.01),vec2(3.91,1.14))
        +label(26,p,vec2(7.51,13.01),vec2(5.18,1.14)));
    float timeInk=metroTime(p-vec2(15.12,13.01),localMinutes/60,localMinutes%60);
    image+=vec3(1.41,1.61,1.73)*timeInk+eta;
    if(currentFPS>0){
        int rate=min(currentFPS,999);
        vec2 digit=vec2(.47,.58);
        float meter=label(217,p,vec2(16.34,11.94),vec2(1.38,.58));
        meter+=label(196+rate%10,p,vec2(15.26,11.94),digit);
        if(rate>=10)meter+=label(196+rate/10%10,p,vec2(14.81,11.94),digit);
        if(rate>=100)meter+=label(196+rate/100,p,vec2(14.36,11.94),digit);
        image+=vec3(.39,.97,1.16)*meter;
    }
    vec3 here=vec3(1.82,1.39,.37);
    image+=here*.72*line(p,vec2(9.9,5.5),vec2(10.67,4.64),.041);
    float badge=mask(boxDist(p-vec2(12.53,4.31),vec2(2.53,.517)));
    image=mix(image,here*(.87-.86*label(176,p,vec2(12.53,4.31),vec2(5.05,.98))),badge);
    return vec4(image,mix(.84,.98,max(badge,mask(p.y))))*edge;
}
vec3 linkFilm(vec2 q,float t){
    // This short route reveal runs independently of the real-time timetable.
    vec2 p=vec2(q.x,(q.y-.232)/.766);
    float zoom=1.+.69*(1.-smoothstep(.13,2.7,t))+.22*smoothstep(9.,12.6,t);
    p=(p-.5)/zoom+.5;
    vec3 c=vec3(.006,.018,.056);
    float wave=length((p-.5)*vec2(1.5,1.))-.39*t;
    vec3 network=metroMap(p,false,t).rgb;
    c+=network*(1.-smoothstep(-.07,.07,wave))*(.79+.86*ink(wave,.123));
    float sweep=p.x-.21*p.y-mod(t*.46,1.62)+.34;
    c+=network*ink(sweep,.105)*.83;
    float title=smoothstep(8.62,9.38,t);
    c=mix(c,vec3(.004,.017,.048),title*.81);
    vec3 mint=vec3(.39,1.74,1.45);
    c+=mint*label(218,q,vec2(.5,.579),vec2(.86,.196))*title;
    c+=vec3(1.83,1.37,.24)*label(219,q,vec2(.5,.398),vec2(.392,.084))*title;
    c+=mint*label(220,q,vec2(.5,.311),vec2(.316,.069))*title;
    return brand(c,q,94,7,t,mint);
}
vec3 axisFilm(vec2 q,float t){
    vec3 ice=vec3(.186,1.24,1.88),sun=vec3(1.89,.664,.214);
    float horizon=q.y-.49+.48*sq(q.x-.18)+.037*sin(.61*t);
    vec3 c=vec3(.018,.014,.092)+flecks(q,24.,t);
    float sea=fbm(vec2(4.*q.x+t*.21,horizon*16.));
    c=mix(c,vec3(.018,.116,.413)+ice*.57*sea,mask(horizon));
    c+=ice*.81*exp(-31.*abs(horizon))+sun*exp(-9.*length(vec2(q.x-.19,horizon)));
    vec2 p=turn(-.46+.21*sin(t*.47))*((q-vec2(.53,.599))*vec2(1.26,1.));
    p*=1.+.158*cos(.7*t);
    vec2 orbit=p*vec2(1.,2.86);
    float d=length(orbit),a=atan(orbit.y,orbit.x)+t*.48;
    vec3 alloy=mix(vec3(.041,.052,.117),vec3(1.34,1.24,1.13),sat(.45-p.x*1.7));
    c=mix(c,alloy,ink(sin(3.*a)*d,.025)*mask(d-.43));
    c=mix(c,alloy*(.56+.44*step(.089,fract(a*5.1))),ink(d-.426,.082));
    c+=sun*ink(d-.419,.019)*step(.29,fract(a*11.));
    c+=ice*ink(d-.458,.014);
    float hub=length(max(abs(p)-vec2(.0,.188),0.));
    c=mix(c,alloy+ice*.63*ink(p.x+.02,.016),mask(hub-.062));
    c+=sun*exp(-39.*length(p-vec2(0,.239)))*2.;
    return brand(c,q,48,38,t,vec3(1.4,1.57,1.77));
}
vec3 heliosFilm(vec2 q,float t){
    vec2 p=(q-vec2(.463+.173*cos(t*.53),.55))*vec2(1.23,1.);
    p*=.76+.333*sin(.548*t);
    float a=atan(p.y,p.x),d=length(p);
    vec3 copper=vec3(1.72,.508,.076);
    float plasma=fbm(vec2(cos(a),sin(a))*(2.+d*4.)+t*.32);
    vec3 c=vec3(.041,.008,.067)+copper*exp(-abs(d-.285)*13.)*(.62+plasma);
    c+=copper*ink(d-.287-.012*sin(a*32.+t*2.),.044);
    c=mix(c,vec3(.019,.007,.039)+.194*plasma*copper,mask(d-.268));
    vec2 lens=turn(t*.719)*p;
    c+=vec3(1.47,1.303,.671)*exp(-71.*length(lens-vec2(.27,0.)))*3.;
    c+=copper*ink(lens.y,.003);
    return brand(c,q,56,34,t,vec3(1.63,.986,.461));
}
vec3 vantaFilm(vec2 q,float t){
    vec2 p=(q-vec2(.487,.554))*vec2(1.32,1.);
    p*=.972+.097*cos(t*1.37);
    vec3 lilac=vec3(1.11,.486,1.65);
    vec3 c=vec3(.042,.008,.091)+lilac*.19*exp(-3.*length(p));
    for(int j=-4;j<=4;j++){
        float k=float(j),beat=sin(4.3*t-.53*k);
        vec2 u=turn(.39*sin(.73*t))*(p-vec2(.088*k,.067*beat));
        float height=.267-.042*abs(k)+.063*beat;
        float d=length(vec2(u.x,max(0.,abs(u.y)-height)));
        vec3 tone=mix(lilac,vec3(.081,1.37,1.51),.5+.5*cos(k+t));
        c+=tone*.51*exp(-25.*d);
        c=mix(c,tone*(.51+.41*sin(96.*u.x))+.52*ink(d-.024,.009),mask(d-.032));
    }
    c+=vec3(1.47)*emblem(3,p*1.37);
    return brand(c,q,51,32,t,vec3(1.51,1.27,1.73));
}
vec3 seaNettle(vec2 p,float t){
    vec3 gold=vec3(1.82,.492,.086),rose=vec3(1.41,.072,.228),pearl=vec3(1.69,1.24,.94);
    float pulse=.5+.5*sin(t*2.34+.39*sin(t*2.34));
    float width=.313-.071*pulse;
    float stretch=.204+.071*pulse;
    vec2 cap=vec2(p.x/width,p.y/stretch);
    float radius=length(cap);
    float angle=asin(clamp(cap.x,-1.,1.));
    float rim=cap.y+.34*sqrt(sat(1.-cap.x*cap.x))+.037*cos(23.*angle+.42*t);
    vec3 c=rose*.21*exp(-4.*radius*radius);
    if(p.y<.048){
        // The contraction travels down the trailing arms with a delay.
        float u=-p.y;
        for(int j=-7;j<=7;j++){
            float k=float(j),phase=k*2.47-t*2.34+7.*u;
            float drift=u*(.28*sin(6.*u-t+k*.26)+.39*cos(1.9*t-4.*u));
            float x=p.x-drift-k*.042*(1.-.22*pulse)*exp(-1.26*u);
            x+=.019*sin(14.*u+phase)+u*.057*cos(22.*u+phase);
            float fade=(1.-smoothstep(.25+.14*cos(k*4.),.65+.13*sin(k*2.),u))*smoothstep(-.03,.04,u);
            if(abs(j)<4){
                float ruffle=x+.016*sin(84.*u+phase+4.*sin(22.*u+k));
                float flutter=.012+.012*sq(cos(46.*u+phase));
                float lace=ink(abs(ruffle)-flutter,.009);
                c+=mix(rose,gold,.5+.46*sin(phase))*(.32*lace+.26*ink(x,.043))*fade;
            }
            c+=pearl*ink(x,.005-.003*sat(u))*fade*.71;
        }
    }
    if(radius<1.06&&rim>-.13){
        float z=sqrt(sat(1.-dot(cap,cap)));
        float arc=atan(cap.x,z+.031);
        float ribs=cos(24.*arc+.57*sin(7.*cap.y+.69*t)+t*.49);
        float veins=ink(ribs-.83,.24);
        float tissue=fbm(vec2(arc*6.,cap.y*4.-.28*t));
        float rimLight=ink(rim,.091)+ink(radius-.981,.054);
        float heart=exp(-4.1*dot(cap-vec2(0,.133),cap-vec2(0,.133)));
        vec3 body=mix(rose,gold,tissue)*(.29+.34*ribs*ribs+.81*heart+.29*veins);
        body+=pearl*(.53*pow(1.-z,2.)+.91*rimLight+.32*veins)*(.21+tissue);
        body+=pearl*flecks(vec2(arc,cap.y),12.,t*.23)*.74;
        c+=body*smoothstep(-.11,.014,rim)*(1.-smoothstep(.991,1.026,radius));
    }
    return c;
}
vec3 tideFilm(vec2 q,float t){
    vec2 p=vec2(q.x*1.33,q.y);
    float depth=1.-q.y;
    vec3 teal=vec3(.019,1.03,.96);
    float shaft=(p.x-.31)/(1.+depth*1.31);
    float rays=fbm(vec2(shaft*9.+.42*t,depth*.58+.21*t));
    float surface=fbm(vec2(p.x*8.+.27*t,depth*41.+t*.28));
    vec3 c=mix(vec3(.002,.008,.059),vec3(.003,.271,.354),pow(q.y,2.));
    c+=teal*exp(-3.7*depth)*(.29*surface+1.74*pow(rays,3.));
    c+=vec3(.49,1.29,1.61)*exp(-14.*depth)*ink(surface-.62,.148);
    c+=teal*.21*flecks(p+vec2(.017,-.039)*t,24.,.3*t);
    vec2 farBell=turn(.37)*(p-vec2(.23+.08*cos(t*.54),.33+.021*t+.03*sin(2.24*t)));
    c+=seaNettle(farBell*2.73,t+.68)*vec3(.31,.47,.61);
    vec2 bell=turn(.39+.22*sin(.63*t))*(p-vec2(.84+.063*sin(.54*t),.594+.056*sin(1.17*t)+.032*sin(t*2.34)));
    c+=seaNettle(bell*(.93+.09*cos(.71*t)),t);
    c*=.16+.84*smoothstep(.03,.36,q.y);
    c+=vec3(1.23,1.89,1.69)*label(96,q,vec2(.411,.167),vec2(.707,.143));
    return c+vec3(1.86,.667,.246)*label(27,q,vec2(.183,.064),vec2(.233,.063));
}
)GLSL"
