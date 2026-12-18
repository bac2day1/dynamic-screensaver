R"GLSL(
// A pair of carp. Bend the centre line from the gills to the tail,
// then shade scales and translucent rays in that moving coordinate frame.
vec3 carp(vec3 c,vec2 p,float beat,vec3 dye){
    float x=p.x+.25;
    if(x<0.||x>.81)return c;
    p.y-=.194*x*x*sin(beat-9.1*x);
    float y=abs(p.y), fin=y-.094;
    vec3 gold=vec3(1.73,1.06,.273);
    float w=.128*sqrt(sat(1.-sq((x-.236)/.32)))*smoothstep(0.,.098,x);
    w*=1.-.67*smoothstep(.21,.53,x);
    if(x>.48){
        float h=(x-.48)*.45+.014;
        float fork=.677+.719*y;
        float fan=mask(y-h)*mask(x-fork);
        c=mix(c,mix(gold,dye,.38+.27*cos(57.*atan(y,x-.473))),fan*.84);
    }
    float wing=oval(vec2(x,y),vec2(.242+fin*.59,.11),vec2(.067,.097));
    c=mix(c,gold*(.77+.21*sin(77.*atan(y-.057,x-.163))),.8*wing);
    if(y<w){
        float u=p.y/max(.001,w);
        vec2 cell=vec2(x*31.,u*5.);
        cell.x+=.5*mod(floor(cell.y),2.);
        float scales=ink(fract(cell.x)-.32-.46*sq(fract(cell.y)-.5),.16);
        float marble=fbm(vec2(x*11.,p.y*17.)+beat*.032);
        vec3 skin=mix(dye,vec3(1.58,1.41,.936),smoothstep(.47,.56,marble));
        skin+=gold*scales*.45*smoothstep(.126,.186,x);
        c=skin*(.21+.79*sqrt(max(0.,1.-u*u)))+gold*.49*ink(u-.25*sin(beat-5.*x),.12);
        c*=1.-.69*ink(x-.174+.034*u*u,.009);
        c=mix(c,vec3(.019),oval(vec2(x,y),vec2(.085,.072),vec2(.021,.016)));
        c+=gold*oval(vec2(x,y),vec2(.078,.076),vec2(.008,.007));
    }
    return c;
}
vec3 koiFilm(vec2 q,float t){
    vec2 p=(q-vec2(.5,.572))*vec2(1.29,1.);
    vec2 flow=p*3.+vec2(.153*t,-.17*t);
    float light=fbm(flow+fbm(flow*1.63+.24*t)*2.);
    vec3 c=vec3(.006,.014,.126)+vec3(.027,.591,.693)*light*light;
    c+=vec3(.119,.738,.942)*ink(light-.551,.043)*.54;
    vec2 shoal=turn(-.72*t)*p*vec2(1.04,1.19);
    float wave=.039*cos(t*2.31);
    c=carp(c,shoal-vec2(-.109,.233+wave),t*6.,vec3(1.71,.172,.02));
    c=carp(c,-shoal-vec2(-.109,.239-wave),t*6.7+1.,vec3(1.38,.023,.149));
    vec2 bubbles=(p+vec2(.038*t,-.193*t))*9.;
    float rad=hash(floor(bubbles));
    c+=vec3(.486,.923,1.37)*step(.73,rad)*ring(fract(bubbles)-.5,rad*.214,.022)*.59;
    c+=vec3(.743,1.,1.2)*flecks(flow,5.,t);
    return caption(c,q,21,t,vec3(1.53,1.43,.9));
}

