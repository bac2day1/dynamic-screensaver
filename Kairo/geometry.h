constexpr float PI=3.14159265f, TAU=6.2831853f;
static unsigned eventSeed=0;
static unsigned bits(unsigned n){
    n^=n>>16; n*=0x7feb352d; n^=n>>15; n*=0x846ca68b; return n^(n>>16);
}
float random01(unsigned id){return float(bits(id)>>8)*(1.f/16777216);}
static unsigned sequence=39423;
float rnd(){return random01(sequence++);}
float between(float a,float b){return a+(b-a)*rnd();}
float ease(float u){
    u=clamp(u,0.f,1.f);
    return u*u*(3-2*u);
}
struct V{
    float x,y,z;
    V operator+(V b) const{return {x+b.x,y+b.y,z+b.z};}
    V operator-(V b) const{return {x-b.x,y-b.y,z-b.z};}
    V operator*(float s) const{return {x*s,y*s,z*s};}
};
V rgb(unsigned c){return V{float(c>>16),float((c>>8)&255),float(c&255)}*(1.f/255);}
V cross(V a,V b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
V unit(V v){return v*(1/sqrtf(1e-12f+v.x*v.x+v.y*v.y+v.z*v.z));}
constexpr V X={1,0,0},Y={0,1,0},Z={0,0,1};
const V black=rgb(0x0c1119),metal=rgb(0x364355),steel=rgb(0x748291),white=rgb(0xf6f8ff),
    cyan=rgb(0x14e5ff),red=rgb(0xff0819),amber=rgb(0xff8023),pink=rgb(0xff1767),mint=rgb(0x19ffce);
enum Material{Solid,Facade,Light,Display,Asphalt,Glass,Window,Bulb,Shade,Halo,Steam,Paint,Coat,Grill,TrainGlass,Signal,Strip=35,Foliage,GuardRail,Airship,Vapour,MetroMap,GateLight,PublicLamp,PublicStrip,Raindrop,ClockDial};
struct Vertex{ V p,n,color; float u,v,kind,id; float vx=0,vz=0; };
struct Batch{
    vector<Vertex> a;
    GLuint buffer=0,elements=0;
    vector<unsigned> indices;
    unsigned indexed=0;
    // Preserve the drawing order of ordinary triangles interleaved with shared-vertex surfaces.
    void includeTriangles(){
        while(indexed<a.size())indices.push_back(indexed++);
    }
    void grid(int columns,int rows,bool closed){
        includeTriangles();
        int spans=columns-(closed?0:1);
        size_t first=indices.size();
        indices.resize(first+6*spans*(rows-1));
        unsigned* dst=indices.data()+first;
        for(int j=1;j<rows;j++)for(int i=0;i<spans;i++){
            unsigned l=indexed+(j-1)*columns+i,r=i==columns-1?l-columns+1:l+1;
            *dst++=l; *dst++=r; *dst++=r+columns;
            *dst++=l; *dst++=r+columns; *dst++=l+columns;
        }
        indexed+=rows*columns;
    }
    int count=0;
    V origin{},right=X,forward=Z;
    float scale=1;
    void frame(V pos={},V f=Z){origin=pos;forward=f;right={f.z,0,-f.x};}
    V dir(V p) const{return right*p.x+Y*p.y+forward*p.z;}
    V world(V p) const{return origin+dir(p)*scale;}
    void quad(V p,V q,V r,V s,V c,int m=0,float id=0,float u=0,float end=1){
        V n=dir(unit(cross(q-p,s-p)));
        Vertex v[]={{world(p),n,c,u,0,float(m),id},{world(q),n,c,end,0,float(m),id},
                    {world(r),n,c,end,1,float(m),id},{world(s),n,c,u,1,float(m),id}};
        for(int i:{0,1,2,0,2,3}) a.push_back(v[i]);
    }
    void panel(V p,V x,V y,V c,int m=0,float id=0){
        V o=p-(x+y)*.5f;
        quad(o,o+x,o+x+y,o+y,c,m,id);
    }
    void box(V p,V d,V c,int m=0,float id=0){
        V x=X*d.x,y=Y*d.y,z=Z*d.z;
        panel(p-z*.5f,x,y,c,m,id);panel(p+z*.5f,x,y,c,m,id);
        panel(p-x*.5f,z,y,c,m,id);panel(p+x*.5f,z,y,c,m,id);
        panel(p+y*.5f,x,z,c,m,id);panel(p-y*.5f,x,z,c,m,id);
    }
    void tube(V p,V q,float a0,float a1,V c,int sides=6,int m=0,float id=0,bool cap=true){
        V l=unit(q-p),x=unit(cross(l,fabsf(l.y)>.96f?Z:Y)),z=cross(x,l);
        V u=x;
        float slope=(a0-a1)/max(.001f,sqrtf((q.x-p.x)*(q.x-p.x)+(q.y-p.y)*(q.y-p.y)+(q.z-p.z)*(q.z-p.z)));
        for(int i=1;i<=sides;i++){
            float b=TAU*i/sides;
            V v=x*cosf(b)+z*sinf(b);
            quad(p+u*a0,p+v*a0,q+v*a1,q+u*a1,c,m,id);
            if(m==Coat){
                V nu=dir(unit(u+l*slope)),nv=dir(unit(v+l*slope));
                for(int k=0;k<6;k++)a[a.size()-6+k].n=(k==1||k==2||k==4)?nv:nu;
            }
            if(cap) quad(q+u*a1,q+v*a1,q,q,c,m,id);
            u=v;
        }
    }
    void motion(size_t start,V velocity){
        for(size_t i=start;i<a.size();i++){a[i].vx=velocity.x;a[i].vz=velocity.z;}
    }
    void upload(bool immutable=false){
        if(!buffer) GenBuffers(1,&buffer);
        BindBuffer(0x8892,buffer);count=int(a.size());
        BufferData(0x8892,a.size()*sizeof(Vertex),a.data(),immutable?0x88E4:0x88E0);
        if(indexed||elements){
            includeTriangles();
            if(!elements)GenBuffers(1,&elements);
            BindBuffer(0x8893,elements);
            count=int(indices.size());
            BufferData(0x8893,count*sizeof(unsigned),indices.data(),0x88E0);
            indices.clear();indexed=0;
        }
        a.clear();
        if(immutable) a.shrink_to_fit();
    }
    void draw(){
        if(!count)return;
        BindBuffer(0x8892,buffer);
        for(int i=0;i<4;i++){
            EnableVertexAttribArray(i);
            VertexAttribPointer(i,i==3?4:3,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(i*3*sizeof(float)));
        }
        EnableVertexAttribArray(4);
        VertexAttribPointer(4,2,GL_FLOAT,GL_FALSE,sizeof(Vertex),reinterpret_cast<void*>(13*sizeof(float)));
        if(elements){
            BindBuffer(0x8893,elements);
            glDrawElements(GL_TRIANGLES,count,GL_UNSIGNED_INT,nullptr);
        }else glDrawArrays(GL_TRIANGLES,0,count);
    }
};
