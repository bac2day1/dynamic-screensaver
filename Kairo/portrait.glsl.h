R"GLSL(
// A neon record sleeve. The face, cut fringe, visor, headset and equalizer are analytic shapes.
float oval(vec2 p,vec2 c,vec2 r){return 1.-smoothstep(.982,1.,length((p-c)/r));}
float line(vec2 p,vec2 a,vec2 b,float r){
    vec2 d=b-a;
    return 1.-smoothstep(r,r+.003,length(p-a-d*sat(dot(p-a,d)/dot(d,d))));
}
float profile(vec2 p){
    const vec2 outline[19]=vec2[19](vec2(.16,.12),vec2(.26,.202),vec2(.38,.256),vec2(.42,.443),
        vec2(.364,.784),vec2(.636,.878),vec2(.721,.705),vec2(.709,.584),
        vec2(.786,.457),vec2(.736,.443),vec2(.747,.412),vec2(.71,.395),vec2(.741,.381),
        vec2(.71,.289),vec2(.574,.297),vec2(.561,.239),vec2(.693,.177),vec2(.765,0),vec2(.14,0));
    bool inside=false;
    for(int i=0;i<19;i++){
        vec2 a=outline[i],b=outline[(i+1)%19];
        if((a.y>p.y)!=(b.y>p.y)){
            if(p.x<(p.y-a.y)*(b.x-a.x)/(b.y-a.y)+a.x)inside=!inside;
        }
    }
    return inside?1.:0.;
}
vec3 record(vec2 q,float t){
    vec3 ink=vec3(.013,.004,.058), pink=vec3(1.32,.052,.44),blue=vec3(.034,.81,1.36);
    vec2 p=vec2(q.x*1.26-.087,q.y);
    vec3 col=mix(vec3(.086,.014,.223),pink,sat(1.-p.y*.96));
    col+=blue*(ring(p-vec2(.45,.568),.42,.013)+.63*ring(p-vec2(.45,.568),.452,.004));
    col+=vec3(.59,.062,.141)*step(.91,fract(19.*p.y+.046*t));
    p.y+=.018*sin(t*6.28);
    p.x+=.034*sin(t*3.14)*(p.y-.3);
    col=mix(col,ink,oval(p,vec2(.389,.613),vec2(.349,.386)));
    float face=profile(p);
    col=mix(col,mix(vec3(.55,.097,.227),vec3(1.6,.887,.658),smoothstep(.397,.707,p.x)),face);
    if(p.y<.312 && p.x<.573)col=mix(col,vec3(.383,.023,.162),face);
    col=mix(col,ink,oval(p,vec2(.393,-.022),vec2(.393,.239)));
    col=mix(col,ink,step(p.x,.433)*step(.214,p.y)*step(p.y,.72)*step(.057,p.x));
    col=mix(col,ink,oval(p,vec2(.407,.839),vec2(.312,.195)));
    if(p.x<.519 && p.x>.089 && p.y>.224 && p.y<.584){
        float h=p.x+.056*sin(p.y*9.+t*3.1);
        col=mix(col,ink,step(.16,fract(h*17.)));
    }
    for(int i=0;i<7;i++){
        float a=float(i);
        vec2 start=vec2(.38+a*.037,.86);
        vec2 end=vec2(.56+a*.042,.594+.011*a+.031*cos(a*4.));
        col=mix(col,ink,line(p,start,end,.032));
        col+=pink*.45*line(p,start,end,.002)*step(4.,a);
    }
    float visor=line(p,vec2(.414,.585),vec2(.736,.577),.057);
    col=mix(col,ink,visor);
    col+=blue*line(p,vec2(.54,.605),vec2(.785,.596),.008)*1.86;
    col+=pink*line(p,vec2(.672,.559),vec2(.754,.558),.004);
    col+=vec3(1.,.857,.76)*exp(-35.*abs(p.x-.63-.127*sin(t*4.1)))*visor;
    col=mix(col,ink,line(p,vec2(.412,.572),vec2(.359,.911),.048));
    col+=blue*.84*line(p,vec2(.385,.58),vec2(.329,.916),.011);
    vec2 a=p-vec2(.401,.552);
    col=mix(col,ink,oval(a,vec2(0),vec2(.148,.162)));
    col+=blue*(ring(a,.127,.009)+.69*ring(a,.093,.005));
    col+=pink*ring(a,.071,.012)*step(.14,sin(atan(a.y,a.x)*12.+t*2.6));
    col+=pink*line(p,vec2(.721,.398),vec2(.683,.41),.009);
    col+=blue*line(p,vec2(.466,.416),vec2(.489,.334),.006);
    col+=pink*line(p,vec2(.253,.167),vec2(.371,.209),.006);
    col+=vec3(1.44)*label(2,q,vec2(.303,.098),vec2(.54,.104));
    float x=floor(q.x*37.);
    float wave=.16+.58*noise2(vec2(x,T*2.));
    if(q.x>.82 && q.y<.058+wave*.45 && q.y>.058) col+=blue*step(.41,fract(q.x*37.));
    return col;
}
)GLSL"
