R"GLSL(
in vec2 uv;
out vec4 pixel;
// Integrate in-scattered light up to the visible surface. Quadratic spacing
// keeps the thin layer of rain mist near the pavement resolved.
void main(){
    vec3 origin=eye();
    vec2 t=tilt();
    vec2 xy=(uv-.5)*vec2(view.x,1.)*gate()+aim();
    vec3 dir=vec3(xy.x,t.x*xy.y+t.y,t.x-t.y*xy.y);
    float z=.06/(1.00005-textureLod(sceneDepth,uv,0.).r);
    float limit=min(z*length(dir),114.);
    dir=normalize(dir);
    vec3 key=sunDir();
    float phase=pow(sat(dot(key,dir)),14.);
    vec3 sunlightTint=mix(vec3(.42,.63,.96),vec3(1.03,.85,.65),day());
    vec3 skyScatter=sunlightTint*(.27+phase*(.437+.83*day()));
    float jitter=hash(floor(gl_FragCoord.xy));
    float tau=1.;
    vec3 sum=vec3(0.);
    const int N=22;
    for(int i=0;i<N;i++){
        float r=(float(i)+.176+.648*jitter)/float(N);
        vec3 p=origin+dir*(limit*r*r);
        float ds=limit*float(i*2+1)/float(N*N);
        float low=exp(-.313*max(0.,p.y));
        vec2 wind=vec2(-.414,.18)*T;
        vec2 st=p.xz+wind+p.y*vec2(.65,1.);
        float density=noise2(st*.097)*.68+.32*noise2(st*.34+wind*.111);
        float ground=low*(.47+1.37*smoothstep(.29,.73,density));
        float wet=.086+.914*rain();
        float absorption=.00041+.00217*wet+.0061*ground*wet;
        absorption*=1.-.56*smoothstep(18.,62.,p.y);
        absorption*=.41+.59*smoothstep(5.,19.,length(p-origin));
        vec3 coord=lightSpace(p);
        float clear=shadowSample(coord,max(abs(coord.x),abs(coord.y))<40.?0:1,vec2(0.));
        vec3 light=fog()*.45+skyScatter*(.11+.89*clear);
        if(p.y<18.&&p.z<58.){
            vec3 anchor=vec3(13.9*sign(p.x),8.4,13.)-p;
            vec3 ad=p.x<0.?vec3(.116,.578,1.14):vec3(1.61,.237,.102);
            float strength=1./(1.+dot(anchor,anchor)*.064);
            light+=ad*strength*1.24;
            vec2 dist=vec2(abs(p.x)-9.3,mod(p.z,21.)-10.52);
            float lamp=exp(-dot(dist,dist)/(.71+sq(max(0.,6.-p.y)*.66)));
            light+=vec3(1.51,1.124,.72)*lamp*(1.-smoothstep(4.7,6.2,p.y))*streetLights();
        }
        float scatter=1.-exp(-ds*absorption);
        sum+=tau*scatter*light;
        tau*=1.-scatter;
    }
    // Analytic forward scattering through short beams. Project each axis
    // onto the viewing ray, clipping the scattering at opaque foreground surfaces.
    if(dir.y<.13){
        for(int j=0;j<lightCount;j++){
            vec4 a=lamps[2*j],b=lamps[2*j+1];
            vec3 center=vec3(a.x,b.y,a.y),f=vec3(a.z,0.,a.w);
            vec3 side=vec3(f.z,0.,-f.x);
            float alignment=dot(f,dir);
            for(int k=-1;k<=1;k+=2){
                vec3 source=center+f*b.x+side*(float(k)*.655)-origin;
                float s=clamp(dot(source+f*2.71,dir),.0,limit);
                vec3 local=dir*s-source;
                float axial=dot(local,f);
                float range=clamp(axial,.0,7.);
                float u=dot(local,side)/(.159+.203*range);
                float v=(local.y+.085*range)/(.099+.138*range);
                float field=exp(-u*u-v*v-.17*range-sq((axial-range)*1.72));
                float vis=smoothstep(-1.,.48,limit-dot(source,dir));
                sum+=headlights(b.z)*field*vis*(.023+.133*pow(sat(-alignment),5.))*rain();
            }
        }
    }
    pixel=vec4(sum,tau);
}
)GLSL"