vec3 pursuit(vec2 q,float t){
    vec3 gold=vec3(1.82,.667,.046),ice=vec3(.025,.819,1.8),red=vec3(2.,.036,.152);
    vec2 p=turn(.112*sin(t*1.47))*((q-vec2(.5+.15*sin(t),.541))*vec2(1.4,1.));
    float d=max(abs(p.x),abs(p.y)*1.37);
    float depth=1./(.086+d);
    vec2 u=vec2(atan(p.y,p.x),depth-t*4.5);
    vec3 c=vec3(.07,.012,.13)+gold*.56*exp(-5.8*d);
    vec2 g=vec2(18.*u.x,u.y*1.32);
    float lit=hash(floor(g));
    c+=mix(ice,red,step(.68,lit))*step(.48,lit)*step(.37,fract(g.x))*
       step(.16,fract(g.y))*(.21+.86*lit);
    c+=gold*1.14*ink(fract(u.y*.38)-.5,.041);
    c+=ice*.52*ink(fract(8.*u.x)-.5,.091);
    c+=vec3(1.7,1.41,1.)*exp(-42.*d*d);
    // Banked air racer, twin drives and two tapering exhaust plumes.
    float a=sin(t*2.13);
    vec2 h=turn(-a*.32)*(p-vec2(.193*a,-.122+.061*cos(3.*t)));
    h*=.967+.18*sin(1.37*t);
    h.x=abs(h.x);
    float body=mask(h.y-.118+.541*h.x)*mask(-h.y-.091+.21*h.x)*mask(h.x-.347);
    c=mix(c,vec3(.018,.006,.062)+ice*.471*ink(h.y-.11+.561*h.x,.036),body);
    c+=gold*ink(h.y-.038+.304*h.x,.012)*body;
    c+=red*ink(h.y+.071-.21*h.x,.009)*body;
    vec2 jet=h-vec2(.136,-.046);
    if(jet.y<0.)c+=ice*exp(8.*jet.y-37.*abs(jet.x+.28*jet.y))*(1.+.23*cos(t*29.));
    c+=ice*ring(jet,.048,.009)+vec3(1.6)*exp(-650.*dot(jet,jet));
    return caption(c,q,28,t,vec3(1.76,1.07,.361));
}

vec3 bloomFilm(vec2 q,float t){
    vec2 p=(q-vec2(.5,.565))*vec2(1.35,1.);
    p*=.898+.19*cos(t*1.35);
    float a=atan(p.y,p.x),d=length(p);
    vec3 c=vec3(.055,.002,.053)+vec3(.54,.047,.13)*exp(-4.*d);
    for(int i=0;i<6;i++){
        float n=float(i);
        float u=a+t*(.51-.154*n)+d*2.72+n*.627;
        float h=.5+.5*cos(u*(7.+n));
        float r=(.432-.063*n)*(.71+.293*h+.113*sin(t*2.13+n));
        float ridge=d-r;
        vec3 facet=.51+.49*cos(vec3(.5,3.7,5.1)+n*.946+3.*a+1.48*t);
        c=mix(c,facet*(.37+.57*h)*exp(min(0.,ridge*16.)),mask(ridge)*.85);
        c+=(facet+.23)*(.95*ink(ridge,.015)+.56*ink(ridge+.021,.005));
    }
    c+=vec3(1.8,1.133,.417)*(exp(-52.*d*d)+flecks(turn(.393*t)*p,31.,t));
    return caption(c,q,39,t,vec3(1.62,1.253,.8));
}

vec3 radio(vec2 q,float t){
    float bass=pow(.5+.5*cos(12.56*t),4.);
    vec2 p=q-.5;
    p*=.91+.148*sin(t*1.57)-.035*bass;
    p.x+=.089*sin(t*2.11);
    vec3 c=record(p+.5,t);
    float bar=floor(q.x*67.);
    float h=.28+.58*noise2(vec2(bar,t*4.));
    c+=vec3(.143,.814,1.53)*step(q.y+.06,h)*step(.411,fract(q.x*67.))*
       step(.21,fract(q.y*47.))*smoothstep(.344,.49,abs(q.x-.5));
    float y=.058+.038*sin(q.x*26.+t*6.7)*cos(8.7*q.x-t*4.83);
    c+=vec3(1.33,.21,.424)*ink(q.y-y,.011);
    c+=vec3(.79,.947,1.64)*flecks(q+vec2(.17,-.087)*t,22.,t);
    return mix(c,c.brg,.58*smoothstep(.3,.87,sin(t*1.79)));
}
)GLSL"
