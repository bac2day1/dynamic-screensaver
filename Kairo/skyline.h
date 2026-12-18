V radial(float a){return {cosf(a),0,sinf(a)};}
void blossom(Batch& b,V center,float radius,V hue,unsigned key){
    V normal=unit(Y+radial(random01(key)*TAU)*1.38f);
    V side=unit(cross(normal,Y)),up=cross(normal,side);
    for(int j=0;j<5;j++){
        V d=circle.p[5][j];
        V petal=(side*d.x+up*d.z)*radius;
        V wide=cross(petal,normal)*.49f,mid=center+petal*.58f;
        b.quad(center,mid+wide,center+petal+normal*(.27f*radius),mid-wide,
               hue*(1.09f+.42f*random01(key+j)),Foliage,.86f);
    }
    b.panel(center+normal*(.096f*radius),side*(radius*.42f),up*(radius*.42f),amber,Light,.69f);
}
// Garden bays share the floor contour; the outside planter doubles as a parapet.
void terrace(Batch& b,V a,V d,V g,V h,unsigned seed,bool trees=true){
    V out=unit((g-a)+(h-d)),along=unit(h-g);
    V ceramic=seed%3?rgb(0xc5b299):rgb(0x647a7c);
    V base=Y*.32f;
    b.quad(a,d,h,g,metal);
    b.quad(a-base,d-base,h-base,g-base,rgb(0x96634b));
    b.quad(a,g,g-base,a-base,steel);
    b.quad(d,h,h-base,d-base,steel);
    b.quad(g-base,h-base,h,g,ceramic);
    V inset=out*.47f,lip=Y*.69f;
    b.quad(g,h,h+lip,g+lip,ceramic,Paint);
    b.quad(g+lip,h+lip,h+lip-inset,g+lip-inset,black);
    b.quad(g,g+lip,g+lip-inset,g-inset,ceramic);
    b.quad(h,h+lip,h+lip-inset,h-inset,ceramic);
    b.quad(g-inset,h-inset,h+lip-inset,g+lip-inset,metal);
    b.quad(g-base+out*.01f,h-base+out*.01f,h+out*.01f,g+out*.01f,rgb(0xffb668)*1.23f,PublicStrip,.19f);
    auto plant=[&](V p,float width,float height,V hue,unsigned key){
        surface(b,6,5,true,hue,Foliage,[&](int i,int j){
            float u=j*.25f;
            float size=(.67f+.59f*random01(key+7*j+i))*sinf(PI*u);
            V dir=circle.p[6][i];
            return p+Y*((2*u-1)*height)+dir*(size*width)+along*(.42f*u*width);
        },random01(key));
    };
    const V newGrowth[]={rgb(0x9fd55a),rgb(0x90d5ad),rgb(0xe8af45),rgb(0xe06a52),rgb(0x83bbb3),rgb(0xc8d660)};
    const V mature[]={rgb(0x2f8748),rgb(0x197863),rgb(0x907126),rgb(0x91334d),rgb(0x34676d),rgb(0x619541)};
    const V blooms[]={rgb(0xff88ad),rgb(0xd59aff),rgb(0xffca45),rgb(0xffb697),rgb(0xf6f4ec),rgb(0xff602c)};
    unsigned species=seed%6;
    V sage=newGrowth[species],jade=mature[species],pine=rgb(0x0b4636);
    V bloom=blooms[species];
    auto leaf=[&](V stem,V reach,float breadth,V hue,unsigned key){
        V wing=unit(cross(reach,out+Y*(random01(key)-.5f)+along*.42f))*breadth;
        V mid=stem+reach*.49f+Y*(breadth*.78f);
        b.quad(stem,mid-wing,stem+reach,mid+wing,hue,Foliage,1+random01(key+15));
    };
    float width=sqrtf((h.x-g.x)*(h.x-g.x)+(h.z-g.z)*(h.z-g.z));
    int count=max(2,int(width/.78f));
    for(int i=0;i<count;i++){
        unsigned k=bits(seed+i);
        V p=g+(h-g)*((i+.29f+.42f*random01(k+81))/count)+lip-out*.22f;
        float size=.13f+.49f*random01(k);
        bool grass=species==2||k%6==0;
        bool flowers=(species==0||species==1||species==4)&&k%3!=0;
        plant(p,.32f+.19f*random01(k+51),size*(grass?.47f:.81f),k%3?jade:pine,k);
        for(int j=0;j<16;j++){
            V stem=p+along*(random01(k+3*j)-.5f)*.61f;
            V reach=radial(random01(k+5*j)*TAU)*(.18f+.32f*random01(k+j));
            reach=reach+Y*(size*(.52f+random01(k+j+7))+(grass?.52f:0));
            leaf(stem,reach,grass?.032f:species==4?.15f:.084f,j%3?jade:sage,k+j);
            if(flowers&&j%4==0)blossom(b,stem+reach,.113f+.057f*random01(k+j),bloom,k+j+31);
        }
        if(k%3==1){
            for(int strand=0;strand<3;strand++){
                unsigned v=bits(k+51*strand);
                V root=p+out*.31f+along*((strand-1)*.144f);
                float drop=.42f+(trees?1.49f:.56f)*random01(v+6);
                V prev=root-out*.19f;
                for(int j=0;j<12;j++){
                    float u=j/11.f;
                    V vine=root-Y*(drop*u)+along*(.091f*sinf(6*u+strand));
                    V reach=along*((j%2?1:-1)*(.181f-.107f*u))+out*(.083f*random01(v+j))-Y*(drop*.15f);
                    if(j%3==0||j==11){
                        V stem=along*(.018f-.009f*u);
                        b.quad(prev-stem,prev+stem,vine+stem,vine-stem,pine,Foliage,.41f);
                        prev=vine;
                    }
                    leaf(vine,reach,.086f-.037f*u,j%4?jade:sage,v+j);
                }
            }
        }
    }
    if(trees&&seed%4!=0){
        V trunk=(g+h)*.5f+along*(width*(random01(seed+59)-.5f)*.65f)-out*.93f;
        V top=trunk+Y*(1.76f+.69f*random01(seed+7))+along*(.48f*random01(seed+1)-.24f);
        b.tube(trunk,top,.099f,.049f,rgb(0x523326),5);
        for(int j=-1;j<=1;j++){
            V tip=top+along*(j*.58f)-Y*(abs(j)*(.29f+.36f*random01(seed+11*j)))+out*(j*.24f);
            if(j)b.tube(top-Y*.89f,tip,.056f,.024f,black,4);
            float crown=.47f+.34f*random01(seed+33*j);
            plant(tip,crown,.46f,pine,seed+33*j);
            for(int l=0;l<5;l++){
                unsigned key=bits(seed+33*j+l);
                V axis=radial(l*2.4f+seed%23);
                V tuft=tip+axis*(.63f*crown)+Y*(.53f*random01(key));
                float radius=crown*(.41f+.29f*random01(key+2));
                plant(tuft,radius,species==1?.57f:.31f,l%3?jade:sage,key);
                for(int m=0;m<6;m++){
                    V dir=radial(m*2.4f+l);
                    leaf(tuft+dir*(radius*.57f),dir*(radius*.68f)+Y*(.41f*random01(key+m)),
                         .102f,m%3?jade:sage,key+m);
                }
            }
        }
    }
}
// Faceted curtain walls follow a stack of floor outlines. The same outline
// drives the glazing, edge girders, penthouses and illuminated parapets.
void arcology(Batch& b,V center,float r,float height,int id){
    int style=id%5,faces=style==1?20:style==3?8:16;
    int floors=max(6,int(height/3.68f));
    V hue=signColor(id+2),alloy=style==3?rgb(0xac9076):rgb(0x8a9ca9);
    float sign=center.x>0?1.f:-1.f;
    auto edge=[&](int k,float floor,float lip=0.f){
        float u=floor/floors,a=TAU*k/faces;
        float turn=.12f,rx=r,rz=r;
        V p=center+Y*(height*u);
        if(style==0){ // Twisted office with a square footprint and a sloping crown.
            turn+=1.32f*u;
            rx*=1-.37f*u; rz*=1.1f-.49f*u;
            p.x+=sign*r*.54f*u*u;
            p.y+=max(0.f,u-.71f)*r*2.31f*cosf(a);
        }else if(style==1){ // Overlapping elliptical conservatories.
            rx*=.91f+.16f*cosf(PI*floor/2.5f);
            rz*=.83f+.14f*cosf(PI*floor/2.5f);
            p.x+=r*.29f*sinf(u*8);
        }else if(style==2){ // Setback residences.
            float t=floorf(u*3.8f)*.137f;
            rx*=1.06f-t;rz*=1.08f-t; p.x+=sign*r*t;
        }else if(style==3){ // Prism with a split, swept top.
            turn=PI/8;
            rx*=1.06f-.41f*u*u;
            rz*=.87f-.24f*u;
            p.y+=max(0.f,u-.72f)*r*(3.88f*cosf(a)+1.62f*sinf(a*2));
        }else{
            rx*=.78f+.26f*sinf(PI*u);
            rz*=.85f-.32f*u;
            turn+=.73f*u;
            p.z+=u*u*r*.63f;
        }
        auto contour=[&](float x){
            return style==0||style==2?copysignf(powf(abs(x),.52f),x):x;
        };
        return p+radial(turn)*(contour(cosf(a))*(rx+lip))
                +radial(turn+PI*.5f)*(contour(sinf(a))*(rz+lip));
    };
    for(int j=0;j<floors;j++){
        bool garden=(style==1?j%5==0||j%5==2:style==2?j%2==1:(j+id)%3==0);
        for(int k=0;k<faces;k++){
            V a=edge(k,float(j)),d=edge(k+1,float(j));
            V p=edge(k,float(j+1)),q=edge(k+1,float(j+1));
            float panes=r*TAU/faces;
            b.quad(a,d,q,p,alloy,32,float(id*100+j),k*panes,(k+1)*panes);
            if(j==floors-1){
                V top=center+Y*height;
                b.quad(p,q,top,top,metal,Paint);
            }
            if((style==0&&k%4==0)||(style==3&&k%2==0)||(style==2&&k%4==2)){
                b.tube(a,p,r*.023f,r*.022f,alloy,5,Paint,0,false);
                if(k%3==0)b.tube(edge(k,float(j),.21f),edge(k,float(j+1),.21f),.043f,.043f,hue,5,PublicLamp,1.55f,false);
            }
            if(style==4&&k%4==0){
                int l=k+j;
                b.tube(edge(l,float(j),.17f),edge(l+1,float(j+1),.17f),.19f,.19f,alloy,5,Paint,0,false);
                b.tube(edge(k-j,float(j),.14f),edge(k-j-1,float(j+1),.14f),.114f,.114f,metal,5,Paint,0,false);
            }
            float floor=float(j+1);
            V mid=(p+q)*.5f;
            bool front=(mid.x-center.x)*mid.x+(mid.z-center.z)*(mid.z+24)<0;
            bool portal=abs(mid.y-25.68f)<4.5f&&abs(mid.z+.433f*mid.x-35.32f)<5;
            if(garden&&front&&!portal&&center.z>0&&center.z<106&&mid.y>17.9f&&mid.y<89&&floor<floors*.76f){
                terrace(b,p,q,edge(k,floor,1.94f),edge(k+1,floor,1.94f),bits(id*891+37*j+k));
            }else if(j==floors-1||(style==2&&j%4==1)){
                V g=edge(k,floor,.26f),h=edge(k+1,floor,.26f);
                b.quad(p,q,h,g,steel,Paint);
                b.quad(g,h,h-Y*.51f,g-Y*.51f,hue*1.67f,PublicStrip,.165f);
            }
        }
    }
    V mast=edge(0,float(floors));
    b.tube(mast,mast+Y*(r*.56f),.138f,.037f,steel,6);
    b.box(mast+Y*(r*.56f),{.175f,.26f,.175f},red,Light,5);
}
// The level transit viaduct is shared by the route geometry and the moving carriages.
V viaduct(float u){
    return {u,18.47f,62.f};
}
void skyline(Batch& b){
    arcology(b,{-30,0,46},8.21f,144,9);
    arcology(b,{31,0,47},8.13f,113,13);
    // A pair of observation decks and a red aviation beacon mark the spire.
    for(float h:{119.f,138.f}){
        V c={-30,h,51};
        b.tube(c-Y*3,c,6.6f,10.63f,metal,32,Paint);
        b.tube(c-Y*.33f,c-Y*.11f,10.37f,10.66f,cyan,32,Light,2.54f,false);
        for(int i=0;i<28;i++){
            V d=radial(i*TAU/28);
            b.tube(c-Y*3+d*6.73f,c+d*10.72f,.174f,.16f,steel,5,Paint,0,false);
        }
        b.tube(c,c+Y*2.13f,10.63f,9.17f,black,32,Glass);
        b.tube(c+Y*2.13f,c+Y*2.34f,9.48f,9.48f,amber,32,Light,2.87f);
    }
    V point={-30,143,51};
    b.tube(point,point+Y*21,3.64f,.43f,steel,12,Paint);
    b.tube(point+Y*21,point+Y*34,.43f,.06f,metal,8);
    b.box(point+Y*34,{.48f,.61f,.48f},red,Light,6);
    arcology(b,{-29,0,62},6.42f,36,2);
    arcology(b,{36,0,85},8.51f,58,6);
    arcology(b,{-52,0,119},10,114,3);
    arcology(b,{63,0,151},12,101,7);
    arcology(b,{-12,0,143},4.21f,56,5);
    arcology(b,{13,0,153},5.02f,46,0);
    for(int s:{-1,1}){
        arcology(b,{s*53.f,0,23},10,s>0?53.f:77.f,s>0?14:12);
        for(int i=0;i<5;i++){
            float x=s*(19.f+12.f*i),z=83+23.f*i,h=between(33,49);
            tower(b,{x,0,z},6,9,h,8+i);
            for(int j=-1;j<=1;j++){
                V p={x+2*j,h,z}; float tip=between(2,23);
                b.tube(p,p+Y*tip,.713f,.085f,metal);
                b.box(p+Y*tip,{.164f,.47f,.164f},pink,Light,4);
            }
        }
    }
    for(int i=-39;i<39;i++){
        V a=viaduct(float(i)),d=viaduct(float(i+1));
        for(int s:{-1,1}){
            V p=a+Z*(s*1.62f),q=d+Z*(s*1.62f);
            b.quad(p-Y*1.34f,q-Y*1.34f,q-Y*.44f,p-Y*.44f,metal,Grill);
            b.quad(p-Y*.44f,q-Y*.44f,q+Y*.22f,p+Y*.22f,pink*2.28f,Strip,.216f);
            b.tube(p-Y*.16f,p+Y*.69f,.049f,.054f,black,4);
            if(i%4==0){
                b.tube(p-Y*.187f,viaduct(float(i+4))+Z*(s*1.62f)-Y*1.32f,.164f,.147f,black,5);
                b.box(p-Y*1.37f,{.19f,.19f,.19f},amber,Light,4);
            }
        }
        b.quad(a-Z*1.62f,d-Z*1.62f,d+Z*1.62f,a+Z*1.62f,metal);
        if(i%2==0)b.box(a-Y*1.18f,{.181f,.73f,3.36f},black);
    }
}
