// Curving branch skeleton and many small, three-dimensional leaf clusters.
void limb(Batch& b,V root,V axis,float length,int depth,V tint){
    V tip=root+axis*length;
    float r=length*.054f;
    b.tube(root,tip,r,.64f*r,rgb(0x241726),depth>2?7:4,Solid,0,false);
    if(depth>0){
        float az=between(0,TAU);
        for(int j=0;j<(depth==4?5:3);j++){
            V ray=radial(az+TAU*j/(depth==4?5.f:3.f));
            V direction=unit(axis*.69f+ray*between(.59f,1.25f)+Y*between(-.41f,.41f));
            limb(b,tip,direction,length*between(.54f,.79f),depth-1,tint);
        }
        return;
    }
    for(int j=0;j<31;j++){
        V delta={between(-1,1),between(-1,1),between(-1,1)};
        V center=tip+delta*length;
        float w=between(.043f,.137f);
        V color=tint*between(.13f,1.29f);
        V x=radial(between(0,TAU))*w+Y*(w*between(-.71f,.71f));
        V y={w*between(-.48f,.48f),w*between(.32f,.85f),w*.36f};
        b.quad(center-x,center-y,center+x,center+y,color,17,rnd());
    }
}
// Group a single flower colour with contrasting foliage instead of scattering
// unrelated plants. The root stays inside the planter or roof trough.
void planting(Batch& b,V root,float size,unsigned seed,int style){
    const V foliage[]={rgb(0x449858),rgb(0x42ad95),rgb(0xa8bd44),rgb(0x869ed6),rgb(0x95284b)};
    const V petals[]={rgb(0xff761e),rgb(0xfd9cdb),rgb(0xffdd72),rgb(0xbf8bff),rgb(0xffb8a4)};
    V green=foliage[style];
    bool blades=style==2,fan=style==1||style==4;
    for(int i=0;i<23;i++){
        unsigned key=bits(seed+29*i);
        V dir=radial(i*2.4f+seed%21),perp=cross(Y,dir);
        float length=size*(.51f+.55f*random01(key));
        float width=length*(blades?.024f:fan?.126f:.079f);
        float spread=(.21f+.64f*random01(key+91))*(blades?.63f:1.f);
        V start=root+dir*(size*.15f*random01(key+2));
        V hue=green*(.41f+.94f*random01(key+5));
        surface(b,3,6,false,hue,Foliage,[&](int col,int row){
            float u=row*.2f;
            float rise=u*(blades?1.28f:1.04f)-spread*u*u*(fan?.71f:.93f);
            V center=start+(dir*(spread*u)+Y*rise)*length;
            float blade=width*sinf(u*PI)*(.72f+u*.66f);
            return center+(perp*float(col-1)+Y*(col==1?.31f:0.f))*blade;
        },random01(key+7));
        if(i%3!=0||style==4)continue;
        V stem=start+dir*(length*.42f)+Y*(size*(.57f+.49f*random01(key+34)));
        b.tube(start,stem,.011f,.006f,green*.39f,3,Solid,0,false);
        if(blades||style==3){
            for(int j=0;j<5;j++){
                V tip=stem+Y*(size*.057f*j)+radial(j*2.4f)*(.043f*size);
                blossom(b,tip,size*(.079f-.009f*j),petals[style],key+j);
            }
        }else blossom(b,stem,size*(.086f+.073f*random01(key+9)),petals[style],key);
    }
}
void garden(Batch& b,V p,V tint,float size,int style){
    b.tube(p,p+Y*.473f,1.04f,1.15f,metal,12,Grill);
    b.tube(p+Y*.46f,p+Y*.538f,1.18f,1.18f,tint,12,PublicLamp,2);
    b.tube(p+Y*.54f,p+Y*.628f,1.18f,1.05f,black,12);
    V stem=p+Y*(size*.44f);
    b.tube(p,stem,.209f,.164f,black,8);
    limb(b,stem,unit(V{.09f,1,.026f}),size*.41f,4,tint);
    for(int i=0;i<8;i++){
        V root=p+Y*.629f+circle.p[8][i]*.68f;
        planting(b,root,i%2?.48f:.72f,137*style+i,i%3?style:4);
    }
}
V canopyTint(int side,int tree){
    const unsigned tints[][2]={{0xd32c72,0xd64923},{0xb37eea,0xeaa039},{0x64a764,0x64a764},
                               {0xce5c3f,0x509681},{0xe79d2a,0xc079d2}};
    return rgb(tints[tree][side>0]);
}
void avenue(Batch& b){
    for(int s:{-1,1}){
        float side=float(s);
        garden(b,{side*16.41f,0,8.18f},canopyTint(s,0),5.31f,s==1?2:3);
        garden(b,{side*11.41f,0,18.3f},canopyTint(s,1),4.13f,s==1?0:1);
        garden(b,{side*11.41f,0,31.7f},canopyTint(s,2),4.65f,2);
        garden(b,{side*23.61f,0,-8.51f},canopyTint(s,3),6.24f,s==1?3:0);
        garden(b,{side*39.81f,0,8.16f},canopyTint(s,4),5.76f,1);
        // Small service and lighting columns along the pavement.
        for(int k=0;k<5;k++){
            V p={side*(22.41f+19*k),0,8.28f};
            b.box(p+Y*3.38f,{.168f,6.78f,.185f},metal);
            b.box(p+Y*6.82f,{.26f,.18f,2.34f},black);
            b.box(p+Y*6.61f-Z*.68f,{.371f,.22f,1.08f},rgb(0xffc187),PublicLamp,8);
            b.box(p+Y*1.53f,{.78f,3.06f,.891f},metal,Grill);
            b.panel(p+Y*1.98f-Z*.452f,X*.58f,Y*1.061f,cyan,Window);
        }
        V p={side*26.5f,0,24.17f};
        arcology(b,p,s==1?8.43f:8.67f,s==1?61.f:48.f,s==1?0:1);
        marquee(b,{side*22.1f,s==1?24.7f:27.9f,8.08f},X,2.34f,10.8f,s==1?amber:red,blade(s==1?7:1));
        if(s==1)marquee(b,{17.91f,26.37f,12.92f},X,1.53f,8.14f,pink,blade(0));
        for(float y:{18.2f,21.f}){
            if(s==1&&y>20)continue; // clearance over the landing deck
            b.box({side*18,y,18},{6.6f,.521f,9.91f},metal,Grill);
            b.panel({side*18,y-.21f,12.97f},X*6.8f,Y*.42f,(s==1?pink:cyan)*2.3f,PublicStrip,.21f);
        }
    }
}
