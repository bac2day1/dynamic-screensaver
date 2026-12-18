R"GLSL(
in vec2 uv; out vec4 pixel;
float lunarBasalt(vec3 n){
    return .54*fbm(n.xy*3.73+n.z*5.)+.31*fbm(n.zy*7.56+n.x*8.)+.15*fbm(n.zx*13.+n.y*14.);
}
vec3 moon(vec3 d,vec3 sky){
    vec3 center=normalize(vec3(lunarPosition(),1.));
    vec3 r=(d*dot(d,center)-center)/.166;
    r.y*=1.104;
    float b=length(r);
    vec3 tint=vec3(1.04,.821,.986);
    if(b<1.){
        float z=sqrt(1.-b*b);
        vec3 n=r-d*z;
        float theta=.091*sin(orbitAngle());
        n.xz=mat2(cos(theta),sin(theta),-sin(theta),cos(theta))*n.xz;
        float basalt=lunarBasalt(n)+.28*(fbm(n.xy*3.4+n.zz*1.9)-.5);
        float fine=fbm(n.xy*34.+n.z*27.);
        float dust=fbm(n.yz*136.+n.x*59.);
        float albedo=.135+.94*smoothstep(.414,.579,basalt+.22*(fine-.5));
        albedo*=.21+.78*fine+.85*dust;
        for(int i=0;i<5;i++){
            float scale=3.35*exp2(float(i));
            vec3 v=n*scale;
            vec3 g=floor(v);
            vec3 rand=textureLod(noiseTex,(g.xy+vec2(13.,47.)*g.z+.5)/256.,0.).rba;
            vec3 x=fract(v)-.5-(rand-.5)*.37;
            float rad=.081+.27*rand.y;
            float a=length(x)/rad;
            float rim=exp(-sq((a-1.)*6.));
            albedo*=1.+(.21+dot(x,vec3(.59,-.67,.3))/rad)*rim-.18*(1.-smoothstep(.55,.95,a));
        }
        vec3 light=normalize(vec3(-.7,.22,-1.));
        float phase=.56+.58*dot(n,light);
        vec3 rock=tint*phase*albedo*.98+vec3(.082,.09,.179)+tint*.69*pow(b,21.);
        sky=mix(sky,rock,(1.-.59*day())*smoothstep(0.,.007,1.-b));
    }
    sky+=tint*(.084*exp(-abs(b-1.)*4.)+.37*exp(-abs(b-1.)*56.));
    return sky;
}
// Round, sunlit crowns above a common condensation level.
float cloudField(vec2 p){
    float cell=floor(p.x);
    float k=hash(vec2(cell,19.));
    vec2 u=vec2(fract(p.x)-.5,p.y-.86*k);
    float cloud=length(u*vec2(.63,1.))-.186;
    for(int i=-2;i<=2;i++){
        float f=float(i),seed=hash(vec2(cell,f+5.));
        vec2 q=u-vec2(.139*f,.036+.124*seed-.039*abs(f));
        cloud=min(cloud,length(q)-.086-.121*seed);
    }
    return max(cloud,-u.y-.117);
}
vec3 cumulus(vec3 sky,vec2 p,float coverage){
    vec2 coord=vec2(.89*p.x+.009*T,1.16*p.y-.45);
    float shape=cloudField(coord);
    if(shape>.087)return sky;
    vec2 flow=coord*14.+vec2(.026*T,.009*T);
    float rough=fbm(flow+.66*fbm(flow*1.97));
    float depth=-shape+.117*(rough-.52);
    float sunlit=smoothstep(-.11,.141,cloudField(coord+vec2(-.049,.128))+.069*rough);
    float bright=sat(.23+.61*sunlit+.38*(rough-.45));
    vec3 daylight=mix(vec3(.476,.659,.92),vec3(2.04,2.11,2.18),bright);
    vec3 night=mix(vec3(.031,.052,.127),vec3(.228,.291,.464),bright);
    vec3 light=mix(night,daylight,day())+amber()*vec3(.861,.316,.092)*bright;
    return mix(sky,light,coverage*smoothstep(-.018,.032,depth));
}
// Sparse fragments from one radiant, behind both cloud layers.
vec3 meteors(vec2 p){
    float visit=floor(T/241.);
    float start=visit==0.?80.:16.+196.*hash(vec2(visit,2.7));
    float age=mod(T,241.)-start;
    if(age<0.||age>5.||day()>.99)return vec3(0.);
    vec2 dir=normalize(vec2(hash(vec2(visit,1.))>.5?1.:-1.,-.71));
    vec3 light=vec3(0.);
    for(int i=0;i<4;i++){
        float k=hash(vec2(visit,float(i)+6.));
        float u=(age-.87*i-.57*k)*(.76+.28*k);
        vec2 d=p-vec2(.38*k-.19,.73+.21*k)-dir*((u-.35)*.61);
        float along=dot(d,dir),across=dot(d,vec2(dir.y,-dir.x));
        float power=smoothstep(0.,.23,u)*(1.-smoothstep(.42,.97,u));
        float tail=exp(min(0.,along*14.))*(1.-smoothstep(0.,.0031,along>0.?length(d):abs(across)));
        light+=vec3(.66,1.18,1.86)*power*(tail+2.71*exp(-length(d)*167.));
    }
    return light*(1.-day());
}
void main(){
    vec2 p=ray(uv);
    if(level==1)p.y=-p.y;
    vec3 d=normalize(vec3(p,1.));
    float v=max(0.,d.y);
    vec2 stars=p*116.;
    float seed=hash(floor(stars));
    float star=pow(seed,52.)*exp(-dot(fract(stars)-.5,fract(stars)-.5)*68.)*smoothstep(.26,.71,v);
    vec3 sky=mix(fog()*1.29,mix(vec3(.006,.013,.054),vec3(.035,.264,.809),day()),smoothstep(.02,.86,v));
    sky=mix(moon(d,sky+star*.62),sky,day());
    // Shade the solar limb separately from the light scattered around it.
    // Clouds, buildings and passing aircraft still occlude the light source.
    float r=distance(d,solarPosition());
    float radius=.034;
    float edge=max(fwidth(r),.0003);
    float disc=1.-smoothstep(radius-edge,radius+edge,r);
    float limb=sqrt(max(0.,1.-sq(r/radius)));
    float rise=smoothstep(-.14,.015,elevation());
    vec3 light=mix(vec3(1.,.38,.085),vec3(1.,.89,.69),smoothstep(-.02,.62,elevation()));
    float scatter=.006/(.0036+r*r)+1.4*exp(-r*23.);
    sky+=light*rise*(scatter+disc*(6.+7.*limb));
    sky+=meteors(p);
    float clouds=smoothstep(.02,.42,weather());
    if(clouds>0.)sky=cumulus(sky,p,clouds);
    float overcast=smoothstep(.54,.91,weather());
    if(overcast>0.){
        vec2 drift=p*vec2(3.2,5.4)+T*vec2(.012,-.003);
        float mass=fbm(drift+fbm(drift*1.57));
        vec3 low=mix(vec3(.069,.081,.164),vec3(.411,.527,.69),day())*(.46+mass);
        sky=mix(sky,low,overcast*(.58+.38*smoothstep(.24,.67,mass)));
    }
    pixel=vec4(sky,1.);
}
)GLSL"
