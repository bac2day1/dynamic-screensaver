R"GLSL(
// Food, fashion and characters, each animated in its own local shot time.
vec3 firepotFilm(vec2 q,float t){
    vec2 p=(q-vec2(.49,.454))*vec2(1.18,1.);
    p*=1.-.147*sin(.78*t);
    vec3 gold=vec3(1.71,.712,.079),rice=vec3(1.74,1.43,.871);
    vec3 c=mix(vec3(.481,.023,.043),vec3(1.18,.072,.039),q.y);
    c+=.162*mask(.37-fract(atan(p.y,p.x)*4.+t*.21));
    float broth=length(p*vec2(1.,2.66));
    float bowl=mask(length(p*vec2(1.,1.46))-.393)*mask(p.y);
    c=mix(c,vec3(.048,.011,.044)+.141*ink(p.x+.22,.093),bowl);
    c+=gold*ink(broth-.397,.016);
    c=mix(c,gold*(.46+.39*noise2(p*16.+t*.38)),mask(broth-.382));
    float lift=.278+.138*sin(t*1.61);
    for(int j=0;j<6;j++){
        float k=float(j);
        float noodle=ink(p.x-.046-.018*k-.012*sin(t*4.+p.y*29.+k),.011);
        c+=rice*noodle*mask(p.y-lift)*step(.009,p.y);
    }
    for(int j=0;j<2;j++){
        vec2 tip=vec2(.031,lift-.012*j);
        c=mix(c,vec3(.084,.023,.028),line(p,tip,tip+vec2(.56,.098+.064*j),.012));
    }
    vec2 egg=turn(.36)*(p+vec2(.149,-.028));
    c=mix(c,rice,oval(egg,vec2(0),vec2(.124,.084)));
    c=mix(c,gold,oval(egg,vec2(.017,0),vec2(.063,.059)));
    c+=vec3(.57)*mask(-p.y+.068)*ink(p.x+.169-.062*sin(p.y*18.-t*3.),.083);
    return brand(c,q,93,13,t,rice);
}
vec3 ryftFilm(vec2 q,float t){
    float beat=sin(2.*t);
    vec3 lime=vec3(.83,1.43,.064);
    vec2 p=turn(-.31+.39*sin(t*.86))*(q-vec2(.51,.539+.055*beat));
    p.x*=1.086+.13*cos(1.28*t);
    vec3 c=lime*(.61+.26*q.y+.16*step(.57,fract(7.*q.x+9.*q.y+t*3.)));
    float bottom=-.142+.067*smoothstep(.16,.416,p.x);
    float top=.037+.164*exp(-sq((p.x+.193)/.152))-.044*p.x;
    float shoe=max(max(bottom-p.y,p.y-top),abs(p.x)-.381+.037*sq(p.y*6.));
    c=mix(c,vec3(.019,.027,.091)+.121*noise2(p*112.)+.111*ink(p.y-top,.071),mask(shoe));
    float foam=mask(shoe-.004)*step(p.y,bottom+.046);
    c=mix(c,vec3(1.27,1.24,1.21)*(.68+.32*step(.19,fract(37.*p.x))),foam);
    for(int i=0;i<4;i++){
        vec2 a=vec2(-.149+.046*i,.074-.014*i);
        c+=vec3(.88)*line(p,a,a+vec2(.046,.015),.009);
    }
    c+=lime*emblem(4,(p+vec2(.119,.023))*vec2(3.49,6.18));
    c+=vec3(1.16,.126,.037)*line(p,vec2(.037,-.055),vec2(.284,-.02),.014);
    return brand(c,q,52,41,t,vec3(1.5));
}
vec3 lyraFilm(vec2 q,float t){
    vec3 rose=vec3(1.63,.203,.631),aqua=vec3(.12,1.53,1.62);
    vec2 p=turn(.144*sin(t*1.38))*(q-vec2(.5,.571+.034*sin(t*2.1)))*vec2(1.28,1.);
    vec3 c=mix(rose,vec3(.306,.079,1.71),q.x);
    c+=.24*step(.46,fract(length(p)*11.-t));
    vec2 a=vec2(abs(p.x),p.y);
    float ear=mask(abs(a.x-.279-.24*a.y)-.16+.43*a.y)*step(.023,a.y)*mask(a.y-.337);
    float head=oval(p,vec2(0,-.046),vec2(.399,.293));
    c=mix(c,vec3(1.21,1.16,1.53),max(head,ear));
    c=mix(c,rose,ear*step(.154,p.y)*ink(a.x-.317,.057));
    c=mix(c,vec3(.028,.017,.076),oval(p,vec2(0,-.048),vec2(.35,.235)));
    vec2 eye=p-vec2(.044*sin(t*1.84),.018*cos(t*1.47));
    eye.x=abs(eye.x)-.144;
    float blink=1.-.93*pow(.5+.5*cos(t*2.793),61.);
    c+=aqua*oval(eye,vec2(0,-.031),vec2(.034,.078*blink));
    c+=rose*oval(a,vec2(.223,-.113),vec2(.037,.014));
    c+=rose*line(a,vec2(.0,-.124),vec2(.056,-.153-.014*sin(t*9.)),.011);
    return brand(c,q,54,23,t,vec3(1.57,1.41,1.53));
}
vec3 teaFilm(vec2 q,float t){
    vec3 jade=vec3(.075,.527,.283),milk=vec3(1.56,1.29,.847);
    vec2 p=(q-vec2(.5,.554))*vec2(1.32,1.);
    p*=.96+.19*sin(.77*t);
    vec3 c=jade*(.36+.86*fbm(q*3.2+.074*t));
    float d=length(p);
    c+=milk*.38*ink(d-.344,.006);
    c=mix(c,milk,ring(p-vec2(.326,0),.084,.026));
    c=mix(c,milk,mask(d-.313));
    float a=atan(p.y,p.x)+.74*t-11.*d;
    float swirl=sin(54.*d+.92*sin(4.*a)+t*3.);
    vec3 foam=mix(jade,milk,.26+.53*smoothstep(.26,.76,swirl));
    c=mix(c,foam,mask(d-.281));
    c+=.33*ink(d-.241,.021);
    for(int j=0;j<4;j++){
        vec2 leaf=turn(t+1.53*j)*(p+vec2(.491-.311*j,fract(t*.292+.221*j)-.53));
        c=mix(c,vec3(.56,.98,.163),oval(leaf,vec2(0),vec2(.038,.097)));
    }
    return brand(c,q,92,29,t,milk);
}
)GLSL"
