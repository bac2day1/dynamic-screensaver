R"GLSL(
// Moving artwork for the street displays. Time is local to a showing, including
// the tail of the preceding clip while a screen switches feeds.
mat2 turn(float a){float c=cos(a),s=sin(a);return mat2(c,s,-s,c);}
float ink(float x,float width){return 1.-smoothstep(0.,width,abs(x));}
float mask(float x){return 1.-smoothstep(-.003,.003,x);}
vec3 caption(vec3 c,vec2 q,int word,float t,vec3 hue){
    float a=.25+.75*smoothstep(.02,.64,t);
    float x=.5-.25*sq(1.-a);
    float size=.55+.09*sin(.53*t);
    vec2 p=q-vec2(x,.118);
    float fade=mask(boxDist(p,vec2(.465,.089)))*smoothstep(.0,.86,t);
    c=mix(c,c*.177,fade*.64);
    c+=hue*label(word,q,vec2(x,.118),vec2(size,.105))*a;
    float u=abs(p.x)-.389;
    c+=hue*(.4+.6*cos(16.*p.x+2.*t))*ink(p.y,.006)*ink(u,.068);
    return c;
}
float flecks(vec2 uv,float scale,float t){
    vec2 q=uv*scale;
    vec2 k=floor(q);float a=hash(k);
    vec2 p=fract(q)-.5+vec2(a-.5,hash(k+81.)-.5)*.72;
    return step(.69,a)*(.6+.4*sin(t*3.+a*217.))*exp(-dot(p,p)*94.);
}
vec3 sunset(vec2 q,float t){
    vec2 p=vec2(q.x*1.36,q.y);
    float pan=t*.063;
    vec2 sun=vec2(.82+.187*sin(t*.51),.664+.081*cos(.62*t));
    float r=length(p-sun);
    vec3 c=mix(vec3(.974,.093,.044),vec3(.131,.002,.146),q.y*q.y);
    c+=vec3(.574,.205,.054)*exp(-r*2.81);
    float disk=mask(r-.269);
    c+=vec3(1.57,1.12,.487)*disk*(1.-.41*step(.83,fract(q.y*41.))*step(q.y,.65));
    float cloud=fbm(vec2(p.x*3.+t*.143,p.y*19.)+.39*fbm(p*5.));
    c=mix(c,vec3(.557,.067,.108),smoothstep(.414,.767,cloud)*.53);
    float water=.321+.021*sin(t*.482);
    for(int i=0;i<4;i++){
        float j=float(i);
        float u=p.x*(1.8+.4*j)+pan*(.37+.39*j);
        float h=water+.126-.087*j+(.331-.037*j)*fbm(vec2(u,9.+j*31.));
        h+=.067*(sin(u*1.62)+.62*cos(u*4.14));
        h-=.141*exp(-sq((p.x-sun.x)*3.));
        vec3 tint=mix(vec3(.592,.035,.123),vec3(.035,.005,.084),j*.323);
        tint+=vec3(.285,.064,.069)*ink(p.y-h,.038);
        c=mix(c,tint,mask(p.y-h));
    }
    if(q.y<water){
        float ripple=noise2(p*vec2(24.,192.)+vec2(-t*1.24,t*2.92));
        float ref=exp(-sq((p.x-sun.x+(.5-ripple)*.34)*5.45));
        c=vec3(.056,.012,.108)+vec3(1.,.193,.033)*(.053+.86*ref)*(.39+1.52*ripple*ripple);
        c+=vec3(1.1,.614,.063)*step(.71,ripple)*ref;
    }
    for(int i=0;i<8;i++){
        float a=float(i);
        vec2 v=p-vec2(fract(.146*t+.49+a*.073)*1.96-.3,.7+.073*sin(a*1.64+t*.82)+.019*a);
        float wing=abs(v.x)*(.247+.568*sin(a*1.77+t*5.1));
        c*=1.-.98*ink(v.y-wing,.004)*mask(abs(v.x)-.029);
    }
    // A maglev passes between the camera and the illuminated estuary.
    vec2 a=vec2(p.x, p.y-.242-.042*p.x);
    c*=1.-.87*max(ink(a.y,.018),step(a.y,0.)*step(.924,fract(p.x*3.19+pan)));
    float nose=mod(t*.843+.43,4.21)-.27;
    vec2 train=vec2(nose-p.x,a.y);
    float height=.085*smoothstep(.0,.183,train.x);
    if(train.x>0.&&train.x<1.97&&train.y>0.&&train.y<height){
        float window=step(.151,fract(train.x*14.))*step(.028,train.y)*step(train.y,.067);
        c=vec3(.031,.009,.071)+window*vec3(1.94,1.07,.347);
        c+=vec3(1.4,.087,.046)*ink(train.y-.016,.008);
    }
    c+=vec3(1.71,.686,.252)*exp(-length(vec2(train.x,5.*(train.y-.018)))*9.);
    return caption(c,q,0,t,vec3(1.81,1.03,.52));
}

