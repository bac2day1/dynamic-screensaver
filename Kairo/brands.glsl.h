R"GLSL(
// Marks use tenant IDs, shared by shopfronts, hanging signs and films.
const vec3 linkBlue=vec3(.037,.68,1.86),linkYellow=vec3(1.91,1.31,.067);
vec3 linkBadge(vec2 p,bool blue){
    vec3 paper=blue?linkBlue:linkYellow;
    float letter=label(blue?190:206,p,vec2(0),vec2(.77,.91));
    return mix(paper,vec3(.003,.007,.023),letter)*mask(boxDist(p,vec2(.492)));
}
float emblem(int n,vec2 p){
    vec2 a=abs(p);
    if(n==0)return mask(abs(p.x-.19*p.y)-.26+.57*p.y)*mask(-.28-p.y-.37*p.x)
        *mask(.071-abs(p.x+.17-p.y*.85));
    if(n==1){
        float ridge=.21-1.34*abs(p.x+.09);
        float snow=mask(abs(p.y-max(ridge,.076-1.46*abs(p.x-.17)))-.074)*mask(-p.y-.246);
        return max(snow,mask(length(p-vec2(.235,.251))-.113));
    }
    if(n==2||n==32)return mask(pow(a.x,.46)+pow(a.y,.46)-.726);
    if(n==3)return mask(a.x-.25-.52*p.y)*mask(p.y-.27)*mask(.15+.52*p.y-a.x);
    if(n==4)return mask(a.x-.423)*mask(abs(p.y-.18*p.x)-.164+.38*p.x)
        *mask(.052-abs(p.x+.18-.57*p.y));
    if(n==5)return max(ink(a.y-.18,.113)*mask(abs(p.x-p.y*.87)-.24),ring(p,.35,.029));
    if(n==6){
        float cat=max(oval(p,vec2(0,-.071),vec2(.389,.295)),
            mask(abs(a.x-.25-.18*p.y)-.157+.38*p.y)*step(.0,p.y));
        return cat*(1.-oval(a,vec2(.146,-.051),vec2(.044,.086)));
    }
    if(n==7)return mask(a.x-.377+.67*max(p.y,0.))*mask(.99*a.x-.405-p.y)*mask(p.y-.237)
        *mask(.032-abs(p.y+.071))*mask(.035-abs(a.x-.17-.31*p.y));
    if(n==8)return max(ink(a.y-.36+.74*a.x,.062),ink(a.y-.18+.74*a.x,.034))*mask(a.x-.387);
    if(n==9)return max(ring(vec2(a.x-.154,p.y),.193,.046),ink(p.y,.037)*mask(a.x-.29));
    if(n==10)return max(oval(turn(.79)*(vec2(a.x,p.y)-vec2(.203,.143)),vec2(0),vec2(.12,.264)),
        oval(vec2(a.x,p.y),vec2(.143,-.169),vec2(.113,.151)));
    if(n==11)return max(ink(a.x-.243,.067)*mask(a.y-.282),mask(length(p)-.09));
    if(n==12)return mask(length(p)-.401)*mask(.347-length(p-vec2(.132,.121)));
    if(n==13)return mask(abs(fract(6.*p.x+.5)-.5)-.323)*mask(a.y-.387+.77*a.x);
    if(n==14)return ink(max(.92*a.x+.52*p.y-.212,-p.y-.221),.071);
    if(n==15)return mask(a.x-.383)*mask(a.y-.32)*mask(abs(fract((p.y-.36*a.x)*5.+.5)-.5)-.29);
    if(n==33)return mask(a.x-.38)*mask(-.28-p.y)*ink(abs(length(vec2(p.x,max(p.y,0.)))-.25)-.091,.072);
    if(n==35||n==44){
        vec2 leaf=turn(.77)*(vec2(a.x,p.y)-vec2(.193,.04));
        return max(oval(leaf,vec2(0),vec2(.13,.272)),line(p,vec2(0,-.307),vec2(0,-.079),.041));
    }
    if(n==45){
        float bowl=mask(length(p)-.373)*mask(p.y+.049);
        float steam=ink(a.x-.13-.042*sin(18.*p.y),.078)*mask(abs(p.y-.172)-.143);
        return max(bowl,steam);
    }
    if(n==46)return ring(vec2(a.x-.179,p.y),.209,.061);
    if(n==48)return mask(abs(p.y-.106*sin(7.*p.x))-.088)*mask(a.x-.42);
    vec2 at=(vec2(n%8,(48+n)/8)+.5+clamp(p*1.63,-.5,.5)*vec2(.25,1.))/vec2(8,32);
    float initial=texture(letters,at).g*mask(max(a.x,a.y)-.306);
    if(n%4==0)return mask(a.x+a.y*.47-.437)*mask(a.y-.426)*(1.-initial);
    if(n%4==1)return max(initial,ink(p.y+.457,.047)*mask(a.x-.378));
    if(n%4==2)return mask(length(p)-.445)*(1.-initial);
    return initial;
}
vec3 storefront(int id,vec2 q,bool vertical){
    int n=id;
    int style=(n+3*(n/8))%7;
    const vec3 neon[8]=vec3[8](vec3(1.84,.066,.27),vec3(.093,1.45,1.67),vec3(1.63,.532,.068),
        vec3(.55,.223,1.91),vec3(.074,1.53,.784),vec3(1.64,.173,.81),vec3(1.73,.931,.31),vec3(.283,.67,1.97));
    vec3 ink0=mix(neon[n%8],neon[(n/8+3)%8],.27*fract(float(n)*.63)),paper=vec3(1.23,1.23,1.42);
    float t=T*.219+float(n)*.78;
    float sweep=ink(q.x+.26*q.y-(mod(t,3.)-.57),.176);
    vec3 c=ink0*.019+vec3(.009,.012,.024);
    if(vertical){
        vec2 down=vec2(1.-q.y,q.x);
        vec2 across=vec2(q.y,1.-q.x);
        int layoutId=n%8;
        float frame=ink(boxDist((q-.5)*vec2(1.,4.),vec2(.447,1.936)),.036);
        if(n==1){
            float word=lettering(49,down,vec2(.427,.5),vec2(.753,.82)).b;
            float peaks=emblem(n,(q-vec2(.5,.129))*vec2(1.03,4.79));
            return mix(vec3(1.41,1.25,1.02),vec3(.009,.037,.092),max(peaks,word));
        }
        if(n==7||n==41||n==2){
            // The Onyx, Oasis and Sol emblems replace their O.
            float slot=n==7?.167:n==41?.144:.322;
            float type=lettering(48+n,down,vec2(.5),vec2(.948,.913)).b;
            vec2 point=(q-vec2(.5,1.-slot))*vec2(1.17,5.91);
            float logo=n==41?ring(point,.341,.056):emblem(n,point);
            float cut=mask(abs(down.x-slot)-(n==7?.116:.09));
            return c+paper*type*(1.-cut)+logo*(n==7?vec3(1.87,.78,.216):ink0);
        }
        if(n==0){
            float word=label(48,down,vec2(.5),vec2(.916,.824));
            float x=mask(abs(down.x-.393)-.106);
            return vec3(.013,.026,.057)+word*mix(paper,vec3(1.92,.29,.048),x);
        }
        if(n==14){
            vec3 spectrum=.89+.81*cos(vec3(.4,2.5,4.7)+q.y*5.1-.37*T);
            return c+spectrum*lettering(62,down,vec2(.5),vec2(.944,.98)).b
                +ink(q.x-.067,.036)*spectrum*.63;
        }
        if(layoutId==0||layoutId==3)
            return c+label(48+n,layoutId==0?across:down,vec2(.5),vec2(.94,.91))*ink0*1.52;
        if(layoutId==1||layoutId==6){
            float type=lettering(48+n,down,vec2(.5),vec2(.919,.89)).b;
            return layoutId==1?ink0*(.89-.84*type):c+type*paper+ink0*frame;
        }
        if(layoutId==4){
            float watermark=emblem(n,(q-.5)*vec2(.71,2.34));
            return c+watermark*ink0*.23+label(48+n,across,vec2(.5),vec2(.91,.63))*paper;
        }
        bool footer=layoutId==5;
        vec2 p=(q-vec2(.5,footer?.134:.861))*vec2(1.13,4.68);
        float mark=emblem(n,p);
        float word=label(48+n,down,vec2(footer?.39:.615,.5),vec2(.681,.73));
        if(layoutId==2)return paper*(.84-.79*word)+mark*(ink0*.21-.82);
        c+=mark*paper*1.34+ink0*(word*1.54+.48*frame);
    }else{
        vec2 p=(q-vec2(.134,.5))*vec2(4.14,1.08);
        float mark=emblem(n,p);
        float word=label(48+n,q,vec2(.611,.53),vec2(.664,.526));
        float trim=ink(q.y-.113,.025)*mask(abs(q.x-.597)-.332);
        if(n==45)return vec3(.29,.014,.007)+vec3(1.91,.67,.071)*mark+paper*word;
        if(n==44)return vec3(.019,.165,.085)+vec3(.78,1.58,.43)*mark+vec3(1.46,1.34,.82)*word;
        if(n==46){
            vec3 sign=vec3(.009,.027,.061)+vec3(.14,1.43,1.29)*mark;
            sign+=paper*label(94,q,vec2(.443,.5),vec2(.402,.74));
            sign+=linkBadge((q-vec2(.725,.5))*vec2(7.8,1.19),true);
            sign+=linkBadge((q-vec2(.886,.5))*vec2(7.8,1.19),false);
            return sign;
        }
        if(n==4)return vec3(.953,1.32,.058)*(1.-.98*max(mark,word));
        if(style==3)return mix(paper*.73*(1.-.91*word),ink0*.17,mark);
        if(style==5)return c+ink0*(1.64*label(48+n,q,vec2(.5),vec2(.792,.63))+ink(abs(q.y-.5)-.439,.026));
        if(style==2)c=ink0*(.71+.19*sweep)*(1.-.97*max(mark,word));
        else if(style==0)c+=paper*mark*1.32+ink0*(word*1.77+.59*trim);
        else c+=ink0*(mark*1.84+.78*trim)+mix(ink0,paper,.71)*word*1.21;
        c+=ink0*ink(q.x-.251,.006)*mask(abs(q.y-.5)-.317);
    }
    return c*(.97+.19*sweep);
}
)GLSL"
