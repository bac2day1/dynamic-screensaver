// Interior coordinates follow each model's roof, belt and glazing.
void Coachwork::interior(float time,bool detailed,bool close){
    const float front=shape.front,rear=shape.rear;
    float seatZ=shape.lead-(model==Delivery?.54f:sport?.31f:.337f);
    float track=shape.width*.429f;
    float sill=shape.belt;
    V leather=serial%4==0?rgb(0x5b3425):serial%4==1?rgb(0x28333c):rgb(0x181c24);
    V strip=cab?amber:serial%3==0?mint:serial%3==1?rgb(0x65afff):rgb(0xff7146);
    b.panel({0,sill-.205f,(front+rear)*.5f},X*(1.74f*shape.width),Z*(front-rear),black*.27f,Upholstery);
    b.panel({0,H-.079f,(shape.lead+shape.trail)*.5f},X*(1.42f*shape.width),
        Z*(shape.lead-shape.trail+.18f),black*.51f,Upholstery);
    float driverHeight=min(H-(sport?.374f:.397f),sill+.262f);
    for(float s:{1.f,-1.f}){
        float x=s*track;
        V p={x,driverHeight,seatZ-.109f};
        // Bolstered seat backs, adjustable head restraints and side piping.
        loft(b,leather,Upholstery,10,{{p+V{0,-.423f,.086f},.231f,.134f},
            {p+V{0,-.19f,.008f},.236f,.108f},{p-Y*.081f,.214f,.097f},
            {p-Y*.028f,.16f,.066f},{p-Y*.019f,.042f,.039f}});
        for(float k:{-1.f,1.f}){
            V mount=p+X*(k*.065f);
            b.tube(mount-Y*.057f,mount+Y*.065f,.009f,.009f,metal,5,Trim);
            if(detailed)b.tube(p+V{k*.194f,-.249f,-.069f},p+V{k*.149f,-.057f,-.075f},
                               .006f,.005f,steel,4,Upholstery);
        }
        V pad=p+V{0,.118f,-.011f};
        loft(b,leather,Upholstery,10,{{pad-Y*.096f,.088f,.043f},{pad-Y*.068f,.123f,.079f},
              {pad+Y*.049f,.118f,.079f},{pad+Y*.091f,.097f,.062f},{pad+Y*.103f,.016f,.014f}});
        if(detailed){
            V rearTrim=pad-Z*.08f;
            b.panel(rearTrim,X*.11f,Y*.009f,strip,Light,.28f);
            if(!sport&&model!=Pickup&&model!=Delivery){
                float backZ=max(shape.trail+.103f,seatZ-.859f);
                oval(b,{x,sill+.105f,backZ},{.136f,.11f,.096f},leather,Upholstery,10);
                oval(b,{x,sill-.064f,backZ},{.234f,.155f,.132f},leather,Upholstery);
            }
            V armrest={s*.786f*shape.width,sill-.004f,0};
            b.tube(armrest+Z*(rear+.22f),armrest+Z*(front-.227f),.043f,.048f,black,5,Upholstery);
            b.tube(armrest+Z*(rear+.271f)+Y*.035f,armrest+Z*(front-.264f)+Y*.035f,
                   .007f,.007f,strip,5,Light,.44f,false);
        }
        if(s>0&&serial%5>1)continue;
        unsigned k=bits(serial+(s<0?417:73));
        V skin=rgb(0xd59471)*(.63f+.42f*random01(k+2));
        V jacket=serial%3?rgb(0x293443):rgb(0x55433c);
        V neck={x,driverHeight+.006f*sinf(time*2+k%15),seatZ+.086f};
        loft(b,jacket,Upholstery,10,{{neck+V{0,-.394f,.084f},.194f,.153f},
            {neck-Y*.125f,.229f,.119f},{neck-Y*.061f,.211f,.105f},{neck+Y*.018f,.068f,.068f}});
        loft(b,skin,Coat,8,{{neck-Y*.013f,.063f,.066f},{neck+Y*.125f,.057f,.064f}});
        float look=.077f*sinf(time*1.37f+k%21)+s*.286f*ease((cosf(time*.78f+k%31)-.62f)*3);
        portrait(b,neck,look,k,skin,jacket,close,time,.067f+.031f*sinf(time*1.1f),.018f,true);
        V belt=neck+V{s*.139f,-.031f,.06f};
        b.tube(belt,belt+V{-s*.249f,-.33f,.155f},.023f,.02f,black,5,Upholstery);
        if(s<0&&detailed){
            V hub=neck+V{0,-.085f,.402f};
            V up=unit(Y+Z*.27f);
            surface(b,20,7,true,black,Upholstery,[&](int i,int j){
                V a=circle.p[20][i],r=circle.p[7][j];
                V d=X*a.x+up*a.z;
                return hub+d*(.148f+.014f*r.x)+Z*(r.z*.015f);
            });
            oval(b,hub,{.061f,.048f,.038f},metal,Upholstery);
            for(float u:{1.f,-1.f}){
                V grip=hub+X*(u*.141f)+up*(u*.027f);
                b.tube(hub,grip,.023f,.014f,metal,6,Upholstery);
                b.tube(neck+V{.177f*u,-.131f,.042f},grip-Z*.042f,.078f,.042f,jacket,8,Upholstery);
                oval(b,grip,{.036f,.054f,.049f},skin,Coat);
            }
        }
    }
    float dashZ=seatZ+.642f,dashY=waist(front)+.041f;
    loft(b,black,Upholstery,18,{{{0,dashY-.14f,dashZ},shape.width*.845f,.353f},
        {{0,dashY-.014f,dashZ},shape.width*.845f,.294f},{{0,dashY+.019f,dashZ},shape.width*.721f,.228f},
        {{0,dashY+.021f,dashZ},.023f,.031f}});
    if(detailed){
        // A dual-view display, light bar and overhead mirror.
        V panel={0,dashY+.083f,dashZ-.044f};
        b.panel(panel,X*.316f,Y*.132f+Z*.034f,strip,Console,float(serial%59));
        b.panel({-track,dashY+.065f,dashZ},X*.259f,Y*.085f,cyan,Console,2);
        b.tube({-.711f,dashY+.03f,dashZ},{.711f,dashY+.03f,dashZ},.009f,.009f,strip,5,Light,.295f,false);
        V mirror={0,H-.146f,shape.lead+.061f};
        b.tube(mirror,mirror+Y*.119f,.012f,.015f,black,5);
        oval(b,mirror,{.127f,.042f,.039f},black,Upholstery);
        b.panel(mirror+Y*.021f+Z*.039f,X*.029f,Y*.008f,strip,Light,1.19f);
        if(model!=Delivery){
            b.panel({0,sill+.071f,rear+.142f},X*.494f,Y*.012f,red,Light,.212f);
        }
    }
}
