R"GLSL(
// Product spots use the same locally drawn type as the storefronts.
vec3 brand(vec3 c,vec2 q,int word,int sub,float t,vec3 tint){
    float on=smoothstep(.03,.69,t);
    float x=.5-.42*sq(1.-on);
    if(word>=48){
        int n=word-48;
        if(n==1||n==8||n==44){
            vec2 p=(q-vec2(.128,.163))*vec2(5.83,4.18);
            c*=.27+.73*smoothstep(.09,.42,q.y+.24*q.x);
            c+=tint*emblem(n,p)*on;
            c+=tint*label(word,q,vec2(n==1?.424:.509,.187),vec2(n==1?.38:.55,.121))*on;
            return c+tint*label(sub,q,vec2(.363,.092),vec2(.264,.053))*on;
        }
        if(n==4||n==13||n==46){
            vec2 p=vec2(q.x-.16*q.y,q.y);
            float band=mask(abs(p.y-.134)-.086)*mask(abs(p.x-.49)-.402);
            float print=label(word,p,vec2(.423,.134),vec2(.577,.16));
            print+=label(sub,p,vec2(.79,.134),vec2(.153,.067));
            return mix(c,tint*(1.-.96*print),band*on);
        }
        if(n==45||n==6){
            float badge=mask(boxDist(q-vec2(.5,.121),vec2(.414,.091))-.021);
            c=mix(c,n==45?vec3(.27,.007,.029):vec3(.12,.016,.287),badge*on);
            c+=tint*emblem(n,(q-vec2(.192,.121))*vec2(6.61,5.13))*on;
            return c+tint*label(word,q,vec2(.577,.124),vec2(.586,.153))*on;
        }
    }
    c*=1.-.71*(1.-smoothstep(.11,.283,q.y));
    c+=tint*label(word,q,vec2(x,.151),vec2(.612,.13))*on;
    c+=tint*label(sub,q,vec2(1.-x,.053),vec2(.31,.041))*on*.85;
    return c;
}
vec3 chronoSpot(vec2 q,float t){
    vec2 p=(q-vec2(.5+.173*cos(t*.641),.6))*vec2(1.36,1.);
    float cut=smoothstep(3.27,3.92,t)*(1.-smoothstep(7.64,8.32,t));
    p=turn(.37*sin(t*.49)-.24)*p;
    p.x*=1.11+.25*sin(t*.961);
    p*=.983-.481*cut+.087*sin(.51*t);
    p.y-=.117*cut;
    float a=atan(p.y,p.x),r=length(p),spec=a-1.53*t;
    vec3 gold=vec3(1.4,.832,.32),ivory=vec3(1.61,1.31,.821);
    vec3 c=vec3(.027,.006,.016)+gold*(.087*exp(-3.*r)+.31*flecks(p+.016*t,29.,t));
    float brdf=.09+.406*sq(cos(spec))+.99*pow(abs(cos(spec*2.)),21.);
    if(abs(p.x)<.202){
        float link=fract(p.y*15.+.5*step(.092,abs(p.x)));
        c=gold*brdf*(.107+.66*pow(abs(sin(17.*p.x)),3.))*(.24+.76*smoothstep(0.,.14,link));
        c+=ivory*.451*ink(link-.144,.092);
    }
    if(r<.426){
        c=gold*brdf*(.732+.236*sin(334.*r));
        c+=ivory*ring(p,.409,.004);
        c*=1.-.74*ring(p,.373,.004);
        if(r<.348){
            c=vec3(.012,.053,.078)*(.73+.517*cos(a+.94*t)+.13*cos(467.*r));
            float ticks=fract(a*60./(2.*PI)+.5)-.5;
            float hr=fract(a*12./(2.*PI)+.5)-.5;
            c+=gold*(ink(ticks,.119)*ring(p,.327,.009)+1.14*ink(hr,.095)*ring(p,.301,.031));
            for(int i=0;i<3;i++){
                vec2 d=p-vec2(float(i-1)*.147,i==1?-.154:0.);
                c+=gold*(ring(d,.076,.003)+ring(d,.062,.002)*.38);
                c+=ivory*.67*line(d,vec2(0),turn(-t*(1.+i))*vec2(.057,0),.002);
            }
            c+=ivory*label(31,p,vec2(0,.164),vec2(.19,.049));
            c+=gold*line(p,vec2(0),turn(-.21*t+1.41)*vec2(.184,0),.013);
            c+=ivory*line(p,vec2(0),turn(.27*t-.436)*vec2(.273,0),.007);
            c+=vec3(1.9,.093,.041)*line(p,vec2(0),turn(-1.173*t)*vec2(.291,0),.003);
            c+=ivory*mask(r-.021);
            c+=vec3(.247,.41,.62)*ink(p.x+.42*p.y-.34*sin(t*1.56),.068)*.6;
        }
    }
    return brand(c,q,31,39,t,ivory);
}
vec3 fizz(vec2 p,float t){
    vec2 cell=p*vec2(1.,.79)-vec2(.11*sin(p.y+t),t);
    float k=hash(floor(cell));
    vec2 u=(fract(cell)-.5+.23*vec2(sin(k*81.),cos(k*53.)))*vec2(1.,1.26);
    float r=length(u)/(.025+.212*k*k);
    return vec3(.57,1.19,1.57)*step(.43,k)*(ink(r-.87,.16)*(.27-u.y)
        +1.6*exp(-46.*sq(r-.66))*smoothstep(.28,.93,dot(normalize(u),vec2(-.67,.74))));
}
vec3 blueZero(vec2 q,float t){
    vec3 lime=vec3(.752,1.52,.026),ice=vec3(.62,1.52,1.91);
    vec2 p=(q-vec2(.68+.023*sin(.67*t),.54+.058*sin(1.18*t)))*vec2(1.32,1.);
    p*=1.058+.069*cos(t*.86);
    vec3 c=vec3(.003,.009,.074)+vec3(.013,.236,.56)*exp(-3.*length(p-vec2(.11,.26)));
    c+=ice*.14*exp(-sq((p.y+.422)/.043)-sq(p.x/.31));
    c+=.29*fizz(p*7.,t*.56)+.19*fizz(p*16.,t*.95);
    // Ripples travel around the edible membrane. Its surface bends both the
    // suspended citrus and the reflections of the two long studio lights.
    float a=atan(p.y,p.x);
    float radius=.364+.013*sin(3.*a+2.*t)+.009*sin(5.*a-1.54*t)+.019*cos(2.*a+t);
    float d=length(p)/radius;
    vec2 slope=vec2(-p.y,p.x)*(.039*cos(3.*a+2.*t)+.045*cos(5.*a-1.54*t)-.038*sin(2.*a+t));
    vec3 n=normalize(vec3(p/radius-slope*sq(d/radius),sqrt(sat(1.-d*d))));
    vec3 ray=refract(vec3(0,0,-1),n,.748);
    vec3 env=reflect(vec3(0,0,-1),n);
    vec2 u=p+ray.xy*.31;
    float caustic=fbm(8.*u+t*.32+1.9*ray.xy);
    vec3 liquid=mix(vec3(.004,.025,.26),vec3(.004,.81,1.38),sat(.41-n.y*.57+.34*env.x));
    liquid*=.28+1.43*caustic;
    liquid+=ice*ink(caustic-.53,.058)*.24;
    vec2 slice=turn(.49*t)*(u-vec2(.039*sin(t),.036*cos(t)));
    slice.x*=1.17+.21*cos(t);
    float r=length(slice)/.166;
    float angle=atan(slice.y,slice.x);
    float grain=noise2(113.*slice)+.37*noise2(vec2(angle*44.,r*9.));
    float juice=ink(sin(5.*angle)*r,.069)+ink(r-.913,.049);
    vec3 fruit=lime*(.22+.59*grain+.32*ink(r-.75,.32));
    fruit=mix(fruit,vec3(1.44,1.72,.78),sat(juice));
    fruit=mix(fruit,vec3(.075,.41,.016)*(.24+grain),smoothstep(.92,.97,r));
    liquid=mix(liquid,fruit,1.-smoothstep(1.,1.03,r));
    liquid+=lime*.22*exp(-3.*r)+.54*fizz(29.*u,t*1.37)+.34*fizz(53.*u,t*2.);
    float boxLight=ink(env.y-.67+.19*env.x,.133)*smoothstep(-.11,.29,env.z);
    float rim=pow(1.-n.z,2.);
    liquid+=ice*(1.36*boxLight+.93*ink(env.x+.84,.082)*sat(env.y+.68)
        +.531*ink(env.z+.52,.17)+rim*1.37);
    liquid+=lime*ink(env.y+.81,.103)*sat(-env.x+.17);
    c=mix(c,liquid,1.-smoothstep(.992,1.005,d));
    c+=ice*1.7*exp(-73.*length(p-vec2(-.249,.247)*radius/.364));
    for(int j=0;j<9;j++){
        float k=float(j),phase=2.41*k+t*(.31+.06*sin(k));
        vec2 b=(p-vec2(cos(phase),sin(phase))*(.474+.057*sin(t*2.+k)))/(.024+.043*sq(cos(k)));
        float z=sqrt(sat(1.-dot(b,b)));
        vec3 shine=ice*(.05+.78*pow(1.-z,2.)+1.6*exp(-21.*dot(b-vec2(-.42,.57),b-vec2(-.42,.57))));
        c=mix(c,shine+lime*.48*sq(min(0.,b.y)),mask(length(b)-1.));
    }
    c*=.12+.88*smoothstep(.32,.452,q.x);
    vec2 title=vec2(q.x-.09*(q.y-.5),q.y);
    c+=vec3(1.76)*label(46,title,vec2(.211,.561),vec2(.348,.179));
    c+=lime*label(34,title,vec2(.211,.397),vec2(.348,.147));
    return c;
}
vec3 parfum(vec2 q,float t){
    vec2 p=(q-vec2(.5,.526))*vec2(1.36,1.);
    p=turn(.091*sin(t*1.42))*p*(.937+.139*cos(t*.916));
    vec3 silk=vec3(1.52,.294,.319),gold=vec3(1.46,.917,.386),hot=vec3(1.73,1.35,.917);
    float veil=sin(p.x*8.+t+3.6*fbm(p*3.+vec2(.12*t,0)));
    vec3 c=silk*(.12+.39*sq(veil))*(.49+.58*q.y)+.61*gold*exp(-length(p)*4.);
    c+=gold*flecks(p+.057*t,38.,t)*.62;
    float y=p.y+.069;
    float width=(.191+.061*abs(cos(t*.864)))*(.61+.39*sqrt(sat(1.-sq(y/.259))));
    float x=p.x/width;
    if(abs(x)<1.&&abs(y)<.259){
        float a=asin(x);
        float f=fract(a*3.26+t*.73);
        float edge=pow(abs(x),5.)+pow(abs(y/.259),11.);
        float glow=.23+.75*sq(cos(3.73*a+f*.53+t));
        c=mix(vec3(.178,.005,.054),silk,glow)*(.31+1.29*sat(-2.4*y+.39));
        c+=hot*(edge*.43+ink(f-.53,.122)*.24+ink(x-.63,.057)*.632);
        if(abs(y)<.116&&abs(x)<.72){
            c=vec3(.071,.014,.037)*(.83+.41*x);
            c+=gold*label(4,vec2(x,y),vec2(0),vec2(1.202,.079));
            c+=gold*ink(boxDist(vec2(x,y*5.),vec2(.67,.518)),.024);
        }
    }
    if(abs(p.x)<.076&&p.y>.173&&p.y<.311)c=gold*(.16+1.23*sq(cos(p.x*34.+t)));
    if(abs(p.x)<.133&&p.y>.272&&p.y<.407){
        c=gold*(.08+.83*sq(sin(floor(p.x*49.)*.61+t)));
        c+=hot*ink(p.y-.392,.007);
    }
    c+=hot*exp(-49.*length(p-vec2(.12*cos(t*1.96),.392)));
    return brand(c,q,4,42,t,hot);
}
// Intersect the camera ray with swept, ellipsoidal sections of the orbiter.
void airframe(vec3 eyePos,vec3 ray,vec3 center,vec3 size,float sweep,int part,
              inout float distanceToHull,inout vec3 normal,inout int surfaceId){
    vec3 o=eyePos-center,v=ray;
    o.x+=sweep*o.z;v.x+=sweep*v.z;
    o/=size;v/=size;
    float a=dot(v,v),b=dot(o,v),h=b*b-a*(dot(o,o)-1.);
    float hit=(-b-sqrt(max(h,0.)))/a;
    if(h>0.&&hit<distanceToHull){
        distanceToHull=hit;
        vec3 n=(o+v*hit)/size;
        n.z+=sweep*n.x;
        normal=normalize(n);
        surfaceId=part;
    }
}
vec3 getaway(vec2 q,float t){
    vec3 sun=vec3(1.84,.693,.213),ice=vec3(.16,1.48,2.37);
    vec2 p=(q-.5)*vec2(1.33,1.);
    float horizon=p.y+.035+.39*sq(p.x+.24)+.109*p.x+.062*cos(.48*t);
    vec2 flare=p-vec2(.384-.035*t,.142+.072*cos(.47*t));
    vec3 c=mix(vec3(.016,.112,.36),vec3(.003,.005,.029),smoothstep(.0,.4,horizon));
    c+=flecks(p,42.,t*.13)*vec3(.17,.22,.38)*smoothstep(.12,.39,horizon);
    if(horizon<.067){
        float depth=max(.0,.054-horizon);
        vec2 u=vec2((p.x+t*.111)*(2.+depth*3.),2.1*sqrt(depth)+.09*t);
        float weather=fbm(4.*u+fbm(7.*u));
        float storm=fbm(14.*u+weather);
        float city=noise2(122.*u);
        vec3 sea=mix(vec3(.009,.019,.067),vec3(.019,.122,.275),storm);
        sea+=sun*smoothstep(.62,.98,city)*smoothstep(.41,.67,weather)*1.36;
        vec3 clouds=mix(vec3(.035,.048,.122),vec3(.439,.568,.76),storm);
        clouds+=sun*pow(storm,4.)*exp(-2.*depth);
        vec3 earth=mix(sea,clouds,smoothstep(.44,.68,weather+.12*storm));
        c=mix(c,earth,smoothstep(.0,.089,depth));
    }
    c+=ice*.45*exp(-23.*abs(horizon-.038))+sun*1.65*exp(-5.7*length(flare));
    c+=vec3(2.41,1.63,.73)*(exp(-39.*length(flare))+.32*ink(flare.y,.006)*exp(-5.*abs(flare.x)));
    vec2 film=turn(.19*sin(.73*t)-.069)*(p-vec2(.069*sin(.67*t),.063+.036*cos(t)));
    film*=1.24+.202*cos(.63*t);
    // A tracking camera banks from the aft quarter to a broadside view.
    mat2 pitch=turn(.47+.231*sin(.61*t)),yaw=turn(-.68-.48*cos(.56*t));
    vec3 o=vec3(film,-1.8),v=vec3(0,0,1);
    o.yz=pitch*o.yz;v.yz=pitch*v.yz;
    o.xz=yaw*o.xz;v.xz=yaw*v.xz;
    float hit=9.;
    vec3 n=vec3(0);
    int part=0;
    airframe(o,v,vec3(.05,0,0),vec3(.52,.079,.151),0.,1,hit,n,part);
    airframe(o,v,vec3(.18,.047,0),vec3(.319,.079,.113),0.,2,hit,n,part);
    vec3 plume=vec3(0);
    for(int i=-1;i<=1;i+=2){
        float s=float(i);
        airframe(o,v,vec3(-.078,-.012,.22*s),vec3(.235,.036,.202),.91*s,3,hit,n,part);
        airframe(o,v,vec3(-.135,.015,.354*s),vec3(.327,.054,.061),0.,4,hit,n,part);
        airframe(o,v,vec3(-.201,.071,.063*s),vec3(.237,.029,.037),0.,5,hit,n,part);
        vec3 exhaust=vec3(-.439,.015,.354*s);
        float along=dot(exhaust.yz-o.yz,v.yz)/dot(v.yz,v.yz);
        vec3 jet=o+along*v-exhaust;
        float r=length(jet.yz);
        plume+=ice*exp(-sq(r/.018)+min(0.,jet.x*6.))*mask(jet.x-.008);
        plume+=ice*.78*exp(-28.*length(jet));
    }
    if(part!=0){
        vec3 point=o+v*hit;
        vec3 reflected=reflect(v,n);
        vec3 light=normalize(vec3(.56,.28,.74));
        float facing=sat(-dot(v,n)),fresnel=pow(1.-facing,3.);
        float spec=pow(sat(dot(reflected,light)),41.);
        vec3 env=mix(vec3(.029,.142,.31),vec3(.038,.061,.134),smoothstep(-.28,.51,reflected.y));
        env+=sun*.95*exp(-12.*abs(reflected.y-.047));
        float seam=smoothstep(.45,.5,abs(fract(13.*point.x+abs(point.z)*6.)-.5));
        vec3 paint=vec3(.691,.799,.91)*(.89-.28*seam);
        if(part==2||part==5)paint=vec3(.015,.034,.068);
        if(part==3)paint*=.34+.66*step(.13,fract(11.*abs(point.z)));
        if(part==4)paint*=.21+.79*smoothstep(-.348,-.29,point.x);
        c=paint*(vec3(.084,.129,.203)+sun*.74*sat(dot(n,light))+.23*sat(n.y));
        c+=env*(.42+fresnel+.53*float(part==2))+vec3(2.6,1.67,.81)*spec;
        if(part==1){
            float row=ink(point.y-.022,.009)*step(-.295,point.x)*step(point.x,.395);
            c+=sun*row*step(.31,fract(point.x*45.))*2.;
            c+=ice*ink(point.y+.014,.006);
        }
        if(part==2){
            float rib=ink(fract(point.x*14.)-.5,.074);
            c*=1.-.59*rib;
            c+=ice*.51*ink(point.y-.083,.007)+sun*.58*pow(sat(reflected.z),9.);
        }
        if(part==4){
            c*=1.-.78*mask(abs(point.x+.256)-.042)*step(.3,fract(88.*point.x));
            c+=ice*(ink(point.x+.375,.013)+ink(point.y-.012,.006)+2.*mask(point.x+.429));
        }
        if(part==3)c+=sun*ink(abs(point.z)-.265,.012);
    }
    c+=plume;
    c*=.19+.81*smoothstep(.016,.322,q.y);
    c+=vec3(1.72,1.78,1.96)*label(5,q,vec2(.5,.162),vec2(.726,.142));
    c+=vec3(1.64,.787,.316)*label(35,q,vec2(.5,.061),vec2(.283,.053));
    return c;
}
vec3 arcadeFilm(vec2 q,float t){
    vec2 p=floor(q*vec2(128,96))/vec2(128,96);
    vec3 magenta=vec3(1.372,.061,.513),cyan=vec3(.08,1.146,1.41);
    vec3 c=vec3(.022,.009,.074)+.267*magenta*exp(-5.*abs(p.y-.584));
    c+=cyan*flecks(p+vec2(.0,.48*t),17.,t)+magenta*flecks(p+vec2(0,t),26.,t);
    float player=.5+.298*sin(2.32*t);
    vec2 a=vec2(abs(p.x-player),p.y-.221);
    if(a.y>-.05&&a.y<.09&&a.x<.071-.61*(a.y+.05)){
        c=cyan*(a.x>.043?.62:1.)+vec3(.96)*step(a.x,.012);
    }
    c+=magenta*ink(a.x-.029,.018)*ink(a.y+.065,.061);
    for(int i=0;i<5;i++){
        float u=fract(1.02*t+.2*float(i));
        float x=.5+.298*sin(2.32*(t-u/1.02));
        c+=vec3(1.74,1.02,.22)*mask(boxDist(p-vec2(x,.308+.548*u),vec2(.008,.033)));
    }
    vec2 squad=(p-vec2(.071*sin(t*2.16),.043*sin(1.89*t)))*vec2(8.,8.);
    vec2 f=abs(fract(squad)-.5);
    if(squad.y>4.&&squad.y<7.&&squad.x>1.&&squad.x<7.){
        float k=hash(floor(squad));
        float boom=fract(t*.67+k*5.);
        if(boom<.76){
            float alien=mask(boxDist(f,vec2(.294,.223)));
            alien*=1.-mask(boxDist(f-vec2(.127,.063),vec2(.051)));
            alien+=mask(boxDist(f-vec2(.317,.21+.092*sign(sin(t*9.))),vec2(.056,.104)));
            c+=mix(cyan,magenta,k)*alien;
        }else c+=vec3(1.41,.542,.171)*ink(length(f)-(boom-.76)*2.,.067);
    }
    c+=vec3(1.57,1.14,.679)*label(44,q,vec2(.5,.077),vec2(.58,.092));
    return c;
}
)GLSL"
