enum { Face=20, Hair, Cloth, Trim, AutoGlass, Spray, Shell, Upholstery, Console };
// Rows of a continuous surface share both vertices and normals. Open grids are
// used for sheet metal and glazing. Closed contours wrap around limbs and tyres.
template<class Shape>
void surface(Batch& b,int cols,int rows,bool wrap,V tint,int mat,Shape sample,float id=0){
    b.grid(cols,rows,wrap);
    unsigned start=unsigned(b.a.size());
    for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
        V p=sample(i,j);
        b.a.push_back({b.world(p),{},tint,p.x,p.y,float(mat),id});
    }
    Vertex* v=b.a.data()+start;
    for(int j=0;j<rows;j++)for(int i=0;i<cols;i++){
        int k=j*cols+i;
        V u=v[k+(i+1<cols?1:wrap?1-cols:0)].p-v[k-(i>0?1:wrap?1-cols:0)].p;
        V d=v[k+(j+1<rows?cols:0)].p-v[k-(j>0?cols:0)].p;
        v[k].n=unit(cross(d,u));
    }
}
struct Circle{
    V p[33][32]{};
    Circle(){
        for(int n=3;n<=32;n++)for(int i=0;i<n;i++){
            float t=TAU*i/n;p[n][i]={sinf(t),0,cosf(t)};
        }
    }
};
const Circle circle;
struct Ring{V p;float x,z;};
void loft(Batch& b,V tint,int mat,int count,initializer_list<Ring> rings,V x=X,V z=Z,float power=0){
    surface(b,count,int(rings.size()),true,tint,mat,[&](int i,int j){
        const Ring& r=rings.begin()[j];
        V d=circle.p[count][i];
        return r.p+x*(r.x*d.x)+z*(r.z*d.z);
    },power);
}
void oval(Batch& b,V p,V r,V tint,int mat=Coat,int steps=8,float power=0){
    loft(b,tint,mat,steps,{{p-Y*r.y,.001f,.001f},{p-Y*(r.y*.69f),.73f*r.x,.73f*r.z},
        {p,r.x,r.z},{p+Y*(.69f*r.y),.73f*r.x,.73f*r.z},{p+Y*r.y,.001f,.001f}},X,Z,power);
}
