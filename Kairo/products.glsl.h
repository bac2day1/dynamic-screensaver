R"GLSL(
// Product films use the same local clock and marks as the street displays.
vec3 echoSpot(vec2 q,float t){
    float beat=pow(.5+.5*cos(t*12.),4.);
    vec2 p=turn(.31*sin(t*.77))*(q-vec2(.5,.546+.022*beat))*vec2(1.22,1.);
    p*=1.06-.287*smoothstep(3.46,4.3,t)*(1.-smoothstep(7.7,8.47,t));
    vec3 neon=vec3(.085,1.42,1.68),peach=vec3(1.64,.242,.083);
    float wave=noise2(vec2(floor(q.x*48.)*.47,t*3.));
    vec3 c=mix(peach,neon,q.x)*(.11+(.26+.4*beat)*mask(abs(q.y-.57)-.31*wave)*step(.24,fract(48.*q.x)));
    // Paired free-floating transducers with a standing wave between them.
    vec2 ear=vec2(abs(p.x)-.298-.031*beat,p.y);
    float waveY=.106*sin(27.*p.x+4.*t)*cos(5.*p.x)*(.35+.65*beat);
    c+=neon*ink(p.y-waveY,.018)*mask(abs(p.x)-.29);
    ear=turn(.26*sin(t))*ear;
    float d=length(ear*vec2(1.31,1.));
    vec3 shell=vec3(.021,.029,.074)+.63*ink(d-.161,.035);
    shell+=mix(peach,neon,step(0.,p.x))*ink(d-.121,.018+.017*beat);
    shell+=vec3(1.39)*emblem(13,ear*vec2(6.2,4.6));
    c=mix(c,shell,mask(d-.184));
    return brand(c,q,61,41,t,vec3(1.61,1.33,1.18));
}
vec3 northVista(vec2 p,float t){
    vec3 snow=vec3(.79,1.17,1.52),mint=vec3(.096,1.62,.89);
    vec3 c=mix(vec3(.381,.223,.372),vec3(.004,.009,.068),smoothstep(.47,.92,p.y));
    c+=snow*flecks(p,57.,.13*t)*.41;
    for(int i=0;i<3;i++){
        float k=float(i),u=p.x+.18*k+.026*sin(.41*t+k);
        float y=p.y-.822+.049*k-.127*sin(u*4.4+.23*t)-.069*noise2(vec2(6.*u,t*.14));
        float curtain=fbm(vec2(57.*u+sin(y*5.),.31*t))+.26*noise2(vec2(113.*u,.12*t));
        c+=mix(mint,vec3(.44,.146,1.37),sat(4.1*y))*smoothstep(-.029,.011,y)
            *exp(-13.*abs(y))*(.06+.46*curtain*curtain);
    }
    vec2 moon=p-vec2(.946,.757);
    c+=snow*(.27*exp(-12.*length(moon))+mask(length(moon)-.048)*(.64+.69*fbm(moon*59.)));
    for(int i=0;i<3;i++){
        float k=float(i),x=p.x*(1.31+.47*k)+9.*k;
        float ridge=.643-.084*k-.167*abs(sin(x*3.92+.33*k))+.218*(fbm(vec2(8.*x,9.*k))-.43);
        ridge+=.053*(fbm(vec2(x*47.,17.*k))-.47);
        if(i==0)ridge+=.104*exp(-sq((p.x-.529)*6.));
        float h=ridge-p.y;
        if(h<-.005)continue;
        vec2 rock=vec2(x+.31*p.y+.106*abs(sin(12.*x+3.*p.y)),p.y);
        float folds=fbm(rock*vec2(52.,13.)+fbm(rock*14.)*3.73);
        float sunlight=smoothstep(.36,.77,folds+.09*sin(x*8.));
        float frost=smoothstep(.41,.64,folds+.21*sunlight-.62*h);
        vec3 face=mix(vec3(.009,.022,.068),mix(snow*.29,vec3(1.14,.77,.641),sunlight),frost);
        face*=.42+.69*noise2(rock*67.)+.34*noise2(rock*123.);
        c=mix(c,mix(face,vec3(.196,.227,.397),.37-.17*k),mask(-h));
    }
    float fog=fbm(p*vec2(5.,28.)+vec2(.056*t,0.));
    c=mix(c,vec3(.49,.49,.734),.77*fog*exp(-sq((p.y-.461)*14.)));
    float village=p.y-.428-.065*noise2(vec2(p.x*6.,2.));
    c+=vec3(2.43,.922,.231)*flecks(p,89.,0.)*exp(-sq(village*29.));
    for(int i=0;i<3;i++){
        float k=float(i),x=p.x*(61.-15.*k)+k*.38;
        float seed=hash(vec2(floor(x),k));
        float height=.367+.085*seed-.042*k+.49*sq(p.x-.64);
        float u=(height-p.y)*(5.4-.87*k);
        float branches=abs(fract(x)-.5)-u*(.47+.49*fract(7.*u)+.68*noise2(vec2(x*3.,u*31.)));
        c=mix(c,vec3(.012,.032,.077)*(.97-.32*k)+snow*.13*ink(branches,.047),mask(branches));
    }
    return c;
}
vec3 summitSpot(vec2 q,float t){
    // View from the thermal pool: the same panorama continues below the
    // infinity lip, displaced by two intersecting trains of surface waves.
    vec2 p=q*vec2(1.33,1.);
    vec3 brass=vec3(1.86,.703,.136),ice=vec3(.43,1.42,1.71);
    float depth=.414-p.y;
    float reach=1./(.26+max(depth,0.));
    vec2 water=vec2((p.x-.665)*reach*6.,reach*13.);
    float waves=fbm(water+vec2(.32,-.71)*t)+.53*fbm(water*vec2(2.3,1.7)+vec2(-.43,.39)*t);
    vec2 reflected=vec2(p.x, .414+depth*1.3);
    reflected+=vec2(.019,.19)*(waves-.76)*smoothstep(.0,.23,depth);
    vec3 c=northVista(depth>0.?reflected:p,t);
    if(depth>0.){
        vec3 pool=vec3(.004,.093,.142)+ice*.37*exp(-12.*depth);
        float light=ink(waves-.84,.079)*smoothstep(.48,.96,waves);
        pool+=ice*.31*light+vec3(.16,.674,.611)*sq(waves)*.17;
        c=mix(c,pool,.37+.56*depth);
        c+=ice*ink(depth-.011,.006)*.48;
    }
    float mist=fbm(p*vec2(6.,21.)+vec2(.067*t,-.049*t)+.78*waves);
    c+=ice*.22*smoothstep(.31,.71,mist)*exp(-sq((depth+.024)*17.));
    // Receding slate coping, bronze lanterns and their warm reflections.
    for(int i=-1;i<=1;i+=2){
        float s=float(i),x=s*(p.x-.665);
        float curb=x-.391-.83*depth;
        if(curb>0.&&depth>-.018){
            float grain=fbm(vec2(x*44.,reach*19.));
            float joint=ink(fract(reach*2.4)-.5,.048);
            c=vec3(.046,.069,.114)*(.43+grain-.41*joint);
            c+=ice*.19*ink(curb-.012,.008)+brass*.24*ink(curb-.029,.007);
        }
        for(int j=0;j<3;j++){
            float k=float(j),scale=.058+.031*k;
            float y=.4-.042*k-.017*k*k;
            vec2 a=(vec2(x,p.y)-vec2(.462+.044*k+.019*k*k,y))/scale;
            float flicker=.82+.18*noise2(vec2(3.*t,7.*s+k));
            c+=brass*.31*flicker*exp(-length(a*vec2(1.5,2.36))*1.71);
            c*=1.-.71*exp(-sq(a.y*12.)-sq(a.x*2.7));
            if(a.y>0.&&a.y<1.&&abs(a.x)<.211-.056*a.y){
                float lens=mask(abs(a.x)-.153+.048*a.y)*mask(abs(a.y-.53)-.37);
                c=vec3(.021,.016,.029)+brass*.26*ink(a.y-.96,.031);
                c+=brass*lens*flicker*(.28+1.26*ink(a.x,.17))*(.76+.23*cos(39.*a.y));
            }
            if(depth>0.&&curb<0.)c+=brass*1.24*exp(-sq((a.x+.68*(waves-.74))*2.7))*sq(waves);
        }
    }
    c*=.14+.86*smoothstep(.017,.331,p.y);
    c+=vec3(1.72,1.66,1.51)*label(49,q,vec2(.5,.183),vec2(.489,.142));
    return c+ice*label(10,q,vec2(.5,.081),vec2(.216,.049));
}
vec3 prismSpot(vec2 q,float t){
    vec2 p=turn(.18*sin(1.14*t))*(q-vec2(.5,.55))*vec2(1.08,1.);
    p*=1.+.21*sin(.713*t);
    vec3 c=mix(vec3(.921,.242,.086),vec3(1.79,.81,.311),q.y);
    c+=.24*ink(fract(1.7*(p.x+p.y)-.41*t)-.5,.072);
    float edge=length(vec2(p.x,(p.y-.15*p.x*p.x)*2.34))+.073*exp(-sq(p.x*11.))*step(p.y,0.);
    vec3 lens=.24+.23*cos(vec3(1.,4.,6.)+p.y*12.+1.34*sin(t*.92));
    float city=floor((p.x+t*.093)*37.);
    lens*=1.-.789*mask(p.y+.13-hash(vec2(city,5.))*.15);
    lens+=vec3(.83,.473,.65)*ink(p.x-.62*p.y-.56*cos(t*1.3),.08);
    lens+=vec3(.81,.42,.173)*ink(edge-.397,.016);
    vec2 reticle=p-vec2(.211*sin(t),.032+.052*cos(t*1.3));
    lens+=vec3(.17,1.51,1.78)*(ring(reticle,.063,.005)+ink(reticle.y,.007)*mask(abs(reticle.x)-.096));
    c=mix(c,vec3(.026,.018,.041),mask(edge-.458));
    c=mix(c,lens,mask(edge-.425));
    c+=vec3(.38,1.46,1.76)*line(p,vec2(-.25,.163),vec2(.245,.163),.008);
    return brand(c,q,62,42,t,vec3(1.62,1.53,1.342));
}
vec3 nexaSpot(vec2 q,float t){
    vec3 blue=vec3(.087,1.41,1.83),lilac=vec3(1.36,.22,1.68);
    vec2 p=(q-vec2(.5,.667+.047*sin(2.*t)))*vec2(1.26,1.);
    vec3 c=mix(vec3(.16,.037,.51),vec3(.011,.026,.117),q.y);
    c+=blue*.43*exp(-4.*length(p))+lilac*flecks(p,13.,t)*.51;
    vec2 pin=(q-vec2(.5,.316))*vec2(1.3,1.);
    float facet=abs(pin.x)+1.47*abs(pin.y);
    c+=blue*.34*mask(abs(pin.x)-.79*pin.y)*mask(p.y)*mask(-pin.y);
    c=mix(c,mix(lilac,blue,.27+.39*step(0.,pin.x)+.31*step(0.,pin.y)),mask(facet-.14));
    c+=vec3(1.7)*ink(facet-.142,.016)+blue*exp(-34.*length(pin-vec2(0,.084)));
    vec2 wing=turn(.14*sin(2.3*t))*p;
    wing.x*=1.17+.48*cos(t*4.36);
    float shape=emblem(10,wing);
    vec3 veil=mix(blue,lilac,.49+.46*sin(16.*length(wing)-t*2.));
    c+=shape*(veil*(.64+.26*cos(147.*wing.y))+.71*ink(sin(11.*atan(wing.y,abs(wing.x))),.25));
    c+=blue*line(wing,vec2(0,-.164),vec2(0,.139),.013);
    return brand(c,q,58,20,t,vec3(1.28,1.78,1.74));
}
)GLSL"