vec3 orbital(vec2 q,float t){
    vec2 p=vec2((q.x-.5)*1.38,q.y-.54);
    vec2 drift=p+vec2(.036*t,.009*t);
    float dust=fbm(drift*4.+2.*fbm(drift*2.6));
    vec3 c=vec3(.008,.014,.061)+vec3(.25,.094,.57)*pow(dust,3.)*2.;
    c+=vec3(.54,.78,1.44)*(flecks(drift,24.,t)+flecks(p+vec2(t*.077,0),51.,t)*.56);
    vec2 ctr=vec2(.219*sin(t*.437),.05+.06*cos(.371*t));
    vec2 a=turn(.31+.174*sin(.447*t))*(p-ctr);
    float radius=.28+.057*cos(.628*t);
    vec2 st=a/radius;
    float d=length(st);
    vec3 l=normalize(vec3(cos(t*.647),.214+.42*sin(.47*t),-.045+.68*sin(t*.647)));
    float ringDist=length(st*vec2(1.,3.97));
    float band=mask(1.23-ringDist)*mask(ringDist-2.13);
    vec3 gas=vec3(.96,.486,.272)*band*(.38+.83*noise2(vec2(ringDist*106.,.26*t)));
    gas*=1.-.89*ink(ringDist-1.68,.055);
    gas+=vec3(.61,.798,1.25)*ink(ringDist-2.17,.012);
    if(a.y>0.)c+=gas;
    if(d<1.){
        vec3 n=vec3(st,sqrt(max(0.,1.-d*d)));
        vec2 cloud=vec2(atan(n.x,n.z)*1.47+.48*t,n.y*14.);
        float storm=fbm(cloud+1.48*fbm(cloud*.47));
        float belt=.5+.5*sin(3.73*cloud.y+7.3*storm);
        vec3 albedo=mix(vec3(.024,.129,.541),vec3(.397,.871,1.21),storm*.712+belt*.31);
        c=albedo*(.046+1.56*sat(dot(n,l)));
        c+=vec3(.39,.711,1.45)*pow(d,14.);
    }
    c+=vec3(.128,.619,1.)*exp(-abs(d-1.)*14.);
    if(a.y<=0.)c+=gas;
    vec2 m=a-vec2(.52*cos(t*.839),.136*sin(t*.839));
    float h=length(m)/.074;
    if(h<1.&& (sin(t*.839)<0.||d>1.)){
        vec3 n=vec3(m/.074,sqrt(1.-h*h));
        c=vec3(.92,.89,1.)*(.08+1.1*sat(dot(l,n)))*(.32+.76*fbm(n.xy*5.));
    }
    vec2 sun=a-vec2(cos(.647*t),.41*sin(.73*t))*.427;
    float flare=exp(-length(sun)*17.)+.43*exp(-abs(sun.y)*134.-abs(sun.x)*4.);
    c+=vec3(1.75,1.38,.77)*flare*smoothstep(.87,1.,d);
    return caption(c,q,1,t,vec3(.761,1.03,1.67));
}

vec3 irisFilm(vec2 q,float t){
    vec2 p=(q-vec2(.5+.097*sin(t*1.37),.559+.033*cos(t*1.8)))*vec2(1.37,1.);
    p*=.857+.189*cos(1.26*t);
    float a=atan(p.y,p.x),r=length(p);
    float aperture=.143+.064*sin(1.46*t)+.029*cos(3.27*t);
    vec3 hot=vec3(1.64,.087,.259),blue=vec3(.031,.97,1.55);
    vec3 c=vec3(.021,.004,.036)+hot*.12*exp(-2.6*r);
    c+=blue*.08*step(.928,fract((p.x+p.y)*19.+t*.441));
    if(r<.424){
        float rotor=a+1.42*t;
        float blade=fract(1.91*rotor+r*2.41);
        float id=floor(1.91*rotor+r*2.41);
        c=mix(vec3(.006,.012,.026),vec3(.443,.318,.338),blade*.738+hash(vec2(id,4.))*.176);
        c+=hot*exp(-blade*33.)*.829;
        c*=.18+sat((r-aperture)*8.);
        if(r<aperture){
            float fibre=noise2(vec2(a*72.,r*15.-2.26*t));
            c=blue*(.037+1.5*fibre*fibre)*smoothstep(.04,.096,r);
            c+=hot*ring(p,.072,.006);
        }
    }
    for(int i=0;i<5;i++){
        float j=float(i);
        float theta=a+(i%2==0?-1.:1.)*(.6+.33*j)*t;
        float k=.259+.044*j;
        c+=mix(hot,blue,step(2.,j))*ring(p,k,.004+.003*mod(j,2.))*
           (.13+.81*step(.324,fract(theta*(3.+j*3.)/PI)));
        c+=blue*.46*ink(r-k-.017,.014)*step(.82,fract(theta*19.))*step(.5,sin(3.*theta));
    }
    float laser=p.y-.25*sin(1.92*t);
    c+=blue*(1.47*ink(laser,.009)+.21*exp(-abs(laser)*22.));
    c+=vec3(1.93)*exp(-length(p-vec2(.089,.083))*69.);
    return caption(c,q,3,t,vec3(1.62,.626,.937));
}
)GLSL"
