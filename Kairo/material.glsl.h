R"GLSL(
layout(location=108) uniform vec2 walkSignals;
layout(location=109) uniform vec4 shopPower;
flat in int circuit;
float shadowFilter(vec3 p,vec3 n,int tile){
    float texel=2.*shadowExtent(tile)/float(textureSize(sunlight,0).y);
    float slope=1.-sat(dot(n,sunDir()));
    vec3 sp=lightSpace(p+n*(texel*(.32+1.14*slope)));
    sp.z-=texel*(.21+.62*slope);
    float s=0.;
    for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)
        s+=shadowSample(sp,tile,vec2(i,j));
    return s/9.;
}
float directLight(vec3 p,vec3 n){
    vec2 planar=abs(lightSpace(p).xy);
    float extent=max(planar.x,planar.y);
    float blend=smoothstep(36.,41.,extent);
    float nearLight=blend<1.?shadowFilter(p,n,0):1.;
    float farLight=blend>0.?shadowFilter(p,n,1):1.;
    float visibility=mix(nearLight,farLight,blend);
    return mix(visibility,1.,smoothstep(326.,349.,extent));
}
// Evaluate each lamp pair in the car's local frame. The headlight cut-off
// stays below eye level, with a wider wash on the near side of the beam.
vec3 trafficLight(vec3 n,vec3 v){
    vec3 irradiance=vec3(0.);
    for(int j=0;j<lightCount;j++){
        vec4 a=lamps[2*j],b=lamps[2*j+1];
        vec2 side=vec2(a.w,-a.z);
        vec2 delta=P.xz-a.xy;
        float axial=dot(delta,a.zw);
        float z=abs(axial)-b.x;
        if(z<0.||z>15.)continue;
        float lateral=dot(delta,side);
        float y=P.y-b.y;
        vec3 incident;
        if(axial>0.){
            float spread=.28+.301*z;
            float pair=exp(-sq((lateral-.653)/spread))+exp(-sq((lateral+.653)/spread));
            float beam=exp(-sq((y+.099*z)/(.32+.158*z)));
            float high=1.-smoothstep(.09,.85,y+.063*z);
            incident=headlights(b.z)*pair*(.11+.89*high)*beam*8./(1.+.106*z*z);
        }else{
            float shape=sq((abs(lateral)-.673)/(.47+.58*z))+sq((y-.16)/(.48+.46*z));
            incident=vec3(1.,.038,.009)*b.w*2.4*exp(-shape)/(1.+.47*z*z);
        }
        vec2 d=side*sign(lateral)*.65-delta+a.zw*sign(axial)*b.x;
        vec3 l=normalize(vec3(d.x,-y,d.y));
        float diffuse=sat(.06+dot(l,n));
        float shine=pow(sat(dot(n,normalize(l+v))),kind==11?55.:14.);
        irradiance+=incident*(diffuse+.096*shine)*smoothstep(0.,.26,z)*(1.-smoothstep(11.,15.,z));
    }
    return irradiance*(1.-.71*day())*(kind==4?.76:kind==11?.24:.53);
}
layout(location=72) uniform float moisture;
vec3 asphalt(float sun,vec3 incident){
    vec2 p=P.xz;
    vec2 k=abs(p);
    float pavement=step(7.62,min(k.x,k.y));
    float stain=fbm(p*.67);
    float grain=noise2(p*64.);
    float lane=min(k.x,k.y);
    float alongRoad=max(k.x,k.y);
    float track=smoothstep(0.,.33,abs(abs(mod(lane,3.64)-1.82)-.84));
    float yellow=step(lane,.25)*step(.072,lane)*step(11.,alongRoad);
    float lines=step(abs(lane-3.63),.067)*step(mod(alongRoad,5.),2.4)*step(11.,alongRoad);
    lines+=step(abs(alongRoad-10.84),.14)*step(lane,7.52);
    lines+=step(abs(lane-7.41),.091)*step(10.,alongRoad);
    lines+=step(7.69,alongRoad)*step(alongRoad,10.16)*step(lane,7.62)*step(.47,fract((lane+.24)*1.08));
    float wear=smoothstep(.228,.567,grain*.441+stain*.347+.23*noise2(p*11.));
    wear*=.53+.47*track;
    vec2 tile=abs(fract(p*vec2(.8,1.43))-.5);
    float joint=step(.478,max(tile.x,tile.y));
    float tarmac=(.034+.082*stain+.017*track)*(.39+1.05*grain);
    vec3 base=vec3(.68,.79,.88)*(tarmac+pavement*(.10-.17*joint));
    float fracture=abs(noise2(p*vec2(.51,.44)+stain*.44)-.49);
    base*=.68+.36*smoothstep(.003,.017,fracture);
    float curb=1.-step(.088,abs(lane-7.65));
    base+=vec3(.13)*curb;
    if(pavement>.5 && abs(lane-8.36)<.16){
        base=vec3(.74,.356,.036)*(.8-.35*step(.15,length(fract(p*19.)-.5)));
    }
    float drain=length((mod(p+vec2(5.,1.),vec2(18.8,14.4))-vec2(9.4,7.2)));
    if(drain<.371)base*=.27+.35*step(.56,fract((p.x+p.y)*23.));
    base+=(vec3(.68,.73,.81)*lines+vec3(1.,.52,.029)*yellow)*wear;
    vec3 fill=mix(vec3(.056,.102,.167),vec3(.29,.41,.56),day());
    fill+=vec3(1.,.846,.587)*sun*1.86*day()*(1.-.84*rain());
    fill+=vec3(.27,.086,.033)*pavement*streetLights();
    float place=length(vec2(abs(p.x)-9.,p.y-12.));
    fill+=mix(vec3(.027,.4,.76),vec3(1.,.081,.046),step(0.,p.x))*exp(-.22*place);
    float drying=.22*(1.-track)+.14*sun*day()+.13*pavement;
    float wet=smoothstep(.085,.88,moisture+(stain-.52)*.63-drying*(1.-moisture))*moisture;
    float indirect=.73+.27*sun;
    if(moisture<=0.)
        return base*1.34*(fill+vec3(.09,.107,.143)+incident)*indirect+incident*.036*(.47+grain);
    vec2 screenUV=gl_FragCoord.xy*view.y/vec2(view.x,1.);
    vec2 r=textureLod(noiseTex,p*vec2(11,18)/256.,0.).rg-.5;
    vec2 jitter=textureLod(noiseTex,p*vec2(.7,2.2)/256.,0.).gb-.5;
    float pool=smoothstep(.33,.61,stain+.12*noise2(p*3.))*wet;
    float water=sin(.87*p.x+.37*p.y)+cos(.45*p.x-.92*p.y)+.48*sin(p.y*1.68+p.x);
    float puddle=smoothstep(.63,1.48,water)*moisture*(1.-pavement);
    pool=max(pool,puddle);
    wet=max(wet,puddle);
    vec2 ripple=fract(p*1.9)-.5;
    float splash=fract(T*1.77+hash(floor(p*1.9)));
    float ring=(length(ripple)-.338*splash)*94.;
    float crown=ink(length(ripple)-.093*splash,.031)*(1.-smoothstep(.0,.31,splash))*rain()*pool;
    r+=ripple*exp(-sq(.21*ring))*sin(ring)*(1.-splash)*rain()*pool;
    vec2 uv0=screenUV+(r+jitter*.53)*vec2(.009,.071)*(1.23-.54*wet-.55*pool)/span;
    float rough=mix(3.7,1.61,wet)+grain*.41-.65*pool;
    vec3 env=textureLod(mirrorImage,uv0,rough).rgb;
    for(int i=1;i<4;i++){
        float v=(float(i)-2.)*.047*(1.14-.71*wet);
        env+=textureLod(mirrorImage,uv0+vec2(0,v/span),rough+.82).rgb;
    }
    env*=.25;
    float fresnel=pow(1.-abs(normalize(P-eye()).y),4.);
    float refl=(.139+.68*fresnel)*(.88*wet+.24*pool)*(1.-.51*pavement)*(1.-.27*lines);
    base*=1.34-.34*wet;
    fill+=vec3(.09,.107,.143)*(1.-wet);
    return crown*(.51+env)+base*(fill+incident)*indirect+env*refl*(.77+.23*sun)+incident*(.036+.114*wet)*(.47+grain);
}
// Box interiors share a depth buffer local to each pane. Side and top
// faces stay visible as the street camera passes the furniture.
void furnishing(vec2 pane,vec3 inv,vec3 center,vec3 halfSize,vec3 paint,
                inout float depth,inout vec3 color){
    vec3 origin=vec3(pane,0.);
    vec3 mid=(center-origin)*inv,extent=halfSize*abs(inv);
    vec3 nearHit=mid-extent,farHit=mid+extent;
    float z=max(nearHit.x,max(nearHit.y,nearHit.z));
    if(z<depth&&z<=min(farHit.x,min(farHit.y,farHit.z))){
        depth=z;
        color=paint*(z==nearHit.y?1.27:z==nearHit.x?.51:.84);
    }
}
// Trace a ray from the pane to a partition, ceiling or back wall. Jambs
// and mullions stay on the facade as the room slides behind them.
vec3 room(vec2 pane,vec2 slope,float seed,vec3 lamp){
    vec2 dir=slope*vec2(.79,1.09);
    vec2 hit=abs(step(vec2(0.),dir)-pane)/max(abs(dir),vec2(.00001));
    float depth=min(1.,min(hit.x,hit.y));
    float t=depth;
    vec3 inv=vec3(mix(vec2(-1.),vec2(1.),step(vec2(0.),dir))/max(abs(dir),vec2(.00001)),1.);
    vec2 p=clamp(pane+dir*t,0.,1.);
    float x=depth>=1.?p.x:hit.y<hit.x?p.x:t;
    float y=depth>=1.?p.y:hit.y<hit.x?t:p.y;
    bool ceiling=hit.y<min(hit.x,1.)&&dir.y>0.;
    bool floorHit=hit.y<min(hit.x,1.)&&!ceiling;
    float style=floor(seed*17.);
    float variant=mod(style,5.);
    float floorLight=hash(vec2(style,seed));
    float brightness=.24+.54*seed;
    vec3 c=lamp*(.064+.81*p.y*p.y)*brightness;
    if(ceiling){
        float strip=abs(fract(y*2.4)-.5);
        float spot=length(vec2(fract(x*3.)-.5,fract(y*3.)-.5));
        float bulb=variant==0.?ink(strip,.082)*mask(abs(x-.5)-.421):ink(spot,.193);
        c=lamp*(.124+1.74*bulb+.14*floorLight);
    }else if(floorHit){
        c=lamp*.045;
    }else{
        if(variant==2.||variant==4.){
            float rack=hash(floor(vec2(x,y)*vec2(6,4))+seed);
            float book=step(.24,fract(19.*x+seed));
            c*=mix(.09,.93,rack)*(.48+.52*book);
            c+=lamp*(.012+.49*pow(rack,4.))*step(.16,fract(y*4.));
            c*=1.-.63*step(.86,fract(y*4.));
        }else{
            vec2 art=vec2(x-.51,y-.56);
            c+=lamp*.36*exp(-4.*length(art));
            vec3 mural=mix(vec3(.029,.069,.168),lamp,fbm(art*8.+seed*7.));
            c=mix(c,mural,mask(boxDist(art,vec2(.317,.162))));
            c*=.56+.44*ink(fract(x*8.)-.5,.49);
        }
    }
    vec2 front=pane+dir*.156;
    vec3 wood=lamp*vec3(.26,.16,.11),fabric=mix(vec3(.037,.081,.124),lamp*.32,floorLight);
    if(variant==0.||variant==4.){
        furnishing(pane,inv,vec3(.5,.291,.34),vec3(.424,.019,.154),wood,depth,c);
        furnishing(pane,inv,vec3(.723,.14,.32),vec3(.123,.14,.116),fabric,depth,c);
        vec3 screen=mix(vec3(.086,.576,.94),lamp,.43+.32*sin(T*.61+style));
        furnishing(pane,inv,vec3(.37,.419,.32),vec3(.152,.099,.013),screen,depth,c);
    }else if(variant==1.||variant==3.){
        furnishing(pane,inv,vec3(.58,.13,.68),vec3(.351,.102,.157),fabric,depth,c);
        furnishing(pane,inv,vec3(.58,.258,.816),vec3(.349,.104,.056),fabric*.72,depth,c);
        furnishing(pane,inv,vec3(.76,.271,.671),vec3(.084,.071,.053),lamp*.54,depth,c);
        furnishing(pane,inv,vec3(.48,.104,.26),vec3(.187,.104,.106),wood,depth,c);
    }else{
        furnishing(pane,inv,vec3(.23,.113,.29),vec3(.103,.113,.096),wood,depth,c);
        vec2 plant=pane+dir*.29;
        if(depth>.29){
            float leaf=length((plant-vec2(.23,.39))*vec2(1.53,1.));
            c=mix(c,vec3(.036,.186,.067)*(.32+noise2(plant*55.)),mask(leaf-.151-.086*noise2(plant*26.)));
        }
    }
    float clock=T*(.211+.17*floorLight)+seed*233.;
    if(depth>.51&&fract(27.*seed)>.72){
        bool seated=variant==0.||variant==1.;
        float travel=seated?.51+.027*sin(clock):.5+.73*sin(clock);
        float stride=seated?0.:sin(travel*13.)*.081;
        float height=(seated?.447:.625)+.049*floorLight+.012*cos(26.*travel);
        vec2 u=pane+dir*.51-vec2(travel,height);
        u.x*=1.29-.37*floorLight;
        float lean=.032*sin(clock*1.7);
        vec2 hip=vec2(lean,-.284),shoulder=vec2(0.,-.102);
        float body=line(u,shoulder,hip,.049+.013*floorLight);
        float head=oval(u,vec2(0),vec2(.038,.052));
        float limbs=line(u,shoulder,vec2(0),.021);
        for(int i=-1;i<=1;i+=2){
            float s=float(i);
            vec2 knee=hip+vec2(seated?-.117:s*(stride+.033),seated?-.031:-.151);
            vec2 elbow=shoulder+vec2(s*(.064-.51*stride),-.092);
            vec2 hand=elbow+vec2(seated?-.11:s*(.031-.63*stride),seated?.012:-.089);
            limbs=max(limbs,max(line(u,elbow,hand,.018),line(u,shoulder,elbow,.023)));
            limbs=max(limbs,max(line(u,hip,knee,.033),line(u,knee,knee+vec2(-s*stride*.47,-.165),.024)));
        }
        c=mix(c,mix(fabric,wood,.41)*.63,max(body,limbs));
        c=mix(c,vec3(.21,.108,.069)*lamp,head);
        c*=1.-.77*head*step(.014-.39*u.x,u.y);
    }
    if(depth>.21&&variant!=0.){
        vec2 shade=pane+dir*.21-vec2(.18+.64*floorLight,.719+.091*seed);
        float hood=mask(abs(shade.x)-.077+.46*shade.y)*mask(abs(shade.y)-.042);
        c*=1.-.84*step(.036,shade.y)*ink(shade.x,.008);
        c+=lamp*(1.68*hood+.53*exp(-13.*length(shade)));
    }
    float curtain=step(front.y,.988)*step(front.x,.055+.31*floorLight)*step(.56,fract(seed*14.));
    c=mix(c,lamp*(.046+.093*sq(sin(front.x*65.))),curtain);
    return c;
}
// Share a switching time across adjoining office panes, then vary by tenant.
float occupancy(vec2 suite,float seed,float bias){
    float k=hash(suite);
    float interval=23.+184.*k*k;
    float clock=T/interval+7.*k;
    float when=floor(clock);
    float a=hash(suite+when),b=hash(suite+when+1.);
    float threshold=.43-.27*bias+.14*day();
    float light=mix(step(threshold,.811*a+.189*seed),step(threshold,.811*b+.189*seed),
                    smoothstep(.0,.31+1.8*k,fract(clock)*interval));
    float dusk=.35*hash(suite+23.)-.14;
    return light*(1.-smoothstep(dusk,dusk+.041,elevation()));
}
vec3 daylightGlass(vec3 n,vec3 viewRay,float tint){
    vec3 ray=reflect(-viewRay,n);
    vec3 sky=mix(vec3(.52,.72,.91),vec3(.066,.29,.63),smoothstep(.03,.83,ray.y));
    sky=mix(sky,vec3(.28,.39,.49),rain()*.83);
    vec4 reflected=vec4(0.);
    if(level<3)reflected=textureLod(cityProbe,ray,1.31+.61*tint);
    vec3 scene=reflected.rgb+(1.-reflected.a)*sky;
    float glint=pow(1.-sat(dot(n,viewRay)),3.);
    float sun=pow(sat(dot(ray,solarPosition())),275.);
    return mix(sky,scene,.81)*vec3(.68,.86,1.)*(.61+.16*tint+.28*glint)
        +vec3(1.78,1.54,1.13)*sun*(1.-rain());
}
vec3 windows(vec3 n,vec3 albedo,vec3 viewRay){
    vec2 axes=vec2(abs(n.x)>.68?P.z:P.x,P.y);
    vec2 cell=axes/vec2(1.34+.46*mod(id,3.),3.23+.17*mod(id,4.));
    vec2 f=fract(cell),block=floor(cell);
    float rnd=hash(block+id);
    float off=hash(vec2(floor(cell.x/4.),block.y)+id);
    float blinds=step(.47,fract(f.y*14.));
    float glazing=step(.056,f.x)*step(.185,f.y)*step(f.y,.882);
    float lit=occupancy(vec2(floor(block.x/2.),block.y)+id*13.7,rnd,off-.63);
    vec3 interior=mix(vec3(.21,.68,.94),vec3(1.28,.65,.27),step(.68,off));
    interior=mix(interior,vec3(.71,.82,1.),step(.89,rnd));
    float dim=(.63+.37*blinds)*(.51+f.y*.54)*(1.-.71*step(.75,hash(floor(cell*vec2(5,2.))))*step(f.y,.58));
    float strip=step(.796,f.y);
    vec3 pane=interior*(.034+lit*(.12+.74*rnd*rnd))*(dim+strip*.77);
    pane+=vec3(.012,.034,.06)*(1.+day()*2.3)*(.44+rnd*.65);
    pane*=.73+.71*step(.29,hash(floor(cell*vec2(1.,2.))+2.));
    pane*=.78+.23*noise2(axes*vec2(.33,.9));
    pane+=vec3(.064,.118,.18)*day()*sat(P.y/54.);
    float mirror=smoothstep(-.031,.237,elevation());
    if(P.y<55.&&level<3&&mirror<1.){
        vec2 slope=vec2(abs(n.x)>.68?-viewRay.z:-viewRay.x,-viewRay.y)/max(.21,dot(n,viewRay));
        vec2 local=vec2((f.x-.056)/.944,(f.y-.185)/.697);
        vec3 inside=lit>.01?room(clamp(local,.001,.999),slope,rnd,interior):vec3(0);
        pane=mix(pane,inside+.44*pane,.71*lit);
        float frame=smoothstep(.0,.037,min(min(local.x,local.y),min(1.-local.x,1.-local.y)));
        pane*=.49+.51*frame;
        float glint=pow(1.-sat(dot(n,viewRay)),3.);
        pane+=textureLod(cityProbe,reflect(-viewRay,n),3.6).rgb*(.047+.21*glint);
    }
    if(mirror>0.)pane=mix(pane,daylightGlass(n,viewRay,rnd),mirror);
    return mix(albedo*.69,pane,glazing);
}
float stroke(vec2 p,vec2 a,vec2 b){
    vec2 d=b-a;
    return 1.-smoothstep(.041,.067,length(p-a-d*sat(dot(p-a,d)/dot(d,d))));
}
float pedSignal(vec2 p,bool go){
    p=(p-.5)*vec2(.71,1.);
    float d=go?.151:.066;
    float head=1.-smoothstep(.071,.092,length(p-vec2(go?.05:0.,.296)));
    float mark=max(head,stroke(p,vec2(0.,.166),vec2(0.,-.076)));
    for(int j=-1;j<=1;j++){
        float s=float(j);
        mark=max(mark,stroke(p,vec2(.04*s,-.07),vec2(d*s,-.328)));
        mark=max(mark,stroke(p,vec2(.056*s,.136),vec2((d+.067)*s,go?.013*s:-.07)));
    }
    return mark;
}
)GLSL"
R"GLSL(
// Integrate a line over the pixel footprint before bloom. The backing
// surface, not the line itself, supplies the raster coverage.
float emitter(float offsetY,float width,float footprint){
    float sigma=length(vec2(.415*width,.68*footprint));
    return .399*width/sigma*exp(-.5*sq(offsetY/sigma));
}
)GLSL"
#include "facades.glsl.h"
R"GLSL(
void main(){
    vec3 n=normalize(N+vec3(.000001));
    vec3 cam=eye();if(level==1) cam.y=-cam.y;
    if(level>=3)cam=probeOrigin;
    vec3 v=normalize(cam-P);if(dot(n,v)<0.) n=-n;
    float dist=length(cam-P);
    float height=smoothstep(3.,62.,P.y);
    vec3 key=sunDir();
    float sun=level<3?directLight(P,n):.5;
    float diffuse=max(0.,dot(n,key));
    vec3 ambient=mix(vec3(.038,.071,.111),vec3(.19,.285,.402),day());
    vec3 direct=mix(vec3(.29,.427,.69),vec3(1.93,1.532,1.02),day());
    float fill=.43+.31*n.y+.32*height;
    vec3 lit=ambient*fill+direct*diffuse*(.056+.944*sun)*(1.-.84*rain());
    float grime=noise2((P.xy+P.zy)*2.51);
    vec3 moving=vec3(0.);
    if(level<3&&P.y<3.1&&P.z<38.&&abs(P.x)<28.&&kind!=2&&kind!=3&&kind!=9&&kind!=8){
        moving=trafficLight(n,v);
    }
    // Shop windows, overhead lamps and the warm and cool banks of facade displays.
    vec3 bounce=mix(vec3(.033,.128,.161),vec3(.214,.053,.043),smoothstep(-4.,4.,P.x));
    lit+=bounce*(.46+.31*sin(P.z*.56)+.16*grime)*(1.-height);
    if(P.y<24.&&dist<100.){
        for(int i=-1;i<=1;i+=2){
            vec3 l=vec3(i*13.3,7.92,12.2)-P;
            vec3 tint=i<0?vec3(.107,.632,.95):vec3(1.,.224,.081);
            if(level<3){
                vec3 campaign=textureLod(cityProbe,vec3(i*13.85,8.,20.),5.12).rgb;
                tint=mix(tint,campaign*1.41,.54);
            }
            lit+=tint*(.07+sat(dot(n,normalize(l))))*2.52/(1.+dot(l,l)*.014);
            vec3 a=vec3(i*9.4,5.42,clamp(floor(P.z/20.)*20.+10.6,-10.6,70.6))-P;
            float cone=exp(-.113*dot(a.xz,a.xz))*(.34+.66*sat(dot(n,normalize(a))));
            lit+=mix(vec3(.71,.88,1.),vec3(1.,.643,.358),step(0.,-a.z-P.z))*cone*1.42*streetLights();
        }
    }
    if(P.z< -8.&&P.y<4.){
        vec3 lamp=vec3(sign(P.x)*16.76,2.69,-14.47)-P;
        vec3 local=P.x<0.?vec3(1.48,.697,.24):vec3(.076,.93,1.11);
        vec3 spill=local*exp(-.097*dot(lamp,lamp))*(.24+.87*sat(dot(n,normalize(lamp))));
        float localPower=shopLights()*(P.x<0.?shopPower.x:1.);
        lit+=spill*localPower;
        if(kind==4)moving+=spill*.52*localPower;
    }
    lit+=moving;
    vec3 color=C*lit*(.63+.471*grime);
    float op=1.;
    float reflectance=pow(1.-sat(dot(n,v)),3.);
    if(kind==18){
        float u=abs(uv.x),v=uv.y;
        float edge=min(min(v,1.-v),1.-u);
        float border=exp(-82.*edge);
        float along=v+.082*sin(4.*u+.71*T);
        float rays=pow(.5+.5*cos(107.*u+along*3.),13.);
        float ribs=pow(.5+.5*sin(171.*along+u*7.),12.);
        float speckle=pow(noise2(uv*vec2(146.,84.)),4.);
        float trail=pow(.5+.5*cos(along*15.-T*2.9),9.);
        float power=.182+.39*rays+.46*ribs+.79*speckle+.28*trail+2.1*border;
        vec3 ice=mix(C,vec3(.48,.124,1.),smoothstep(.17,1.,v)*.79);
        op=id*(.82+.11*border);
        color=id*ice*power*(.8+.33*sq(dot(n,normalize(cam-P))));
    }
    if(kind==19){color=C*id*1.81;op=id*.42;}
    if(kind==40){
        vec4 map=metroMap(uv,true,0.);
        op=id*map.a;
        color=id*map.rgb;
    }
)GLSL"
R"GLSL(
    if(kind==35||kind==43){
        float power=kind==43?shopLights():1.;
        color=vec3(.014,.018,.028)+C*power*emitter(uv.y-.5,id,1.19*fwidth(uv.y));
    }
    if(kind==42)color=mix(C*lit*.23,C*id,streetLights());
    if(kind==45){
        float r=length(uv);
        float tick=atan(uv.x,uv.y+.00001)*30./PI;
        float major=1.-step(.5,abs(tick-5.*round(tick/5.)));
        float marks=emitter(tick-round(tick),.14+.17*major,clamp(fwidth(tick),.01,.65));
        marks*=smoothstep(.88-.082*major,.896-.082*major,r)*(1.-smoothstep(.94,.953,r));
        float printInk=max(marks,ink(r-.963,.009));
        for(int j=1;j<=12;j++){
            float a=PI*float(j)/6.;
            vec2 at=.681*vec2(sin(a),cos(a));
            printInk=max(printInk,label(177+j,uv,at,vec2(j<10?.156:.268,.239)));
        }
        printInk=max(printInk,.68*label(0,uv,vec2(0,.345),vec2(.52,.117)));
        vec3 ivory=vec3(1.,.855,.64)*(.84+.16*grime)*(1.-.33*smoothstep(.78,1.,r));
        color=ivory*(.51+.44*lit+streetLights()*.36)*(1.-.99*sat(printInk));
        color+=vec3(.008,.012,.016);
        if(level<3)color+=.037*textureLod(cityProbe,reflect(-v,normalize(n+.085*vec3(uv,0))),2.).rgb;
    }
    if(kind==41){
        float phase=mod(T*3.5-id+5.5,11.)-5.5;
        float pulse=exp(-sq(phase/1.41));
        vec2 dotPos=vec2(fract(uv.x*5.)-.5,uv.y-.5)*vec2(.062,.14);
        float aa=clamp(.45*length(fwidth(uv)*vec2(.31,.14)),.002,.024);
        float coverage=1.-smoothstep(.019-aa,.019+aa,length(dotPos));
        op=coverage;
        color=C*coverage*(.57+.77*pulse);
    }
    if(kind==37){
        op=emitter(uv.y-.5,id,fwidth(uv.y));
        color=op*C*lit;
    }
    if(kind==38){
        float u=uv.x,v=uv.y;
        float wave=.14*sin(8.*u-T*1.36)+.067*cos(16.*u+T*.87);
        vec3 inkColor=mix(C,vec3(.18,1.24,1.41),.5+.47*sin(T*.68+u*5.));
        float light=ink(v-.39-wave,.256)+.52*ink(v-.32-wave,.052);
        float mat=mask(abs(u-.5)-.407)*mask(abs(v-.426)-.326);
        float name=label(id==0.?0:id==1.?5:1,uv,vec2(.5,.446),vec2(.59,.421));
        color=lit*vec3(.34,.46,.57)+vec3(.024,.051,.076)+reflectance*.193;
        color*=.84+.16*smoothstep(.02,.13,fract(u*18.));
        color=mix(color,vec3(.014,.029,.091)+inkColor*(.08+.53*light)+vec3(1.54)*name,mat);
        color+=C*ink(v-.124,.051)*mask(abs(u-.5)-.396);
    }
    if(kind==1) color=windows(n,color,v);
    if(kind==32)color=towerGlass(n,v);
    if(kind==34){
        vec2 p=uv*vec2(25.,2.);
        p.y+=floor(p.x)*.5;
        float scale=ink(length(fract(p)-.5)-.411,.081);
        float sweep=.44+.56*sq(sin(22.*uv.x-3.3*T));
        op=id*.26;
        color=id*C*(.156+.24*sweep+.421*scale+.29*reflectance);
    }
    if(kind==33){
        vec3 env=textureLod(cityProbe,reflect(-v,n),1.74).rgb;
        float band=ink(n.y+.43,.137)+ink(n.y-.28,.067);
        op=.074+.26*reflectance+.102*band;
        color=op*(env*.71+vec3(.052,.279,.41))+vec3(.29,.54,.68)*(.37*band+.57*reflectance);
    }
    if(kind==16){
        vec2 st=vec2((P.x*abs(n.z)+P.z*abs(n.x))*1.37,P.y*.67);
        vec2 f=fract(st);float cell=hash(floor(st));
        vec3 hue=cell>.74?vec3(1.21,.517,.092):vec3(.076,.417,.72);
        float on=occupancy(floor(st*vec2(.333,1.))+id,cell,.27);
        color=mix(color*.7,hue*.028+hue*pow(cell,2.)*1.56*(.16+.84*on),step(.085,f.x)*step(.48,f.y));
        color+=vec3(.014,.028,.061);
    }
    if(kind==2||kind==7)color=C*id;
    if(kind==3){
        color=display();
        if(id<0.)color*=mix(vec3(.27)+lit*.22,vec3(1.),shopLights());
        if(id<200.){
            float seam=step(.973,fract(uv.x*7.))*(1.-smoothstep(.013,.042,fwidth(uv.x)*7.));
            float dirt=fbm(uv*vec2(21.,8.));
            color*=.809+.29*dirt-.062*seam;
            color+=vec3(.026,.029,.043)*reflectance;
        }
    }
    if(kind==4) color=asphalt(sun,moving);
    if(kind==5||kind==11||kind==23||kind==24){
        vec3 r=reflect(-v,n);
        // Project the ray to a box around the intersection before sampling
        // the animated HDR cube. The probe excludes the vehicles themselves.
        vec3 local=clamp(P-probeOrigin,vec3(-20.,-1.41,-19.),vec3(20.,22.,18.));
        vec3 side=mix(vec3(-23.,-1.44,-27.),vec3(23.,32.,23.),step(0.,r));
        vec3 d=abs(side-local)/max(abs(r),vec3(.000001));
        vec3 hit=local+r*min(d.x,min(d.y,d.z));
        vec4 env=vec4(0.);
        if(level<3)env=textureLod(cityProbe,hit,kind==11?2.25:1.57);
        vec3 skyFill=mix(vec3(.056,.098,.21),vec3(.64,.84,1.1),day())*(.41+sat(r.y));
        vec3 shine=env.rgb+(1.-env.a)*skyFill;
        shine+=vec3(1.,.79,.51)*day()*sun*pow(sat(dot(r,key)),147.)*6.;
        shine+=vec3(.81,.88,1.)*exp(-sq((r.y-.265)*23.))*smoothstep(.25,.91,abs(r.z));
        shine+=vec3(.63,.77,1.)*pow(sat(dot(r,normalize(vec3(-.31,.55,-.91)))),32.);
        shine*=.25+.75*smoothstep(-.4,.04,r.y);
        float f=pow(1.-sat(dot(n,v)),4.8);
        if(kind==11){
            color=color*.47+C*(.013+.041*sat(n.y))+shine*(.088+.74*f);
            color+=shine*shine*C*.043;
        }else if(kind==23)color=shine*.44+C*lit*.39;
        else{
            color=C*.055+shine*(.152+.64*f);
            if(kind==24){
                vec2 st=uv*vec2(118.,49.);
                float seed=hash(floor(st));
                vec2 q=fract(st)-.5;
                q.x+=.39*(seed-.5);
                float drop=1.-smoothstep(.057,.193,length(q*vec2(1.,.74)));
                color+=rain()*drop*step(.711,seed)*(.035+shine*.21);
                float gasket=min(min(uv.x,1.-uv.x),min(uv.y,1.-uv.y));
                color*=.42+.58*smoothstep(.008,.037,gasket);
                bool outer=gl_FrontFacing==(level==1);
                // A dark interior face attenuates the far background. The
                // exterior reflects the city and transmits the lit cabin.
                float edge=1.-smoothstep(.004,.029,gasket);
                float tint=abs(id)>1.?.386:id<0.?.47:.344;
                op=outer?mix(tint+.37*f,.965,edge):.869;
                color=outer?(color*(.596+.41*f)+.012*edge):vec3(.012,.022,.033);
                if(id==-1.)color+=.008*step(.94,fract(uv.y*13.));
            }
        }
    }
    if(kind==20||kind==21||kind==22){
        vec3 cool=normalize(vec3(-.82,.42,.52));
        vec3 warm=normalize(vec3(.67,.31,.64));
        vec3 lamp=normalize(vec3(-.18,.83,-.56));
        float l=sat(dot(n,cool)),r=sat(dot(n,warm)),k=sat(dot(n,lamp));
        vec3 rim=vec3(.11,.58,1.)*(l*l)+vec3(1.,.19,.098)*r*r;
        vec3 fillLight=lit*.865+vec3(.096,.085,.082)*k+rim*.216+vec3(.017,.026,.033);
        if(kind==20){
            color=complexion(uv,id,C,fillLight,rim,n,v);
        }else if(kind==21){
            float fibre=noise2(uv*vec2(377.,29.));
            color=C*fillLight*(.23+.45*fibre);
            color+=(rim*.41+vec3(.18,.21,.26)*k)*(.15+.85*fibre)*(reflectance+.34*pow(sat(n.y),7.));
        }else{
            float grain=noise2(uv*vec2(91.,162.));
            float fold=noise2(vec2(uv.x*13.,uv.y*32.+sin(uv.x*16.+uv.y*15.)));
            color=C*fillLight*(.39+.22*grain+.31*fold);
            color+=(rim*.19+vec3(.067,.096,.142)*k)*(.069+.73*reflectance);
            color+=vec3(.54,.667,.76)*pow(sat(dot(n,normalize(v+key))),21.)*sun*rain()*.16;
            color+=.116*rim*pow(sat(dot(n,normalize(v+lamp))),23.);
        }
    }
    if(kind==6&&level<3){
        vec2 f=vec2(abs(n.x)>.67?P.z:P.x,P.y)/vec2(3.14,3.44);
        vec2 slope=vec2(abs(n.x)>.67?-v.z:-v.x,-v.y)/max(.19,dot(n,v));
        float seed=hash(floor(f));
        vec2 pane=fract(f);
        float open=shopLights();
        vec3 inside=vec3(0.);
        if(open>0.)inside=room(pane,slope,seed,C)*(1.18+1.39*seed)*(.76+.24*occupancy(floor(f),seed,.6));
        float border=step(.032,pane.x)*step(.018,pane.y);
        vec3 outside=textureLod(cityProbe,reflect(-v,n),2.7).rgb;
        color=mix(daylightGlass(n,v,seed),inside+outside*(.086+.41*reflectance)+C*.045,open);
        color*=.112+.888*border;
        color*=.86+.16*noise2(f*vec2(25.,5.));
    }else if(kind==6||kind==14){
        vec2 f=kind==6?P.xy+vec2(P.z,0.):P.xy;
        float blinds=step(.9,fract(f.x*.92));
        float shelf=step(.88,fract(f.y*1.56));
        float item=hash(floor(f*vec2(6,3)));
        float visible=.14+.86*hash(floor(f*vec2(.413,.23)));
        color=C*(.09+.64*item)*(1.-.96*max(blinds,shelf))*visible;
        color+=C*.97*step(.86,uv.y)*visible;
        color+=C*.28*step(.97,fract(f.x*7.));
        float shop=hash(floor(f*vec2(.51,.286)));
        color*=.23+.96*shop;
        color+=vec3(.21,.107,.054)*smoothstep(.87,.94,item)*shop;
    }
    if(kind==8){
        float falloff=smoothstep(0.,.674,1.-length((uv-.5)*2.));
        op=falloff*id; color=C*op;
    }
    if(kind==9){
        vec2 f=(uv-.5)*2.;
        color=C*id*(.23*exp(-5.*dot(f,f))+.81*exp(-49.*dot(f,f)));
        op=0.;
    }
    if(kind==29){
        op=id*(1.-smoothstep(.07,.52,length(uv-.5)));
        color=op*(vec3(.38,.49,.64)+lit*.82+moving);
    }
    if(kind==30||kind==31){
        vec3 ray=reflect(-v,n);
        vec3 env=vec3(.13,.21,.36);
        if(level<3)env=textureLod(cityProbe,ray,kind==31?1.34:2.36).rgb;
        if(kind==30){
            // Satin aluminium picks up a broad horizon reflection with a
            // narrow, cool specular crest along the rolled roof line.
            float grain=noise2(uv*vec2(2.,196.));
            color=(.28+.13*grain)*lit*C+env*(.39+.48*reflectance);
            color+=vec3(.29,.39,.48)*exp(-sq(5.3*(ray.y-.48)));
        }else{
            bool pod=id>=120.;
            float y=(uv.y-.5)*1.82;
            vec2 p=vec2(uv.x*(id<100.?7.:3.),pod?uv.y:(y-.115)/1.02+.5);
            vec2 footprint=fwidth(p);
            float k=hash(vec2(floor(p.x),id));
            p.x=fract(p.x);
            vec3 cabin=mix(vec3(1.43,.75,.292),vec3(.53,.944,1.28),k);
            float rail=emitter(p.x-.23,.016,footprint.x)*.39;
            float lamp=emitter(p.y-.832,.043,footprint.y);
            float xc=.41+.19*sin(k*73.+T*.74);
            vec2 a=p-vec2(xc,.493+.062*cos(k*42.));
            float rider=max(mask(length(a*vec2(1.,.84))-.089),
                mask(length((a+vec2(0,.366))*vec2(1.,.49))-.176))*step(.27,k);
            float edge=max(.025,.57*footprint.x);
            float reveal=smoothstep(.067-edge,.067+edge,min(p.x,1.-p.x));
            color=cabin*reveal*(.13+1.48*lamp+rail+.57*p.y)*(.73+.47*k)*(1.-.97*rider);
            if(id>=100.)color=vec3(.037,.173,.219)+reveal*vec3(.24,.65,.85)*(.26+.5*k+.53*lamp);
            color+=vec3(.019,.046,.072)+env*vec3(.27,.42,.56)*(.86+reflectance);
            if(!pod){
                float dy=max(.012,footprint.y*1.02);
                float glass=1.-smoothstep(.51-.55*dy,.51+.55*dy,abs(y-.115));
                color=mix(.21*lit+.29*env,color,glass);
                color+=C*1.75*emitter(y+.54,.077,dy)+vec3(1.16)*emitter(y-.704,.029,dy);
            }
        }
    }
    if(kind==25){
        vec2 q=uv-.5;
        float fleck=fbm(q*vec2(5.,3.)+id*vec2(1.,2.));
        op=(1.-id)*moisture*moisture*.37*sat(1.-dot(q,q)*4.)*smoothstep(.267,.681,fleck);
        color=C*op;
    }
    if(kind==10){
        vec2 f=uv-.5;
        float n0=fbm(f*vec2(4,3)+vec2(T*.18,-T*.24)+id);
        op=smoothstep(.33,.79,n0)*sat(1.-dot(f,f)*4.)*.44;
        color=C*op;
    }
    if(kind==44){
        vec2 streak=abs(uv-.5)*2.;
        float coverage=(1.-smoothstep(.0,1.,streak.x))*(1.-smoothstep(.25,1.,streak.y));
        float lamps=exp(-.062*sq(P.y-5.4)-.077*sq(abs(P.x)-8.3));
        op=coverage*id*.51;
        color=op*(mix(C,vec3(.79,.87,1.),day())*(.87+1.52*lamps)+moving*.61);
    }
    if(kind==39){
        // Sample a continuous rising current; no recycled stacks of puffs.
        float h=uv.y;
        vec2 flow=vec2(uv.x*3.,h*2.7-T*.41)+P.z*.17;
        float curl=fbm(flow*.79+vec2(.07*T,0.))-.5;
        float drift=h*(.15*sin(.48*T-2.9*h)+.42*curl);
        float x=(uv.x-.5-drift)/(.078+.21*h);
        float density=fbm(flow+vec2(curl*1.7,.14*sin(.27*T)));
        float fade=smoothstep(0.,.09,h)*(1.-smoothstep(.19,.98,h));
        op=.31*id*fade*exp(-x*x)*smoothstep(.29,.72,density);
        color=C*op;
    }
    if(kind==12){
        color*=.67+.39*noise2(P.xy*vec2(39.,50.)+P.z);
        color+=C*.046+reflectance*vec3(.034,.066,.106);
        float crease=noise2(vec2((P.x+.36*P.z)*13.,P.y*37.));
        color*=.76+.45*crease;
    }
    if(kind==27){
        float light=sat(dot(n,normalize(vec3(-.23,.73,-.46))));
        float seam=noise2(uv*vec2(135.,189.));
        color=C*(vec3(.124,.207,.286)+lit*.28)*(.56+.39*light+.11*seam);
        color+=vec3(.039,.067,.076)*reflectance;
    }
    if(kind==28){
        vec2 p=uv-.5;
        float wave=.128*sin(p.x*21.+T+id)+.051*cos(p.x*51.-T*1.4);
        float graph=1.-smoothstep(.009,.043,abs(p.y-wave));
        float grid=step(.91,fract(p.x*9.))+step(.91,fract(p.y*4.));
        float gauge=1.-smoothstep(.026,.047,abs(length(vec2(p.x*2.1-.614,p.y))-.272));
        color=C*(.041+.033*grid+.429*graph+.694*gauge);
    }
    if(kind==26){
        vec3 dir=normalize(vec3(.46,.79,-.45));
        float thread=.84+.16*noise2(uv*vec2(133.,347.));
        float edge=pow(1.-sat(dot(n,v)),2.2);
        float gleam=pow(sat(dot(n,normalize(dir+v))),23.);
        vec3 env=textureLod(cityProbe,reflect(-v,n),3.32).rgb;
        float iridescence=.5+.5*sin(10.*dot(n,v)+1.4*id);
        vec3 glaze=mix(vec3(.58,.947,1.),vec3(1.,.46,.77),iridescence);
        color=(C*lit*.68+env*(.097+.52*edge)*glaze+glaze*.227*gleam)*thread;
    }
    if(kind==13){
        float pitch=P.y*8.;
        float detail=1.-smoothstep(.18,.87,fwidth(pitch));
        color*=.49+.5*mix(.63,step(.37,fract(pitch)),detail);
    }
    if(kind==15){
        float phase=mod(T,57.);
        float v=id<3.?phase:mod(phase+38.,57.);
        int signal=v<14.?2:v<17.?1:0;
        if(id>=6.) signal=(id==6.?walkSignals.x:walkSignals.y)>.5?2:0;
        float glass=smoothstep(.0,.064,.46-length(uv-.5));
        if(id>=6.)glass=pedSignal(uv,signal==2);
        color=vec3(.007,.011,.013);
        if(id>=6.||int(id)%3==signal)color+=(signal==0?vec3(6.,.015,.025):signal==1?vec3(5.,1.,.003):vec3(.07,4.7,1.))*glass;
    }
    if(kind==36){
        vec2 st=vec2(P.x+.68*P.z,P.y-.4*P.z);
        float leaves=noise2(st*7.+fract(id)*13.)+.42*noise2(st*17.);
        float rim=smoothstep(.38,1.,leaves+.31*n.y);
        vec3 grow=vec3(.36,.41,.32)*(.18+.63*rim+.45*fract(id));
        color=C*(grow+.54*lit+.28*max(0.,n.y))*(.24+.75*leaves);
        if(id>=1.){
            float backlit=sun*max(0.,-dot(n,key));
            float tip=(uv.x+uv.y)*.5;
            float fold=uv.x-uv.y;
            float midrib=ink(fold,.097);
            float ribs=ink(fract(tip*7.-abs(fold)*1.82)-.5,.143);
            float veins=1.-smoothstep(.032,.086,fwidth(tip));
            color*=.68+.34*tip+.21*smoothstep(-.17,.17,fold);
            color+=C*(.23+.58*backlit+.24*midrib+.117*ribs*veins)*tip;
            color+=vec3(.117,.096,.038)*rim*rim*tip;
        }
    }
    if(kind==17){
        float light=(.19+.91*id)*(.81+.47*dot(n,normalize(vec3(.2,.9,.1))));
        vec3 d=P-vec3(sign(P.x)*16.,5.48,8.77);
        float localized=1./(1.+dot(d,d)*.13);
        color=C*(.13+.87*light)*(.57+sun*.64+day()*.3+localized*.94);
        color+=vec3(.03,.016,.056)*id;
    }
    if(kind==0||kind==13||kind==1){
        vec2 st=vec2(P.x+P.z,P.y);
        float patina=noise2(st*vec2(6.,.33))*noise2(st*vec2(17.,1.6));
        color*=.753+.38*patina+.15*grime;
        if(kind!=1&&level<3){
            vec3 sheen=textureLod(cityProbe,reflect(-v,n),4.8).rgb;
            color+=sheen*(.021+.132*reflectance)*(.21+rain()*.78)*(.62+patina);
        }
    }
    if(circuit>=0)color=mix(vec3(.008,.013,.024)+.071*lit*C,color,shopPower[circuit]);
    float haze=1.-exp(-max(0.,dist-18.)*(.0013+.0032*rain()+height*.0006));
    haze*=mix(1.,.45+.55*smoothstep(41.,152.,dist),day());
    color=mix(color,fog()*(.51+.55*height)*op,haze);
    if((kind<8||(kind>10&&kind<18))&&kind!=5&&kind!=11){
        float canopy=exp(-.16*abs(P.y-3.57));
        float spill=smoothstep(7.,12.,abs(P.x))*canopy;
        color+=vec3(.093,.032,.008)*spill*(.48+.52*sin(P.x*1.29+P.z))*shopLights();
    }
    velocity=shutter;
    pixel=vec4(clamp(color,0.,18.),op);
}
)GLSL"
