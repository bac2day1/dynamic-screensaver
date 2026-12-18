R"GLSL(
#version 430
layout(location=0) uniform float T;
layout(location=110) uniform float cityHours;
layout(location=1) uniform vec2 view;
layout(location=2) uniform int level;
layout(location=3) uniform vec2 offset;
layout(location=4) uniform float span;
layout(location=5) uniform int lightCount;
layout(location=6) uniform vec4 lamps[64];
vec3 headlights(float warm){return mix(vec3(.63,.826,1.),vec3(1.,.726,.429),warm);}
layout(binding=0) uniform sampler2D noiseTex;
layout(binding=1) uniform sampler2D letters;
layout(binding=2) uniform sampler2D mirrorImage;
layout(binding=4) uniform sampler2D sceneDepth;
layout(binding=5) uniform sampler2DShadow sunlight;
layout(binding=7) uniform sampler2D beauty;
layout(binding=8) uniform sampler2D bloom[6];
layout(binding=14) uniform sampler2D motionImage;
layout(binding=15) uniform samplerCube cityProbe;
const vec3 probeOrigin=vec3(0.,1.44,-6.);
vec3 cubeView(vec3 p){
    if(level==3)return vec3(-p.z,-p.y,p.x);
    if(level==4)return vec3(p.z,-p.y,-p.x);
    if(level==5)return vec3(p.x,p.z,p.y);
    if(level==6)return vec3(p.x,-p.z,-p.y);
    if(level==7)return vec3(p.x,-p.y,p.z);
    return vec3(-p.x,-p.y,-p.z);
}
const float PI=3.14159265;
float sat(float x){return clamp(x,0.,1.);}
float sq(float x){return x*x;}
float hash(vec2 p){
    vec3 v=fract(p.xyx*vec3(.1031,.1030,.0973));
    v+=dot(v,v.yzx+33.33);return fract((v.x+v.y)*v.z);
}
float noise2(vec2 p){
    vec2 a=fract(p);
    return textureLod(noiseTex,(floor(p)+a*a*(3.-2.*a)+.5)/256.,0.).r;
}
float fbm(vec2 p){
    float s=0.,a=.55;
    for(int i=0;i<5;i++){s+=a*noise2(p);p=mat2(1.64,1.27,-1.27,1.64)*p;a*=.48;}
    return s;
}
float orbitAngle(){return cityHours*(PI/12.);}
float elevation(){return -cos(orbitAngle());}
vec2 lunarPosition(){return vec2(-.032+.312*sin(orbitAngle()),.196-.42*elevation());}
// The low sun clears the roofs along the avenue, not behind the side towers.
vec3 solarPosition(){
    float h=elevation();
    return normalize(vec3(.009-.126*sin(orbitAngle()),.43+.32*h+.39*min(0.,h),1.));
}
float day(){return smoothstep(-.24,.43,elevation());}
float streetLights(){return 1.-smoothstep(.022,.031,elevation());}
float shopLights(){return 1.-smoothstep(.038,.052,elevation());}
float weather(){return cos(.022*T+1.57)+.15*sin(.057*T);}
float rain(){return smoothstep(.69,.99,weather());}
float amber(){return exp(-sq((elevation()-.06)*3.5));}
vec3 fog(){
    return mix(vec3(.105,.112,.233),vec3(.44,.584,.715),day())+amber()*vec3(.61,.17,.062);
}
float lensAt(float t){return max(span,min(1.61,1.38/view.x))*(1.236+.021*sin(.038*t));}
vec2 centreAt(float t,vec2 bias){return vec2(-.04+.044*sin(.056*t)+.009*sin(.103*t),.289+.008*sin(.073*t))+bias*lensAt(t)*vec2(view.x,1.);}
vec3 eyeAt(float t){return vec3(-1.87+.92*sin(.041*t),2.51+.145*sin(.059*t),-23.7+.59*sin(.037*t));}
float gate(){return lensAt(T);}
vec2 middle(){return centreAt(T,offset);}
vec3 eye(){return eyeAt(T);}
// The sky, ground reflection and all meshes use the same moving lens.
vec2 tiltAt(float t){float a=.079+.022*cos(.056*t)+.006*sin(.087*t);return vec2(cos(a),sin(a));}
vec2 tilt(){return tiltAt(T);}
vec3 pitch(vec3 p){vec2 t=tilt();return vec3(p.x,t.x*p.y-t.y*p.z,t.y*p.y+t.x*p.z);}
vec2 aim(){return middle()-vec2(0,.081);}
vec2 ray(vec2 p){
    vec2 v=(p-.5)*vec2(view.x,1.)*gate()+aim();
    vec2 t=tilt();
    return vec2(v.x,t.x*v.y+t.y)/(t.x-t.y*v.y);
}
vec3 sunDir(){
    return normalize(mix(normalize(vec3(lunarPosition(),1.)),solarPosition(),smoothstep(-.19,.0,elevation())));
}
vec3 lightSpace(vec3 pos){
    vec3 d=sunDir();
    vec3 u=normalize(cross(d,vec3(0,1,0))),v=cross(u,d);
    pos-=vec3(0,7,8);
    return vec3(dot(pos,u),dot(pos,v),-dot(pos,d));
}
float shadowExtent(int tile){return tile==0?42.:350.;}
vec3 shadowCoord(vec3 pos,int tile){
    return vec3(pos.xy/shadowExtent(tile),pos.z/576.);
}
float shadowSample(vec3 pos,int tile,vec2 tap){
    float texel=1./float(textureSize(sunlight,0).y);
    vec3 uvz=shadowCoord(pos,tile)*.5+.5;
    uvz.xy=clamp(uvz.xy+tap*texel,vec2(texel),vec2(1.-texel));
    uvz.x=(uvz.x+float(tile))*.5;
    return textureLod(sunlight,uvz,0.);
}
float lum(vec3 c){return dot(c,vec3(.2126,.7152,.0722));}
)GLSL"
