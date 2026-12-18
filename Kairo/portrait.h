// The head is sculpted in metres in its own tilted coordinate frame. Vertices
// concentrate around the nose and eyes, where the surface changes fastest.
void portrait(Batch& b,V neck,float turn,unsigned key,V skin,V coat,bool nearView,float t,float pitch,float roll,bool seated=false){
    V base=b.origin,front=b.forward;
    b.frame(b.world(neck),front*cosf(turn)+b.right*sinf(turn));
    size_t first=b.a.size();
    int style=(key/11)%9;
    bool hood=!seated&&(style==2||style==6);
    bool narrow=key%3==0;
    V dye=key%7==1?rgb(0x502618):key%7==4?rgb(0xa8784b):key%11==0?rgb(0x543451):rgb(0x15111a);
    int n=nearView?16:8;
    float breadth=.916f+.167f*random01(key+104);
    float jaw=(narrow?.911f:.966f)+.127f*random01(key+105);
    float nose=.016f+.011f*random01(key+81);
    float seed=1.f+float(key%8191);
    if(nearView){
        // Jaw, lip rolls, alar base, cheek, lower lid, socket, brow and scalp.
        static const V shape[]={
            {.022f,.051f,.093f},{.042f,.055f,.119f},{.057f,.063f,.126f},
            {.066f,.078f,.127f},{.069f,.086f,.129f},{.071f,.094f,.13f},
            {.071f,.108f,.131f},{.073f,.114f,.132f},{.076f,.125f,.133f},
            {.078f,.136f,.134f},{.08f,.147f,.134f},{.081f,.157f,.135f},
            {.082f,.166f,.136f},{.082f,.179f,.136f},{.081f,.202f,.133f},
            {.077f,.227f,.123f},{.066f,.249f,.107f},{.046f,.267f,.087f},
            {.021f,.278f,.058f},{.002f,.28f,.029f}};
        int around=seated?32:40;
        surface(b,around,20,true,skin,Face,[&](int i,int j){
            V row=shape[j];
            float a=TAU*i/around;
            a-=.596f*sinf(a);
            float f=cosf(a),x=sinf(a)*row.x*breadth*(1+(jaw-1)*clamp((9.f-j)*.144f,0.f,1.f));
            float y=row.y;
            float mid=.023f+.034f*clamp((.122f-y)*14.f,0.f,1.f);
            float z=mid+(row.z-mid)*(f>0?f*(1.35f-.35f*f):f);
            if(f>0){
                float cheek=abs(x)-.034f;
                float orbit=expf(-cheek*cheek*1770.f);
                z+=orbit*(j==8?.0045f:j==9?.002f:j==10?-.005f:j==11?-.004f:j==12?.002f:0.f);
                if(j>=6&&j<=12){
                    const float profile[]={.24f,.88f,1.f,.769f,.553f,.352f,.073f};
                    float width=j<8?.018f:.013f;
                    z+=nose*profile[j-6]*expf(-x*x/(width*width));
                }
                if(j<=6){
                    const float lips[]={0,0,.001f,-.004f,.004f,.002f,-.002f};
                    z+=lips[j]*expf(-x*x*1490);
                }
            }
            y+=(1.f-f)*.022f*clamp((.122f-y)*18.f,0.f,1.f);
            return V{x,y,z};
        },seed);
        for(size_t i=first;i<b.a.size();i++){
            Vertex& v=b.a[i];
            V q=v.p-b.origin;
            if(q.x*b.forward.x+q.z*b.forward.z<.044f*b.scale)v.id=0;
        }
        for(float s:{-1.f,1.f}){
            V ear={s*.079f*breadth,.128f,.017f};
            oval(b,ear,{.013f,.031f,.019f},skin*.776f,Face,8);
            oval(b,ear+X*(s*.010f),{.004f,.018f,.011f},skin*.334f,Face,6);
            oval(b,{s*.01f,.112f,.134f},{.007f,.004f,.007f},skin*.85f,Face,7);
            if(key%6==0)oval(b,ear+X*(s*.013f),{.009f,.013f,.012f},steel,Trim,7);
            if(key%5==2){
                V lens={s*.034f,.147f,.139f};
                oval(b,lens,{.029f,.016f,.004f},black,Glass,10);
                b.tube(lens+X*(s*.025f),ear+Y*.016f,.002f,.003f,black,4,Trim);
            }
        }
        if(key%5==2)b.tube({-.014f,.151f,.145f},{.014f,.151f,.145f},.002f,.002f,black,4);
        if(!seated&&!hood&&key%7==4){
            auto shield=[](int i,int j){
                float a=(i-10)*.15f;
                return V{.092f*sinf(a),.128f+.043f*j+.011f*(1-cosf(a)),.02f+.14f*cosf(a)};
            };
            surface(b,21,2,false,black,Glass,shield);
            surface(b,21,2,false,signColor(key),PublicLamp,[&](int i,int j){
                return shield(i,1)+Y*(j*.006f);
            },1.66f);
        }
    }else{
        loft(b,skin,Face,n,{{{0,.045f,.096f},.019f,.024f},{{0,.065f,.062f},.056f*jaw,.074f},
            {{0,.108f,.037f},.075f,.101f},{{0,.154f,.029f},.082f,.105f},
            {{0,.194f,.027f},.078f,.108f},{{0,.231f,.022f},.073f,.094f},
            {{0,.268f,.02f},.028f,.049f}},X,Z,seed);
    }
    if(hood){
        loft(b,coat,Cloth,n,{{{0,-.048f,-.037f},.16f,.134f},{{0,.048f,-.037f},.119f,.092f},
            {{0,.143f,-.021f},.105f,.104f},{{0,.238f,.002f},.105f,.129f},
            {{0,.272f,.019f},.092f,.112f},{{0,.3f,.021f},.058f,.069f},{{0,.311f,.016f},.004f,.004f}});
        if(nearView){
            // A rolled opening connects the crown to the cheek and throat.
            surface(b,24,5,true,coat*.64f,Cloth,[&](int i,int j){
                V a=circle.p[24][i];
                float u=j*.25f;
                float y=.136f+a.z*(.098f+.056f*u);
                float width=.074f+.041f*u+.008f*a.z;
                float z=.087f+.047f*max(0.f,a.z)+.013f*sinf(PI*u)-.076f*u*u;
                return V{a.x*width,y,z};
            });
            loft(b,coat*.39f,Cloth,14,{{{0,-.018f,.009f},.124f,.114f},
                {{0,.016f,.018f},.112f,.122f},{{0,.042f,.019f},.097f,.108f},
                {{0,.043f,.011f},.071f,.077f}});
        }
    }else{
        // Front hairline sweeps back over the ears. Lower in back for longer cuts.
        surface(b,n,6,true,dye,Hair,[&](int i,int j){
            V d=circle.p[n][i];
            float back=clamp(.53f-.65f*d.z,0.f,1.f);
            float bang=.0045f*sinf(i*2.87f+style)+.009f*d.x;
            bang+=.014f*sinf(d.x*3.8f+style)*max(0.f,d.z);
            if(!j)return V{.081f*d.x*breadth,.20f+bang-back*(style==3?.31f:.142f),.023f+.119f*d.z-back*.028f};
            const V shape[]={{},{.092f,.221f,.116f},{.094f,.24f,.117f},{.08f,.269f,.102f},
                            {.052f,.287f,.067f},{.001f,.297f,.001f}};
            V v=shape[j];
            float cut=style==7?.85f:style==5?.84f:.91f+.09f*random01(key+387);
            return V{d.x*v.x*breadth,.2f+cut*(v.y-.2f)-(j==1?.094f*back:0.f)+bang*.36f,.018f+d.z*v.z};
        });
        if(style==4||style==0&&!seated)oval(b,{0,.258f,-.065f},{.065f,.06f,.067f},dye,Hair);
        if(!seated&&(style==1||style==8))loft(b,dye,Hair,7,{{{.025f+.033f*sinf(t*6.5f+key%25),-.02f,-.174f+.022f*sinf(t*11.f)},.014f,.02f},
            {{.012f,.067f,-.136f},.047f,.041f},{{0,.174f,-.111f},.039f,.058f},
            {{0,.209f,-.071f},.028f,.032f}});
        if(nearView && style!=5&&style!=7){
            // Sweep a tapered fringe towards the temple, varying the part by person.
            for(int i=0;i<10;i++){
                float x=(i-4.5f)*.0127f;
                float part=(key%2?1.f:-1.f);
                float v=random01(key+578+i);
                V root={x*.62f-part*.029f,.254f,.096f-7*x*x};
                V curl={x,.224f+.012f*v,.137f-6.9f*x*x};
                V end={x+part*.013f,.194f+.024f*v+part*x*.19f,.137f-7.5f*x*x};
                b.tube(root,curl,.008f,.009f,dye*(.72f+.83f*v),4,Hair,0,false);
                b.tube(curl,end,.009f,.0006f,dye*(.72f+.83f*v),4,Hair,0,false);
            }
            for(int i=0;i<15;i++){
                float side=i<7?-1.f:1.f;
                float a=random01(key+792+i);
                float drop=style==3?.128f:.024f;
                V start={side*(.016f+.048f*a),.252f,.09f-.034f*a};
                V middle={side*(.057f+.029f*a),.209f,.112f-.057f*a};
                V tip={side*(.074f+.011f*a),.147f-a*drop,.061f-a*.035f};
                b.tube(start,middle,.011f,.009f,dye*(.81f+.59f*a),4,Hair,0,false);
                b.tube(middle,tip,.009f,.001f,dye,4,Hair,0,false);
            }
        }
        if(style==5){
            oval(b,{0,.236f,.01f},{.114f,.088f,.132f},coat,Cloth,10);
            oval(b,{0,.208f,.122f},{.085f,.012f,.082f},coat*.65f,Cloth);
        }
    }
    // Rotate about the base of the skull, carrying ears, lenses and hair together.
    V pivot=b.world({0,.085f,.033f});
    float cp=cosf(pitch),sp=sinf(pitch),cr=cosf(roll),sr=sinf(roll);
    auto tilt=[&](V p){
        float x=p.x*b.right.x+p.z*b.right.z,z=p.x*b.forward.x+p.z*b.forward.z;
        float y=p.y*cp-z*sp;
        return b.dir({x*cr-y*sr,x*sr+y*cr,z*cp+p.y*sp});
    };
    for(size_t i=first;i<b.a.size();i++){
        auto& v=b.a[i];v.p=pivot+tilt(v.p-pivot);v.n=tilt(v.n);
    }
    b.frame(base,front);
}
