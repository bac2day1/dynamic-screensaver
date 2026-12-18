R"GLSL(
// All detail is evaluated on the deformed head in metres. Lid and brow
// contours are filtered to remain stable when the face spans only a few pixels.
float skinMask(float d,float aa){return 1.-smoothstep(-aa,aa,d);}
vec3 complexion(vec2 st,float seed,vec3 skin,vec3 light,vec3 rim,vec3 n,vec3 v){
    vec2 q=vec2(abs(st.x),st.y);
    float aa=clamp(.46*fwidth(q.x)+.27*fwidth(q.y),.0006,.0064);
    float x=q.x,y=q.y;
    float variation=hash(vec2(seed,3.21));
    float age=hash(vec2(seed,46.23));
    float cheek=exp(-sq((x-.044)*42.)-sq((y-.12)*51.));
    vec3 tint=skin*mix(vec3(.91,.84,.74),vec3(1.01,.94,.86),variation);
    tint*=1.+.068*(noise2(st*312.+seed)-.5);
    tint*=vec3(1.+.156*cheek,1.-.137*cheek,1.-.055*cheek);
    vec3 lit=tint*(light*.693+vec3(.105,.068,.047));
    float edge=pow(1.-sat(dot(n,v)),3.);
    lit+=rim*edge*vec3(.334,.117,.089);
    lit+=tint*vec3(.047,.072,.104)*sat(n.y+.24)*(.57+.43*cheek);
    if(seed<.5||y<.037)return lit;
    float time=T+seed*.829;
    float width=.0127+.0026*variation;
    float gaze=.0025*sin(1.81*time)+.0016*sin(.84*time);
    float dx=x-(.0305+.0047*variation);
    float eye=dx/width;
    float dy=y-.147-.0013*eye;
    float blinkPhase=fract(time/(2.65+2.17*variation));
    float blink=1.-smoothstep(.003,.029,abs(blinkPhase-.49));
    float open=1.-.97*blink;
    float arc=max(0.,1.-eye*eye);
    float top=(.0049*open-.002*blink)*arc;
    float bottom=-.0032*arc;
    float socket=exp(-sq(.683*eye)-sq((dy-.003)/.012));
    float fold=exp(-sq((dy-top-.0038)/.0022)-sq(eye));
    lit*=1.-.343*socket-.172*fold;
    float lower=exp(-sq((dy-bottom+.005)/.0026)-sq(eye*.9));
    float smileLine=exp(-sq((x-.016+.337*(y-.113))/.0031)-sq((y-.096)/.018));
    lit*=1.-(.046+.146*age)*lower-age*.144*smileLine;
    lit+=tint*.031*exp(-sq((dy+.014)/.005)-sq((dx-.007)/.016));
    float shape=max(max(dy-top,bottom-dy),abs(dx)-width);
    float iris=length(vec2(dx-gaze*sign(st.x),dy-.0009));
    vec3 white=vec3(.386,.348,.329);
    vec3 pigment=mix(vec3(.076,.096,.096),vec3(.207,.096,.034),variation);
    vec3 eyeball=mix(white,pigment,skinMask(iris-.006,aa));
    eyeball=mix(eyeball,vec3(.009),skinMask(iris-.0034,aa));
    eyeball*=vec3(.115)+light*.51;
    eyeball+=vec3(.164,.191,.223)*exp(-sq((dx-gaze*sign(st.x)+.002)/.0018)-sq((dy-.0021)/.0015));
    lit=mix(lit,eyeball,skinMask(shape,aa)*open);
    float lash=skinMask(abs(dy-top)-.0012,aa)*skinMask(abs(dx)-width,aa);
    float browY=.161+.006*variation+.005*max(0.,1.-sq((dx-.004)/.025))-.002*eye;
    float eyebrow=skinMask(abs(y-browY)-(.0021-.00091*eye),aa)*skinMask(abs(dx)-.022,aa);
    eyebrow*=smoothstep(-.022,-.014,dx);
    lit*=1.-.85*max(lash,eyebrow);
    // Occlusion along the nose, philtrum and lower lip retains the facial relief in shadow.
    float nose=exp(-sq((x-.014)*131.)-sq((y-.126)*60.));
    float philtrum=exp(-sq(x*215.)-sq((y-.102)*173.));
    float under=exp(-sq(x*63.)-sq((y-.075)*232.));
    lit*=1.-.209*nose-.231*philtrum-.226*under;
    lit+=tint*vec3(.052,.072,.089)*exp(-sq(x*142.)-sq((y-.129)*48.));
    lit*=1.-.094*exp(-sq((y-.108)*291.)-sq(x*69.));
    float nostril=length(vec2(x-.009,(y-.11)*1.95));
    lit*=1.-.86*skinMask(nostril-.0037,aa);
    float smile=.0004+.0022*sin(time*.836);
    float lipY=y-.086-smile*sq(x/.022)+.0015*exp(-sq(x/.004));
    float span=1.-smoothstep(.017,.024,x);
    float volume=(.0037+.002*variation)*max(.0,1.-sq(x/.024));
    float mouth=skinMask(abs(lipY)-volume,aa)*span;
    lit*=mix(vec3(1.),vec3(.953,.719,.761)*(.91-.152*tanh(lipY*645.)),mouth);
    lit+=vec3(.051,.034,.036)*exp(-sq((lipY+.0027)*916.)-sq(x*76.));
    lit*=1.-.69*skinMask(abs(lipY)-.00145,aa)*span;
    if(variation<.29){
        float beard=skinMask(y-(.082+.052*smoothstep(.022,.069,x)),.009);
        beard+=.66*exp(-sq((y-.097)/.005)-sq(x/.023));
        lit*=1.-.57*beard*(.57+.43*noise2(st*454.+seed));
    }
    lit*=1.-.162*exp(-sq((x-.022)/.004)-sq((y-.086-smile)/.004));
    lit*=1.-.152*smoothstep(.183,.217,y);
    float glint=pow(sat(dot(n,normalize(v+vec3(-.31,.75,.58)))),31.);
    lit+=skin*vec3(.085,.082,.079)*exp(-sq((y-.116)*22.)-sq(x/.008));
    return lit+vec3(.044,.037,.029)*glint;
}
)GLSL"
