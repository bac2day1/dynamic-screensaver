struct SidewalkVehicle{
    PlazaPath path;
    float direction,progress,speed,lane,target,lateral;
    V facing;
    V point(float d,float offset) const{return path.point(d,offset,direction);}
    V position() const{return point(progress,lane);}
    V advance(float dt,float speedNow,float targetLane,float sideSpeed){
        float sideways=clamp(3.6f*(targetLane-lane),-sideSpeed,sideSpeed);
        lateral+=clamp(sideways-lateral,-4.4f*dt,4.4f*dt);
        float nextLane=lane+lateral*dt;
        // The outside of a curve covers more pavement per unit of progress.
        V start=position(),base=point(progress,nextLane);
        float stretch=lengthXZ(point(progress+direction*.1f,nextLane)-base)*10;
        float step=direction*speedNow*dt/max(.65f,stretch);
        V end=point(progress+step,nextLane);
        float maxStep=dt*sqrtf(speedNow*speedNow+sideSpeed*sideSpeed);
        float fraction=min(1.f,maxStep/max(.0001f,lengthXZ(end-start)));
        progress+=step*fraction;
        lane+=(nextLane-lane)*fraction;
        return fraction<1?position():end;
    }
};
static SidewalkVehicle riders[20];

// Limit entry speed to what can comfortably brake before a conflict,
// including time to react. Test the full curved approach, not just its end.
float stoppingSpeed(float space,float brake){
    float reserve=.48f*brake;
    return sqrtf(reserve*reserve+2*brake*max(0.f,space))-reserve;
}
struct LaneChoice{float offset,speed,score;};
LaneChoice chooseLine(const SidewalkVehicle& rider,bool board,float cruise,const vector<RoadUser>& nearby){
    const auto& path=rider.path;
    float d=rider.progress,dir=rider.direction;
    V start=rider.position();
    float brake=board?2.86f:1.74f;
    // At the station there is only space for one file each way. Follow
    // the leader on the bend; a follower behind us must not stop our exit.
    if(path.stationApproach(abs(start.x))>.9f){
        float limit=min(cruise,1.92f);
        for(const auto& other:nearby){
            float ahead=path.side*dir*(other.p.x-start.x);
            if(ahead<=0||ahead>3.5f)continue;
            V lane=rider.point(d+dir*ahead,dir);
            if(abs(other.p.z-lane.z)>.62f)continue;
            float gap=lengthXZ(other.p-start)-.8f;
            float lead=max(0.f,other.velocity.x*path.side*dir);
            limit=min(limit,max(0.f,lead+1.4f*gap));
        }
        return {dir,limit,0};
    }
    float baseline=d>0?path.curb():9.58f;
    float roadLane=6.95f-baseline;
    V road=path.point(d,roadLane);
    // Merge on the long straight before a pinch point and stay on the
    // shoulder past the planters. Leave enough space to settle before a turn.
    float exit=path.edge<0&&d>0?18.f:14.f;
    float remaining=dir*d>0?67-abs(d):abs(d)-exit;
    bool onRoad=min(abs(start.x),abs(start.z))<7.95f;
    bool returning=board&&!clearSidewalk(start,.36f);
    V roadHeading=d>0?X*(path.side*dir):Z*(-path.edge*dir);
    bool openRoad=board&&abs(d)>9&&abs(d)<67&&remaining>(onRoad?6.f:19.f)&&clearRoad(road,roadHeading);
    // Don't initiate a curb hop beside a tree or pier.
    if(!onRoad&&lengthXZ(start-path.point(d,roadLane))>4.03f)openRoad=false;
    float occupied=0;
    float neck=path.twoWay(abs(start.x),abs(start.z));
    float apron=path.edge<0?clearance(d,13.1f,1.95f):0.f;
    float preferred=dir*(.99f-.53f*apron);
    if(board)for(const auto& other:nearby){
        V gap=other.p-start;
        if(dotXZ(gap,gap)<49.f)occupied+=1.f;
    }
    LaneChoice best={rider.lane,0,-100};
    for(float lane:{0.f,.54f,-.62f,1.16f,-1.19f,1.74f,-1.84f,8.14f-baseline,2.26f,roadLane}){
        bool merge=lane==roadLane;
        if(merge&&!openRoad)continue;
        if(merge&&!onRoad&&neck>.1f)continue;
        if(!merge&&lane+baseline<8.06f)continue;
        float change=abs(lane-rider.lane);
        float duration=max(.48f,change/(board?1.46f:.92f));
        float limit=merge&&onRoad?min(8.6f,stoppingSpeed(remaining-5,brake)):cruise;
        if(board&&!onRoad)limit=min(limit,2.79f+ease((abs(d)-6)/10)*(cruise-2.79f));
        if(board&&change>1.04f&&!onRoad)limit=min(limit,3.46f);
        if(board&&!merge){
            limit=min(limit,5.5f-3.47f*ease((occupied-3)/10));
            limit=min(limit,cruise-(cruise-1.92f)*neck);
        }
        float probe=max(limit,rider.speed);
        float horizon=clamp(1.1f+probe/brake,2.f,4.3f);
        float travel=0,turn=0,clearTime=horizon;
        V prev=start,prior=rider.facing;
        SidewalkVehicle forecast=rider;
        float accel=board?1.81f:1.24f;
        constexpr int samples=16;
        float dt=horizon/samples;
        for(int j=1;j<=samples;j++){
            float at=dt*j;
            float speed=min(probe,rider.speed+(at-.5f*dt)*accel);
            V p=forecast.advance(dt,speed,lane,board?1.98f:1.19f);
            bool merging=merge||(board&&(onRoad||returning)&&at<=duration+.42f);
            float curb=min(abs(p.x),abs(p.z));
            bool blocked=!clearSidewalk(p,.36f)&&!(merging&&curb>=6.89f&&curb<8.04f);
            if(merge&&abs(forecast.progress-d)>remaining)break;
            V step=p-prev;
            V tangent=unit(step);
            turn+=1-clamp(dotXZ(tangent,prior),-1.f,1.f);
            if(!blocked)for(auto& other:nearby){
                V startOther=other.p+other.velocity*((j-1)*dt);
                V separation=startOther-prev;
                if(dotXZ(separation,separation)>25.f)continue;
                float margin=board?.68f+.12f*clamp(speed-1.4f,0.f,4.f):.69f;
                if(!openMerge(prev,p,{startOther,other.velocity},margin,dt)){
                    blocked=true;break;
                }
            }
            if(blocked){
                clearTime=at-dt;
                limit=min(limit,stoppingSpeed(travel-.27f,brake));
                break;
            }
            travel+=speed*dt;
            prev=p;prior=tangent;
        }
        if(board&&clearTime<1.85f)limit=min(limit,max(1.15f,rider.speed));
        if(board&&merge&&!onRoad&&clearTime<duration+.35f)continue;
        if(clearTime<.32f&&change>.14f){
            // If boxed in, check a short lateral escape before committing
            // to forward movement. Never swing across a passing walker.
            V escape=rider.point(d,lane);
            bool clear=clearSidewalk(escape,.36f);
            for(auto& other:nearby)if(!openMerge(start,escape,other,.78f,duration)){clear=false;break;}
            if(!clear)continue;
        }
        float score=limit+.28f*clearTime-.19f*change-.12f*abs(lane)-.43f*turn;
        if(!merge)score-=(.07f+neck)*abs(lane-preferred);
        if(merge&&clearTime>2.35f)score+=2.26f;
        if(lane==rider.target&&limit>.1f)score+=.39f;
        if(score>best.score)best={lane,limit,score};
    }
    // When a queue blocks every forward arc, move laterally first if
    // there is a clear path into a parallel gap.
    if(best.speed<.18f&&rider.speed<.35f){
        float room=0;
        for(float lane:{-.62f,.54f,-1.19f,1.16f,1.74f,2.26f,8.14f-baseline,0.f}){
            float change=abs(lane-rider.lane);
            if(change<.31f)continue;
            V target=rider.point(d,lane),ahead=rider.point(d+dir*.96f,lane);
            if(!clearSidewalk(target,.36f)||!clearSidewalk(ahead,.36f))continue;
            float score=1.3f-.19f*change-.18f*abs(lane-preferred);
            if(lengthXZ(target-start)<.37f)continue;
            for(auto& other:nearby){
                if(!openMerge(start,target,other,.68f,change)||!openMerge(target,ahead,other,.68f,1.2f)){
                    score=0;break;
                }
            }
            if(score>room){room=score;best.offset=lane;}
        }
    }
    return best;
}
void sidewalkTraffic(Batch& b,Batch& fx,float t,bool boards){
    static float previous=-1;
    float dt=t-previous;
    bool reset=cityDay.rebuildCrowd||previous<0||dt<=0||dt>1;
    if(boards){
        boarders.clear();
        if(reset){
            waitingObstacles.clear();
            for(int i=0;i<20;i++){
                bool board=i>=16;
                int lane=board?i-16:i/4;
                int side=lane<2?-1:1,edge=lane%2?1:-1;
                float dir=float(side*edge)*(board?-1.f:1.f);
                float offset=60*(i%4)+60*random01(eventSeed+lane+91)+(board?30.f:0.f);
                float d=dir*(fmodf(t*1.66f+offset,240.f)-120);
                PlazaPath path{side,edge};
                riders[i]={path,dir,d,1.42f,0,0,0,unit(path.point(d+dir*.2f)-path.point(d))};
            }
        }
    }else{
        previous=t;
        waitingObstacles.clear();
        crossDeliveries(b,fx,t,dt,reset);
    }
    static vector<RoadUser> nearby;
    for(int i=boards?16:0;i<(boards?20:16);i++){
        auto& rider=riders[i];
        unsigned key=bits(eventSeed+711+i*191);
        float cruise=boards?4.59f+.91f*random01(key+49):1.57f+.17f*random01(key+31);
        V p=rider.position();
        nearby.clear();
        float range=boards?41.f:11.f;
        auto include=[&](V q,V velocity){
            if(dotXZ(q-p,q-p)<range*range)nearby.push_back({q,velocity});
        };
        for(auto& a:tracks)include(a.p,a.velocity);
        if(boards&&reset)for(auto& a:pedestrians)include(a.p,a.f*(a.pace*a.walk));
        for(auto& a:footTraffic)include(a.p,a.velocity);
        for(auto& other:riders)if(&other!=&rider)include(other.position(),other.facing*other.speed);
        if(!boards)for(auto& board:boarders){
            V d=board.p-p;
            if(dotXZ(d,d)>36.f||dotXZ(d,board.velocity)>0)continue;
            V along=unit(board.velocity);
            float side=abs(d.x*along.z-d.z*along.x);
            if(side<.92f)include(board.p+along*min(1.1f,lengthXZ(d)*.4f),{});
        }
        LaneChoice choice=chooseLine(rider,boards,cruise,nearby);
        rider.target=choice.offset;
        V velocity=rider.facing*rider.speed;
        if(!reset){
            float brake=boards?2.86f:1.74f;
            float accel=boards?1.81f:1.24f;
            // Match a leader's pace while the passing line is opening.
            // Only the closing speed needs to be shed before the gap runs out.
            if(boards){
                V along=unit(rider.point(rider.progress+rider.direction*1.6f,rider.lane)-p);
                for(const auto& a:nearby){
                    V gap=a.p-p;
                    float ahead=dotXZ(gap,along),lead=dotXZ(a.velocity,along);
                    if(ahead<=0||ahead>4.5f||lead<.14f)continue;
                    float side=abs(gap.x*along.z-gap.z*along.x);
                    if(side<.75f)choice.speed=min(choice.speed,lead+stoppingSpeed(ahead-.94f,brake));
                }
            }
            rider.speed+=clamp(choice.speed-rider.speed,-brake*dt,accel*dt);
            float oldLane=rider.lane,oldD=rider.progress;
            V q=rider.advance(dt,rider.speed,choice.offset,boards?1.98f:1.19f);
            if(!clearSidewalk(q,.32f)&&min(abs(q.x),abs(q.z))>=8.04f&&clearSidewalk(p,.32f)){
                rider.lane=oldLane;
                rider.lateral=0;
                q=rider.position();
                if(!clearSidewalk(q,.32f)){
                    rider.progress=oldD;
                    rider.speed=0;
                    q=p;
                }
            }
            float fraction=1;
            for(auto& a:nearby){
                V gap=a.p-p;
                float dist=lengthXZ(gap);
                if(dist>2.3f||dist<.001f||openMerge(p,q,a,.68f,dt))continue;
                float closing=dotXZ(q-p,gap)/dist;
                if(closing<=0)continue;
                float safe=dist-.65f+dotXZ(a.velocity,gap)/dist*dt;
                fraction=min(fraction,max(0.f,safe)/closing);
            }
            if(fraction<1){
                rider.progress=oldD+(rider.progress-oldD)*fraction;
                rider.lane=oldLane+(rider.lane-oldLane)*fraction;
                rider.lateral*=fraction;
                rider.speed*=fraction;
                q=rider.position();
            }
            velocity=(q-p)*(1/dt);
            if(lengthXZ(velocity)>.14f){
                float yaw=atan2f(rider.facing.x,rider.facing.z);
                float change=remainderf(atan2f(velocity.x,velocity.z)-yaw,TAU);
                yaw+=clamp(change*(1-expf(-dt*7)),-2.26f*dt,2.26f*dt);
                rider.facing={sinf(yaw),0,cosf(yaw)};
            }
            p=q;
            if(abs(rider.progress)>120){
                rider.progress-=240*rider.direction;
                rider.lateral=rider.lane=rider.target=0;
                rider.facing=unit(rider.path.point(rider.progress+rider.direction)-rider.position());
                continue;
            }
        }
        if(boards){
            // A slow rider still needs an opening. Reserve the upcoming line
            // so walkers can move aside before the board starts accelerating.
            V ahead=unit(rider.point(rider.progress+1.8f*rider.direction,rider.target)-p);
            boarders.push_back({p,rider.speed<1.42f?ahead*1.42f:velocity});
            if(!inWalkView(p))continue;
            float hop=ease((7.95f-min(abs(p.x),abs(p.z)))/.82f);
            p.y=.76f*hop*(1-hop);
            hoverRide(b,fx,p,rider.facing,key,t,velocity,false);
        }else{
            if(!inWalkView(p))continue;
            if(rider.speed<.15f)waitingObstacles.push_back(p);
            courier(b,fx,p,rider.facing,key,rider.progress*rider.direction,velocity);
        }
    }
    if(!boards)footTraffic.clear();
}
