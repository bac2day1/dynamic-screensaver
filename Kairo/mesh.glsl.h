R"GLSL(
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 tint;
layout(location=3) in vec4 data;
layout(location=4) in vec2 speed;
out vec2 shutter;
out vec3 P,N,C;
out vec2 uv;
flat out int kind;
flat out float id;
flat out int circuit;
invariant gl_Position;
void main(){
    P=position; N=normal; C=tint; uv=data.xy; kind=int(data.z+.1);id=data.w;
    circuit=kind/100-1;
    kind%=100;
    if(kind==36&&id>=1.){
        float breeze=sin(.97*T+.31*P.x+.22*P.z)+.37*sin(2.13*T+.54*P.y+id*6.);
        P.xz+=vec2(.018,.009)*breeze*(uv.x+uv.y);
    }
    vec3 p=P-eye();
    if(level==1) p.y=-P.y-eye().y;
    p=pitch(p);
    vec2 xy=2.*(p.xy-aim()*p.z)/(gate()*vec2(view.x,1.));
    vec3 dp=pitch(vec3(speed.x,0.,speed.y))*.014;
    shutter=(dp.xy-p.xy*(dp.z/max(.1,p.z)))/(max(.1,p.z)*gate()*vec2(view.x,1.));
    gl_Position=vec4(xy,p.z*1.0001-.12,p.z);
    if(abs(level)==2)gl_Position=vec4(shadowCoord(lightSpace(P),level<0?1:0),1.);
    if(level>=3){p=cubeView(P-probeOrigin);gl_Position=vec4(p.xy,p.z*1.0001-.12,p.z);}
}
)GLSL"
