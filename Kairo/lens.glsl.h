R"GLSL(
layout(binding=3) uniform sampler2D streakTexture;
layout(binding=2) uniform sampler2D atmosphereTex;
in vec2 uv;out vec4 pixel;
vec3 tone(vec3 c){
    c=max(vec3(0.),c);
    return clamp(c*(2.51*c+.03)/(c*(2.43*c+.59)+.14),0.,1.);
}
// Recover view-space points from perspective depth, then integrate contact occlusion.
vec3 unproject(vec2 q){
    float z=.06/(1.00005-textureLod(sceneDepth,q,0.).r);
    return vec3((q-.5)*vec2(view.x,1.)*gate()+aim(),1.)*z;
}
float occlusion(vec2 q){
    vec3 p=unproject(q);
    if(p.z>110.)return 1.;
    vec3 n=normalize(cross(dFdy(p),dFdx(p)));
    float seed=hash(gl_FragCoord.xy)*6.28;
    vec2 d=vec2(cos(seed),sin(seed));
    float s=0.;
    for(int j=0;j<12;j++){
        float r=.09+.84*sq(float(j)/11.);
        vec3 delta=unproject(q+d*r/(vec2(view.x,1.)*p.z*gate()))-p;
        float a=length(delta);
        s+=sat((dot(n,delta)-.011)/(a+.002)-.086)*max(0.,1.-a*.61);
        d=mat2(-.737,.676,-.676,-.737)*d;
    }
    return exp(-s*.224);
}
// A 14 ms shutter and slightly elongated circle of confusion. A tap
// behind a moving subject cannot smear the distant street over its body.
vec3 expose(vec2 q,vec2 ca){
    vec3 color=vec3(texture(beauty,q+ca).r,texture(beauty,q).g,texture(beauty,q-ca).b);
    vec2 vel=texture(motionImage,q).rg;
    float z=unproject(q).z;
    float focus=19.+3.*sin(.042*T);
    float radius=min(.0043,abs(1./max(z,.23)-1./focus)*.015)/span;
    if(z>focus)radius=min(radius,.73*view.y);
    vec2 axis=radius*vec2(.83/view.x,1.23);
    if(length(vel)+radius<view.y*.28)return color;
    vec2 spin=vec2(1,0);
    float weight=1.;
    for(int i=0;i<8;i++){
        float t=(float(i)+.5)/8.;
        vec2 p=q+vel*(t-.5)+spin*axis*sqrt(t);
        float sampleZ=unproject(p).z;
        float w=1.-.91*smoothstep(.07,.22,abs(sampleZ-z)/z);
        color+=textureLod(beauty,p,0.).rgb*w;
        weight+=w;
        spin=mat2(-.737,.676,-.676,-.737)*spin;
    }
    return color/weight;
}
void main(){
    vec2 q=uv,v=q-.5;
    vec2 ca=v*dot(v,v)*view.y*1.19;
    vec3 c=expose(q,ca);
    vec3 soft=texture(bloom[0],q).rgb*.054+texture(bloom[1],q).rgb*.059+
        texture(bloom[2],q).rgb*.079+texture(bloom[3],q).rgb*.092+
        texture(bloom[4],q).rgb*.116+texture(bloom[5],q).rgb*.132;
    vec3 streak=texture(streakTexture,q).rgb;
    vec3 ghosts=vec3(0);
    for(int i=0;i<4;i++){
        float m=.38+float(i)*.47;
        vec2 coord=.5-offset-(q-.5+offset)*m;
        vec3 a=texture(bloom[3],coord).rgb;
        float hot=smoothstep(.8,1.94,max(max(a.x,a.y),a.z));
        ghosts+=a*hot*.019*step(max(abs(coord.x-.5),abs(coord.y-.5)),.499);
    }
    vec4 air=texture(atmosphereTex,q);
    c=c*air.a*occlusion(q)+air.rgb*.78+soft*.38+streak*vec3(.132,.306,.57)+ghosts*.53;
    // Local halation is strongest at the boundary of a hot light source.
    vec3 halo=max(vec3(0.),texture(bloom[2],q).rgb*.91-.19);
    c+=halo*vec3(.173,.082,.056);
    c*=1.-.87*dot(v,v);
    // A film shoulder: hold hue through the midtones, bleed the brightest
    // coloured sources toward white and retain a faint blue-black toe.
    c*=vec3(1.042,1.07,1.012)*mix(.832,.68,day());
    float y=lum(c);
    c=mix(c,vec3(y),.061+.056*smoothstep(1.1,4.1,y));
    c=tone(max(vec3(0.),c-.013));
    c=pow(max(vec3(.00028,.00055,.0011),c),vec3(.497));
    float grain=hash(gl_FragCoord.xy+mod(floor(T*30.),131.))-.5;
    pixel=vec4(c+(.008+.014*sqrt(sat(lum(c))))*grain,1.);
}
)GLSL"
