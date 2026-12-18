// One continuous cross-section from the sill, over both fenders to the
// opposite sill. The lower edge follows the openings around the wheels.
// Dimensions are half length, roof height, shoulder height, half width, tyre
// radius, then the four longitudinal stations of the passenger compartment.
enum Model { Crossover, Berlinetta, Delivery, Hatch, Saloon, Pickup, Roadster, Executive, Touring,
             Capsule, Fastback, Spyder, Mini, ShuttleVan, ModelCount };
struct Profile {float length,height,belt,width,radius,rear,front,trail,lead;};
static constexpr Profile fleet[]={
    {2.45f,1.756f,1.101f,1.009f,.377f,-2.217f,1.346f,-1.72f,.519f},
    {2.314f,1.267f,.877f,.998f,.34f,-1.974f,1.022f,-.884f,.035f},
    {2.712f,2.31f,1.164f,1.045f,.381f,-2.462f,2.096f,-2.35f,1.439f},
    {1.953f,1.51f,.934f,.865f,.311f,-1.734f,1.19f,-1.326f,.47f},
    {2.34f,1.493f,.985f,.936f,.348f,-1.719f,1.291f,-1.015f,.372f},
    {2.756f,1.844f,1.166f,1.04f,.406f,-.881f,1.422f,-.671f,.762f},
    {2.188f,1.229f,.86f,.954f,.322f,-1.442f,.814f,-.877f,-.067f},
    {2.591f,1.462f,.989f,.98f,.361f,-1.951f,1.516f,-1.301f,.479f},
    {2.425f,1.515f,1.009f,.956f,.358f,-2.229f,1.182f,-1.926f,.281f},
    {1.841f,1.618f,.96f,.872f,.307f,-1.529f,1.397f,-.751f,.594f},
    {2.519f,1.354f,.933f,1.002f,.362f,-2.087f,1.178f,-.906f,.183f},
    {2.246f,1.202f,.844f,1.029f,.341f,-1.551f,.952f,-.706f,-.084f},
    {1.748f,1.409f,.911f,.809f,.289f,-1.536f,1.018f,-1.029f,.27f},
    {2.684f,1.994f,1.034f,1.028f,.357f,-2.39f,1.924f,-2.004f,1.196f}
};
struct Coachwork{
    Batch& b;
    V paint;
    float L,H;
    bool sport,utility,cab;
    unsigned serial;
    Model model;
    const Profile& shape;
    float axle()const{return L-(L<2.f?.68f:.885f);}
    float roundness()const{
        return model==Capsule?1.56f:model==Mini?1.28f:sport?1.16f:utility?.34f:.83f;
    }
    float tyre()const{return shape.radius;}
    float waist(float z)const{
        float f=z/L;
        float nose=max(0.f,f),tail=max(0.f,-f);
        return shape.belt-.051f*f-(.076f+.076f*roundness())*nose*nose*nose
              -(.016f+.063f*roundness())*tail*tail*tail*tail
              +.032f*roundness()*f*f;
    }
    float breadth(float z)const{
        float d=abs(z)-axle();
        float tip=max(0.f,d)/(L-axle());
        return shape.width+(.036f+.032f*roundness())*max(0.f,1-2.4f*d*d)
               -.046f*roundness()*tip*tip-.058f*max(0.f,d*d-.15f);
    }
    float cap(float x)const{return (.101f*x*x+.211f*x*x*x*x)*(.62f+.54f*roundness());}
    void hull(bool detailed){
        float a=axle(),r=tyre(),cut=r+.037f,base=utility?.24f:.164f;
        V rows[48];
        int size=0,segments=detailed?14:7;
        auto row=[&](float z,float h){rows[size++]={breadth(z),h,z};};
        row(-L,base+.047f);row(-L+.29f,base);
        for(float e:{-1.f,1.f}){
            row(e*a-cut-.039f,base);
            for(int i=0;i<=segments;i++){
                float angle=i*PI/segments;
                row(e*a-cut*cosf(angle),r+cut*sinf(angle));
            }
            row(e*a+cut+.039f,base);
            if(e<0){float z=.66f*(a-cut);row(-z,base);row(0,base);row(z,base);}
        }
        row(L-.29f,base);row(L,base);
        // Two extra cuts at each end keep the dash well separate from the trunk and hood.
        for(float edge:{shape.rear+.021f,shape.front-.017f})for(float dz:{-.031f,.031f}){
            float z=edge+dz,off=abs(abs(z)-a);
            row(z,off<cut?r+sqrtf(max(.0f,cut*cut-off*off)):base);
        }
        sort(rows,rows+size,[](V p,V q){return p.z<q.z;});
        auto point=[&](int i,int j){
            V p=rows[j];
            float u=p.x,y=waist(p.z),h=p.y;
            float shoulder=y-.094f;
            float w[]={0,.48f,.699f,.82f,.91f,.971f,.998f,1.f,.998f,.984f,.969f,.968f,.924f};
            float v[]={y+.024f,y+.013f,y+.004f,y+.019f,y+.012f,y-.012f,y-.052f,shoulder,
                shoulder*.88f+h*.12f,shoulder*.59f+h*.41f,shoulder*.26f+h*.74f,shoulder*.121f+h*.879f,h};
            int k=abs(i-12);
            float s=i>12?1.f:-1.f;
            float x=u*w[k]+max(0.f,h-base)*(.009f*max(0,k-8));
            float q=max(0.f,(abs(p.z)-a-.27f)/(L-a-.27f));
            // Crown the bonnet between the swollen wheel arches.
            float ridge=max(0.f,1.f-2.8f*(abs(p.z)-a)*(abs(p.z)-a));
            if(k<=6)v[k]+=roundness()*(.055f*ridge*max(0.f,1.f-.45f*(k-4)*(k-4))+.026f*(1-w[k]*w[k]));
            bool cabin=k<=3&&p.z>shape.rear+.022f&&p.z<shape.front-.016f;
            return V{s*x,cabin?y-.341f:v[k],p.z-copysignf(q*q*cap(w[k]),p.z)};
        };
        surface(b,25,size,false,paint,Paint,point);
        for(int j:{0,size-1}){
            // Roll the hood into the front valance and the deck down into the bumper.
            float e=j?1.f:-1.f;
            surface(b,13,8,false,paint,Paint,[&](int i,int k){
                float x=(i-6)/6.f;
                float y=waist(e*L);
                const float ys[]={base+.019f,base+.083f,.34f,.456f,y-.207f,y-.116f,y-.06f,y-.009f};
                const float zs[]={-.073f,-.016f,.022f,.024f,.012f,.014f,.009f,-.02f};
                return V{x*rows[j].x,ys[k],e*(L+zs[k]-cap(x))};
            });
            surface(b,25,2,false,paint,Paint,[&](int i,int k){
                V p=point(i,j);float x=clamp(p.x/rows[j].x,-1.f,1.f);
                if(k){p.z=e*(L-cap(x)-.015f);p.y=i<6||i>18?p.y:waist(e*L)-.035f;}
                return p;
            });
        }
        b.box({0,base+.062f,0},{shape.width*1.65f,.144f,L*2-.41f},black*.14f);
        for(float s:{-1.f,1.f}){
            b.panel({s*(shape.width-.173f),.449f,0},Z*(L*2-.52f),Y*.542f,black*.09f);
            b.panel({s*(shape.width-.03f),base+.044f,0},Z*(2*a-.74f),Y*.13f,black*.21f);
            for(float e:{-1.f,1.f}){
                auto arch=[&](int i,int j){
                    float t=PI*i/segments;
                    float outer=cut+(j==0?.044f:j==1?.016f:0);
                    float z=e*a-outer*cosf(t);
                    return V{s*(breadth(z)+(j==0?.001f:j==1?.021f:j==2?.024f:-.204f)),r+outer*sinf(t),z};
                };
                surface(b,segments+1,3,false,utility?black:paint,utility?Trim:Paint,arch);
                surface(b,segments+1,2,false,black*.16f,Solid,[&](int i,int j){return arch(i,j+2);});
            }
        }
    }
    void wheel(float s,float e,float phase,bool close){
        const float r=tyre();
        float x=breadth(axle())-.017f;
        V p={s*x,r,e*axle()};
        int n=close?24:13;
        V side=X*s;
        // Rounded shoulder, tread, recessed bead and turned metal rim.
        loft(b,black*.24f,Coat,n,{{p-side*.249f,r*.86f,r*.86f},{p-side*.226f,r*.99f,r*.99f},
            {p-side*.056f,r,r},{p-side*.017f,r*.96f,r*.96f},{p,r*.865f,r*.865f},
            {p-side*.006f,r*.746f,r*.746f}},Y,Z);
        float a=r*(sport?.797f:utility?.609f:.715f);
        loft(b,steel,Trim,n,{{p-side*.019f,a,a},{p,a,a},{p+side*.004f,a*.959f,a*.959f},
            {p-side*.02f,a*.928f,a*.928f}},Y,Z);
        loft(b,black*.4f,Solid,n,{{p-side*.028f,a,a},{p-side*.029f,.001f,.001f}},Y,Z);
        if(!close)return;
        loft(b,metal*.6f,Trim,18,{{p-side*.024f,.189f,.189f},{p-side*.024f,.056f,.056f}},Y,Z);
        V hub=p+side*.004f;
        oval(b,p+V{-.011f*s,.006f,.176f*e},{.013f,.075f,.036f},sport?red*.5f:black,Coat);
        int blades=utility?6:sport?5:serial%2?10:13;
        for(int j=0;j<blades;j++){
            float t=phase+TAU*j/blades;
            V d={0,sinf(t),cosf(t)},u={0,cosf(t),-sinf(t)};
            V root=hub+d*.042f,tip=hub+d*(a*.953f);
            b.quad(root-u*.021f,root+u*.023f,tip+u*.038f,tip-u*.005f,steel,Trim);
            b.quad(root-u*.024f,root-u*.015f,tip-u*.002f,tip-u*.019f,black);
            if(sport)b.quad(root,root+u*.027f,tip-u*.052f,tip-u*.071f,steel,Trim);
        }
        loft(b,metal,Trim,10,{{hub,.063f,.063f},{hub+side*.015f,.051f,.051f},
            {hub+side*.019f,.003f,.003f}},Y,Z);
    }
    // A raked cabin with compound-curved glass, painted pillars, window seals and roof rails.
    void interior(float time,bool detailed,bool close);
    void cabin(Batch& panes,bool detailed){
        float rear=shape.rear,front=shape.front,trail=shape.trail,lead=shape.lead;
        float wb=shape.width*(model==Delivery?.951f:.897f);
        float wt=wb*(model==Delivery?.969f:sport?.728f:model==Capsule?.745f:.837f);
        auto seam=[&](float u,float t){
            float z=(rear+(front-rear)*u)*(1-t)+(trail+(lead-trail)*u)*t;
            float y=(waist(z)+.009f+.023f*(1-u))*(1-t)+(H-.079f)*t;
            float x=wb*(1-t)+wt*t+(.091f+.105f*roundness())*t*(1-t)-.058f*(2*u-1)*(2*u-1);
            y+=roundness()*(.067f*4*u*(1-u)-.065f)*t;
            return V{x,y,z};
        };
        for(float e:{1.f,-1.f}){
            auto glass=[&](float x,float t){
                V q=seam(e>0?1.f:0.f,t);
                float bend=1-x*x;
                return V{x*(q.x-.048f),q.y+bend*(.026f+.037f*t)-.039f*(1-t),
                    q.z+e*(.138f*bend+.05f+(.124f+.231f*roundness())*t*(1-t))};
            };
            int segments=detailed?14:8;
            int rows=detailed?6:3;
            surface(panes,segments+1,rows+1,false,black,AutoGlass,[&](int i,int j){
                return glass(e*(2.f*i/segments-1.f),float(j)/rows);
            },e);
            Vertex* start=panes.a.data()+panes.a.size()-(segments+1)*(rows+1);
            for(int j=0;j<=rows;j++)for(int i=0;i<=segments;i++){
                auto& v=start[j*(segments+1)+i];v.u=float(i)/segments;v.v=float(j)/rows;
            }
            surface(b,segments+1,6,false,paint,Paint,[&](int i,int j){
                float x=2.f*i/segments-1.f,u=j*.2f;
                V p=glass(x,1);
                p.z+=((lead+trail)*.5f-p.z)*u;
                p.y+=(.067f*roundness()+.025f)*u*(2-u);
                return p;
            });
            for(float s:{-1.f,1.f}){
                surface(b,5,rows+1,false,paint,Paint,[&](int i,int j){
                    float t=float(j)/rows;
                    V edge=seam(e>0?1.f:0.f,t);edge.x*=s;
                    V g=glass(s,t);
                    float a=i*.25f;
                    V p=g*(1-a)+edge*a+V{.054f*s,.039f,.027f*e}*(4*a*(1-a));
                    if(i==4){p.z-=.061f*e;p.x+=.008f*s;}
                    return p;
                });
                if(detailed&&e>0){
                    V w=glass(.83f*s,.056f)+Z*.009f;
                    b.tube(w,glass(.081f*s,.086f)+Z*.024f,.009f,.011f,black,4,0,0,false);
                }
            }
            // The roof turns down onto the side glass.
            surface(b,4,9,false,paint,Paint,[&](int i,int j){
                float u=j/8.f;
                V p=seam(u,1.f);
                p.x=e*(p.x+(i==0?.009f:i==1?.005f:i==2?-.041f:-.194f));
                p.y+=i==0?-.022f:i==1?.012f:i==2?.043f:.072f;
                return p;
            });
        }
        for(float s:{-1.f,1.f}){
            auto window=[&](float u,float t){
                V q=seam(u,t);q.x*=s;
                return q;
            };
            // A black B-pillar separates door glass, the C-pillar widens at its foot.
            auto pane=[&](float l,float r,int mat,V hue){
                const int cols=8,rows=6;
                Batch& dst=mat==AutoGlass?panes:b;
                surface(dst,cols,rows,false,hue,mat,[&](int i,int j){
                    if(s>0&&mat==AutoGlass)i=cols-1-i;
                    float t=float(j)/(rows-1);
                    float u=(l+(r-l)*i/(cols-1));
                    float d=(1-t)*.046f+t*.083f;
                    if(u>.02f&&u<.95f)u+=d*(.54f-u);
                    V p=window(u,t);
                    if(mat==Paint)p.x+=s*.005f;
                    return p;
                },2*s);
                Vertex* start=dst.a.data()+dst.a.size()-cols*rows;
                for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
                    auto& v=start[j*cols+i];v.u=float(i)/(cols-1);v.v=float(j)/(rows-1);
                }
            };
            if(model==Delivery){
                pane(0,.612f,Paint,paint);pane(.612f,.665f,Coat,black);
                pane(.665f,1,AutoGlass,black);
            }else if(sport){
                pane(0,.223f,Paint,paint);pane(.223f,1,AutoGlass,black);
            }else{
                float post=model==Touring?.615f:model==Pickup?.438f:.532f;
                pane(0,.109f,Paint,paint);pane(.109f,post,AutoGlass,black);
                pane(post,post+.047f,Coat,black*.17f);pane(post+.047f,1,AutoGlass,black);
            }
            surface(b,13,3,false,metal,Trim,[&](int i,int j){
                V p=window(i/12.f,.013f);
                p.x+=s*(.006f+j*.021f);
                p.y+=.007f-.013f*j;
                return p;
            });
            if(!detailed)continue;
            for(float u:{.119f,.553f}){
                if(sport&&u>.5f)continue;
                V p=window(sport?.245f:u,0);float z=p.z;
                V a={s*breadth(z),waist(z)-.071f,z};
                V c={s*(breadth(z)*.973f),.341f,z+.036f};
                b.tube(p,a,.006f,.006f,black,4,0,0,false);
                if(abs(z)<axle()-.427f)b.tube(a,c,.007f,.006f,black,4,0,0,false);
                float handleZ=z+.195f;
                oval(b,{s*breadth(handleZ),waist(handleZ)-.163f,handleZ},{.014f,.018f,.099f},metal,Trim);
            }
            V hinge=window(.913f,.09f);
            V mirror=hinge+V{.194f*s,.055f,0};
            b.tube(hinge,mirror,.033f,.023f,black,6);
            oval(b,mirror,{.119f,.064f,.101f},paint,Paint,10);
            oval(b,mirror-Z*.061f,{.103f,.048f,.052f},black,Glass);
            if(cab)b.panel({s*.994f,.713f,0},Z*1.77f,Y*.037f,black);
            V sill={s*(shape.width-.027f),utility?.277f:.213f,0};
            b.tube(sill-Z*(axle()-.412f),sill+Z*(axle()-.412f),.021f,.027f,metal,6,Trim);
            if(sport)b.tube(sill-Z*.92f,sill+Z*.92f,.009f,.009f,white,5,Light,.63f);
        }
    }
    void equipment(){
        if(model==Pickup){
            // Bed liner, bed rails and a narrow rollover hoop behind the cab.
            b.panel({0,shape.belt+.085f,-1.801f},X*1.764f,Z*1.417f,black,Grill);
            for(int j=-5;j<=5;j++)b.panel({j*.153f,shape.belt+.087f,-1.801f},X*.012f,Z*1.38f,metal);
        }
        for(float s:{1.f,-1.f}){
            if(model==Crossover||model==Touring){
                V rear={s*.617f,H+.047f,shape.trail+.197f},fore={s*.617f,H+.047f,shape.lead-.113f};
                b.tube(rear,fore,.029f,.029f,metal,7,Trim);
                b.tube(rear,rear-Z*.087f-Y*.131f,.037f,.047f,black);
                b.tube(fore,fore+Z*.093f-Y*.131f,.037f,.047f,black);
            }
            if(model==Pickup){
                V rail={.893f*s,shape.belt+.109f,-1.01f};
                b.tube(rail,rail-Z*1.52f,.054f,.052f,black,8);
                b.tube(rail-Z*.367f,rail+Y*.471f,.043f,.04f,metal,8,Trim);
                b.tube(rail+Y*.471f,rail+Y*.508f-X*(s*.895f),.042f,.042f,metal,8,Trim);
            }
            if(model==Delivery){
                V p={s*1.013f,1.639f,-.923f};
                b.panel(p,Z*(s*2.615f),Y*.552f,metal,Grill);
                b.panel(p+X*(s*.011f),Z*(s*2.149f),Y*.296f,serial%2?amber:cyan,Display,serial%2?45.f:35.f);
                for(int j=0;j<3;j++)b.panel({s*1.051f,.721f+j*.053f,-.563f},Z*3.02f,Y*.032f,j?metal:amber,Coat);
                b.tube({s*.49f,H-.023f,-.901f},{s*.49f,H-.023f,.39f},.099f,.099f,black,8);
                oval(b,{s*.713f,H-.139f,-2.45f},{.056f,.051f,.058f},red,Light,7,2.71f);
            }
            if(model==Roadster||model==Berlinetta){
                V root={.654f*s,waist(-L)+.012f,-L+.194f};
                if(serial%3==0){
                    b.tube(root,root+Y*.142f,.023f,.032f,black,6);
                    oval(b,root+Y*.151f-X*(.249f*s),{.473f,.031f,.126f},black,Paint,12);
                }
                for(int j=0;j<3;j++){
                    float z=axle()-.53f-j*.061f;
                    b.tube({s*breadth(z),.723f,z},{s*breadth(z)*.989f,.511f,z+.073f},.022f,.017f,black,4);
                }
            }
            if(model==Hatch||model==Crossover||model==Touring){
                V lip={s*.33f,H-.027f,shape.trail-.168f};
                oval(b,lip,{.41f,.046f,.167f},paint,Paint,12);
                b.panel(lip-Z*.167f,X*.339f,Y*.022f,red,Light,1.88f);
            }
        }
    }
    // Inset lamps and air intakes follow the same curvature as the end panels.
    void fascia(Batch& fx,bool braking,bool detailed){
        V led=serial%3==2?rgb(0xffdfaa):serial%3==1?rgb(0xc1dbff):rgb(0xe9f3ff),tail=rgb(0xff0c05);
        bool round=model==Hatch||model==Roadster||model==Mini;
        bool tall=utility;
        bool electric=model==Capsule||model==Fastback||model==Spyder;
        float low=waist(L)-.108f,high=waist(-L)-.181f;
        float brake=braking?5.2f:2.51f;
        auto ribbon=[&](float e,float x1,float x2,float y1,float y2,float h1,float h2,V tint,int mat,float intensity,float z){
            surface(b,7,2,false,tint,mat,[&](int i,int j){
                float t=i/6.f,x=x1+(x2-x1)*t;
                float h=h1+(h2-h1)*t;
                return V{x*breadth(L),y1+(y2-y1)*t+(j-.5f)*h,e*(L+z-cap(x))};
            },intensity);
        };
        for(float e:{-1.f,1.f}){
            float y=e>0?low:high;
            ribbon(e,-.526f,.526f,y,y,.076f,.076f,black*.31f,Trim,0,.035f);
            ribbon(e,-.94f,.94f,.307f,.307f,.108f,.078f,black*.26f,Grill,0,.04f);
            if(e<0||!sport){
                V plate={0,e<0?.49f:.438f,e*(L+.058f)};
                b.panel(plate,X*.483f,Y*.129f,black);
                b.panel(plate+Z*(.004f*e),X*(.446f*-e),Y*.099f,steel*.56f,Display,200.f+float(serial%999799));
            }
        }
        if(!round&&!tall)ribbon(-1,-.6f,.6f,high,high,.014f,.014f,tail,Light,.72f,.051f);
        if(model==Executive||model==Pickup||model==Delivery){
            ribbon(1,-.471f,.471f,low-.095f,low-.095f,.382f,.382f,black*.13f,Grill,0,.051f);
            for(int k=-6;k<=6;k++)ribbon(1,.069f*k,.069f*k+.012f,low-.09f,low-.09f,.336f,.336f,steel,Trim,0,.062f);
        }
        for(float s:{1.f,-1.f}){
            ribbon(1,s*.09f,s*.59f,.368f,low-.176f,.139f,.166f,black*.17f,Grill,0,.032f);
            ribbon(1,s*.733f,s*.892f,low-.225f,low-.196f,.179f,.196f,black*.16f,Grill,0,.031f);
            if(electric){
                for(float e:{-1.f,1.f}){
                    float h=e>0?low:high;
                    V hue=e>0?led:tail;
                    float a=model==Spyder?.33f:.07f;
                    ribbon(e,0,s*.939f,h,h+.045f,.108f,.154f,black,Trim,0,.047f);
                    ribbon(e,s*a,s*.89f,h+.009f,h+.064f,.016f,.031f,hue,Light,e>0?2.97f:brake,.064f);
                    for(int i=0;i<6;i++){
                        float x=.56f+i*.053f;
                        ribbon(e,s*x,s*(x+.024f),h-.024f,h-.004f,.033f,.041f,hue,Light,e>0?3.1f:brake,.067f);
                    }
                }
            }else if(round){
                for(float e:{1.f,-1.f}){
                    float x=s*(model==Roadster?.751f:.683f);
                    V p={x*breadth(L),e>0?low:high,e*(L-cap(x)+.041f)};
                    V axis=unit(X-Z*(e*s*.41f));
                    float r=model==Roadster?.084f:.107f;
                    loft(b,black,Trim,16,{{p,r+.022f,r+.022f},{p+Z*(e*.035f),r,r}},axis,Y);
                    loft(b,e>0?led:tail,Light,16,{{p+Z*(e*.035f),r,r},{p+Z*(e*.036f),r*.69f,r*.69f}},axis,Y,e>0?4.f:brake);
                    oval(b,p+Z*(e*.034f),{r*.666f,r*.666f,.021f},e>0?led:tail,Light,10,e>0?7.f:.82f);
                }
            }else if(tall){
                ribbon(1,s*.526f,s*.925f,low,low,.194f,.161f,black,Trim,0,.042f);
                ribbon(1,s*.548f,s*.909f,low+.069f,low+.068f,.026f,.025f,led,Light,3.f,.056f);
                ribbon(1,s*.831f,s*.877f,low-.059f,low-.069f,.213f,.211f,led,Light,3.3f,.052f);
                ribbon(-1,s*.693f,s*.941f,high-.082f,high-.067f,.453f,.387f,black,Trim,0,.049f);
                for(int i=0;i<3;i++)ribbon(-1,s*.741f,s*.908f,high-i*.105f,high-i*.105f+.024f,.054f,.05f,tail,Light,brake,.061f);
                ribbon(-1,s*.699f,s*.741f,high-.096f,high-.093f,.357f,.386f,tail,Light,brake,.067f);
            }else{
                ribbon(1,s*.415f,s*.955f,low,low+.061f,.136f,.082f,black*.29f,Trim,0,.042f);
                ribbon(1,s*.455f,s*.936f,low+.042f,low+.082f,.017f,.012f,led,Light,4,.055f);
                ribbon(-1,s*.429f,s*.982f,high,high+.069f,.159f,.126f,black*.26f,Trim,0,.039f);
                ribbon(-1,s*.475f,s*.952f,high+.039f,high+.101f,.026f,.021f,tail,Light,brake,.052f);
                ribbon(-1,s*.573f,s*.934f,high-.039f,high+.011f,.018f,.03f,tail,Light,brake*.74f,.052f);
            }
            if(detailed){
                if(!round)for(int i=0;i<(sport?3:2);i++){
                    float x=s*(.583f+i*.111f);
                    V lamp={x*breadth(L),low+.007f*i,L+.046f-cap(x)};
                    oval(b,lamp,{.04f,.023f,.014f},led,Light,8,13.f);
                }
                if(!round&&!tall&&!electric)for(int i=0;i<5;i++){
                    float x=s*(.692f+i*.054f);
                    ribbon(-1,x,x+.023f*s,high+.015f+i*.007f,high+.026f+i*.007f,.041f,.042f,tail,Light,brake,.061f);
                }
                ribbon(1,s*.871f,s*.901f,low-.043f,low-.125f,.012f,.017f,amber,Light,2.f,.052f);
                ribbon(-1,s*.614f,s*.809f,.344f,.358f,.027f,.02f,red*.58f,Coat,0,.058f);
                if(sport)oval(b,{s*.692f,.268f,-L+.011f},{.126f,.048f,.057f},metal,Trim);
            }
            fx.panel({s*.612f,low+.024f,L+.07f},X*1.21f+Z*(.45f*s),Y*.87f,led,Halo,1.68f);
            fx.panel({s*.725f,high+.044f,-L-.061f},X*1.36f,Y*.881f,tail,Halo,braking?.98f:.57f);
            
        }
    }
};
