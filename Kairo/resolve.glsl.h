R"GLSL(
layout(binding=2) uniform sampler2D previous;
layout(location=70) uniform vec4 prior;
layout(binding=6) uniform sampler2D film;
in vec2 uv;out vec4 pixel;
vec3 at(vec2 p){return textureLod(film,p,0.).rgb;}
void main(){
    vec2 stepUV=view.y/vec2(view.x,1.);
    float detail=smoothstep(1440.,2160.,1./view.y);
    vec2 q=uv-offset+prior.yz;
    vec3 mid=at(q);
    float a=lum(at(q+stepUV*vec2(-1,1)));
    float b=lum(at(q+stepUV*vec2(1,1)));
    float c=lum(at(q+stepUV*vec2(-1,-1)));
    float d=lum(at(q+stepUV*vec2(1,-1)));
    float hi=max(lum(mid),max(max(a,b),max(c,d)));
    float lo=min(lum(mid),min(min(a,b),min(c,d)));
    if(hi-lo>.05){
        vec2 line=vec2((c+d)-(a+b),(a+c)-(b+d));
        vec2 along=stepUV*clamp(line/(min(abs(line.x),abs(line.y))+.043),vec2(-6),vec2(6));
        vec3 aa=.5*(at(q+along*.177)+at(q-along*.177));
        vec3 averaged=.5*aa+.25*(at(q+along*.49)+at(q-along*.49));
        mid=mix(mid,lum(averaged)>hi||lum(averaged)<lo?aa:averaged,.77-.31*detail);
    }
    float z=.06/(1.00005-textureLod(sceneDepth,q,0.).r);
    if(prior.w>.5){
        vec3 point=vec3((q-.5)*vec2(view.x,1.)*gate()+aim(),1.)*z;
        vec2 pitchNow=tilt(),old=tiltAt(prior.x);
        point.yz=mat2(pitchNow.x,-pitchNow.y,pitchNow.y,pitchNow.x)*point.yz;
        point+=eye()-eyeAt(prior.x);
        point.yz=mat2(old.x,old.y,-old.y,old.x)*point.yz;
        vec2 prevUV=.5+(point.xy/point.z-centreAt(prior.x,prior.yz)+vec2(0,.081))/(lensAt(prior.x)*vec2(view.x,1.));
        vec2 velocity=textureLod(motionImage,q,0.).rg;
        prevUV-=velocity*((T-prior.x)/.014);
        vec4 h=textureLod(previous,prevUV,0.);
        // Limit old colour to the neighbourhood. Newly uncovered surfaces,
        // moving vehicles and animated screens need fresh samples sooner.
        vec3 l=at(q-vec2(stepUV.x,0)),r=at(q+vec2(stepUV.x,0));
        vec3 u=at(q+vec2(0,stepUV.y)),v=at(q-vec2(0,stepUV.y));
        vec3 lower=min(mid,min(min(l,r),min(u,v)));
        vec3 upper=max(mid,max(max(l,r),max(u,v)));
        float reject=smoothstep(.018,.124,abs(h.a-point.z)/max(1.,point.z));
        float weight=mix(.78,.19,reject)*(1.-.84*smoothstep(.04,1.,length(velocity/stepUV)));
        vec3 clipped=clamp(h.rgb,lower-.027,upper+.027);
        weight*=1.-.83*smoothstep(.044,.19,length(clipped-h.rgb));
        mid=mix(mid,clipped,weight);
        // Recover local contrast without adding halos outside the current edges.
        vec3 contrast=mid-.25*(l+r+u+v);
        mid=clamp(mid+detail*.32*contrast,lower,upper);
    }
    pixel=vec4(mid,z);
}
)GLSL"
