R"GLSL(
vec3 towerGlass(vec3 n,vec3 v){
    float site=floor(id/100.);
    int style=int(site)%5;
    float floorNo=mod(id,100.);
    float deck=hash(vec2(floorNo,site));
    float bayWidth=style==0?1.54:style==1?3.62:style==2?2.52:style==3?1.86:2.16;
    float col=uv.x/bayWidth;
    vec2 bay=vec2(floor(col),floorNo);
    float k=hash(bay+site*11.23);
    vec2 p=vec2(fract(col),uv.y);
    float dy=fwidth(uv.y);
    float mullion=min(p.x,1.-p.x);
    vec3 ray=reflect(-v,n);
    vec3 sky=mix(vec3(.024,.052,.106),vec3(.264,.522,.68),day())*(.46+.54*sat(ray.y+.2));
    vec3 env=sky;
    if(level<3)env+=textureLod(cityProbe,ray,2.84).rgb*.46;
    float glint=pow(1.-sat(dot(n,v)),3.);
    vec3 glass=env*(.34+.47*glint+.18*k);
    vec3 warm=vec3(1.32,.69,.263),cold=vec3(.376,.721,1.16);
    vec3 lamp=mix(warm,cold,style==1?.085:style==0?.91:deck);
    if(style==4)lamp=mix(vec3(.087,.767,.816),vec3(.671,.395,1.18),deck);
    float lit=occupancy(vec2(floor(col/(style==2?1.:3.)),floorNo)+site*17.,k,.13);
    float reveal=smoothstep(.044,.092,mullion*bayWidth);
    float lower=style==2?.31:style==1?.06:.165;
    reveal*=smoothstep(lower,lower+.051,p.y)*(1.-smoothstep(.894,.942,p.y));
    vec3 inside=lamp*.091;
    if(level<3&&lit>.001){
        vec2 slope=vec2(dot(cross(n,vec3(0,1,0)),v),-v.y)/max(.23,dot(n,v));
        vec2 a=vec2(p.x,(p.y-lower)/(.92-lower));
        inside=room(clamp(a,.001,.999),slope*.73,k,lamp)*.74;
        // Suite-wide fixtures distinguish lush atriums, apartments, studios
        // and double-height machinery bays, even when seen from the street.
        vec2 f=p+slope*.099;
        if(style==1){
            float leaf=fbm(f*vec2(7.,3.)+bay);
            inside*=.26+.74*smoothstep(.18,.41,f.y-.52*leaf);
            inside+=vec3(.103,.41,.17)*smoothstep(.53,.81,leaf)*mask(f.y-.56);
            inside+=warm*emitter(p.y-.832,.047,dy);
        }else if(style==2){
            float drape=mask(f.x-.46*k)+mask(1.08-f.x-.29*deck);
            inside=mix(inside,lamp*(.105+.073*cos(64.*f.x)),sat(drape));
            inside+=warm*.89*oval(f,vec2(.48,.76),vec2(.117,.047));
        }else if(style==3&&deck>.44){
            vec2 rack=fract(f*vec2(3.,9.));
            float diode=mask(abs(rack.x-.33)-.119)*step(.62,rack.y);
            inside=.22*inside+diode*(.13+.99*hash(floor(f*vec2(3.,9.))+k))*lamp;
        }else if(style==4){
            float bar=.28+.41*noise2(vec2(floor(col*4.),T*.16+id));
            inside+=lamp*.51*mask(f.y-bar)*step(.14,fract(f.x*4.));
        }else{
            inside+=lamp*emitter(p.y-.818,.034,dy)*.66;
            inside*=.32+.68*step(.128,fract(f.x*2.));
        }
    }
    glass+=inside*lit*(.31+.66*k);
    float mirror=smoothstep(-.031,.237,elevation());
    if(mirror>0.)glass=mix(glass,daylightGlass(n,v,k),mirror);
    vec3 frame=env*.117+vec3(.015,.019,.029);
    if(style==3)frame+=vec3(.11,.046,.023)*(.51+.49*day());
    if(style==2)frame+=vec3(.046,.024,.017);
    frame+=vec3(.069,.084,.106)*emitter(p.y-.099,.037,dy);
    return mix(frame,glass,reveal);
}
)GLSL"
