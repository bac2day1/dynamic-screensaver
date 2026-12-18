// One level express line crosses the avenue between the two towers
// and continues along the waterfront.
// Build the opaque rails once, then submit the shell with the glass pass.
const V linkOrigin={32.6f,25.68f,21.2f};
const V linkDir=unit({1,0,-.433f});
constexpr float linkStart=-70.72f,linkEnd=76.16f;
void expressStation(Batch& b){
    b.frame(linkOrigin,linkDir);
    const float mid=.5f*(linkStart+linkEnd),length=linkEnd-linkStart;
    for(float s:{-1.f,1.f}){
        b.box({s*.84f,-1.18f,mid},{.266f,.32f,length},steel,Paint);
        b.panel({s*.999f,-1.29f,mid},Z*length,Y*.35f,cyan*2.14f,Strip,.27f);
    }
    b.box({0,-1.37f,mid},{1.98f,.26f,length},metal,Grill);
    for(int i=-26;i<=28;i++){
        V p=Z*(2.72f*i);
        b.tube(p,p+Z*.103f,1.52f,1.52f,steel,24,Paint,0,false);
        if(i%4==0){
            b.tube(p-Z*.14f,p,1.56f,1.56f,black,24,Paint,0,false);
            b.tube(p-Z*.101f,p-Z*.067f,1.58f,1.58f,cyan,24,Light,2.49f,false);
        }
    }
    // Compression rings mark the portals on either side of the span.
    for(float at:{-61.f,-14.f,3.f}){
        V p=Z*at;
        b.tube(p-Z*.58f,p+Z*.58f,1.84f,1.84f,metal,28,Paint,0,false);
        b.tube(p-Z*.076f,p+Z*.076f,1.85f,1.85f,amber,28,Light,1.88f,false);
    }
    for(int j=1;j<=3;j++){
        V p=Z*(j*16.32f);
        float anchor=-3.2f-6.91f*j;
        b.tube(p-Y*1.51f,p+V{anchor,-6.69f,0},.35f,.71f,metal,8);
        b.tube(p-Y*1.51f,p+V{anchor,3.18f,0},.197f,.3f,steel,8);
    }
    b.frame();
}
void expressPods(Batch& b,Batch& panes,float t){
    panes.frame(linkOrigin,linkDir);
    panes.tube(Z*linkStart,Z*linkEnd,1.49f,1.49f,cyan,28,33,0,false);
    panes.frame();
    int trip=int((t+4.25f)/15.73f);
    int sign=trip%2?1:-1;
    float clock=fmodf(t+4.25f,15.73f);
    float speed=12.8f+random01(trip+eventSeed)*7.27f;
    for(int j=0;j<3;j++){
        float d=3.f+sign*((clock-7.865f)*speed-j*8.47f);
        if(d<linkStart||d>linkEnd)continue;
        size_t first=b.a.size();
        b.frame(linkOrigin+linkDir*d,linkDir*float(sign));
        V trim=signColor(4+trip);
        loft(b,rgb(0xd2d8e3),Paint,18,{{Z*(-3.76f),.045f,.046f},{Z*(-3.53f),.48f,.45f},
            {Z*(-2.77f),1.06f,.973f},{Z*(-1.72f),1.18f,1.061f},{Z*1.74f,1.18f,1.061f},
            {Z*2.72f,1.07f,.977f},{Z*3.51f,.581f,.48f},{Z*3.76f,.03f,.014f}},X,Y);
        for(float s:{-1.f,1.f}){
            b.panel({s*1.176f,.132f,0},Z*4.34f,Y*.973f,trim,31,121.f+j);
            b.tube({s*.87f,-.71f,-2.54f},{s*.87f,-.71f,2.54f},.084f,.084f,trim,7,Light,4);
        }
        b.tube(Z*3.51f,Z*3.56f,.551f,.52f,white,16,Light,4.3f);
        b.tube(Z*(-3.57f),Z*(-3.51f),.502f,.54f,red,16,Light,4.6f);
        b.motion(first,linkDir*(sign*speed));
        b.frame();
    }
}
