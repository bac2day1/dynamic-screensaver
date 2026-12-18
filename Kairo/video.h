// Convert the final image on the GPU. NV12 transfers 1.5 bytes per pixel
// instead of 4, with one row of interleaved UV for every two rows of Y.
struct VideoPipe {
    static constexpr GLenum pack=0x88EB,streamRead=0x88E1,readOnly=0x88B8;
    Target frame;
    GLuint convert=0,buffers[2]{};
    DWORD bytes=0;
    bool primed=false;
    float wideSpan=1,wideX=0,wideY=0,zoom=0;
    bool street=false;

    void init(const Renderer& renderer){
        wideSpan=renderer.span;
        wideX=renderer.offsetX;
        wideY=renderer.offsetY;
        // Reuse the transient output slot, not the persistent color grade.
        frame.init(14,renderer.output.w/4,renderer.output.h*3/2,false,false,GL_RGBA8);
        bytes=DWORD(frame.w*frame.h*4);
        convert=program(R"GLSL(
            out vec4 pixel;
            const vec3 weights=vec3(.2126,.7152,.0722);
            float y(ivec2 p){
                return (16.+219.*dot(texelFetch(motionImage,p,0).rgb,weights))/255.;
            }
            vec2 chroma(vec2 uv){
                vec3 rgb=textureLod(motionImage,uv,0.).rgb;
                vec2 difference=rgb.br-dot(rgb,weights);
                return (128.+224.*difference/vec2(1.8556,1.5748))/255.;
            }
            void main(){
                ivec2 size=textureSize(motionImage,0);
                int row=int(gl_FragCoord.y),x=4*int(gl_FragCoord.x);
                if(row<size.y){
                    ivec2 p=ivec2(x,size.y-1-row);
                    pixel=vec4(y(p),y(p+ivec2(1,0)),y(p+ivec2(2,0)),y(p+ivec2(3,0)));
                }else{
                    // Linear sampling at the center averages each 2x2 block.
                    vec2 p=vec2(x+1,size.y-1-2*(row-size.y));
                    pixel=vec4(chroma(p/size),chroma((p+vec2(2,0))/size));
                }
            }
        )GLSL");
        GenBuffers(2,buffers);
        for(GLuint id:buffers){
            BindBuffer(pack,id);
            BufferData(pack,bytes,nullptr,streamRead);
        }
        BindBuffer(pack,0);
    }
    string pending;
    void controls(Renderer& renderer,float dt,double localSeconds,float motionTime){
        HANDLE input=GetStdHandle(STD_INPUT_HANDLE);
        if(GetFileType(input)==FILE_TYPE_PIPE){
            DWORD available=0;
            if(!PeekNamedPipe(input,nullptr,0,nullptr,&available,nullptr))
                throw runtime_error("Host control disconnected.");
            if(available){
                char commands[64];
                DWORD read=0;
                if(!ReadFile(input,commands,min(available,DWORD(sizeof(commands))),&read,nullptr)||!read)
                    throw runtime_error("Cannot read host control.");
                pending.append(commands,read);
                // Pipe reads can split or combine messages. Camera commands
                // are single bytes; a day command ends at the newline.
                while(!pending.empty()){
                    if(pending[0]=='S'||pending[0]=='P'){
                        street=pending[0]=='S';
                        pending.erase(0,1);
                        continue;
                    }
                    if(pending[0]!='D')throw runtime_error("Unknown host control.");
                    size_t end=pending.find('\n');
                    if(end==string::npos&&pending.size()<=9)break;
                    if(end<2||end>9||pending.find_first_not_of("0123456789",1)!=end)
                        throw runtime_error("Invalid day duration.");
                    int duration=stoi(pending.substr(1,end-1));
                    if(duration<60000||duration>86400000)throw runtime_error("Day duration outside supported range.");
                    cityDay.align(duration,localSeconds,motionTime);
                    renderer.sampleIndex=0;
                    pending.erase(0,end+1);
                }
            }
        }
        float next=clamp(zoom+(street?1.f:-1.f)*min(dt,.1f)/1.25f,0.f,1.f);
        if(next==zoom)return;
        zoom=next;
        // Keep the same street point centered throughout the lens change.
        // The wide visibility bounds keep off-camera pedestrians moving.
        float u=ease(zoom);
        renderer.span=wideSpan/(1+(wideSpan-1)*u);
        renderer.offsetX=wideX*(1-u);
        renderer.offsetY=wideY*(1-u);
        renderer.sampleIndex=0;
    }
    void send(Renderer& renderer){
        renderer.target(frame);
        renderer.output.bind();
        UseProgram(convert);
        glDrawArrays(GL_TRIANGLES,0,3);
        BindBuffer(pack,buffers[0]);
        glReadBuffer(COLOR0);
        glReadPixels(0,0,frame.w,frame.h,GL_RGBA,GL_UNSIGNED_BYTE,nullptr);
        glFlush();
        if(glGetError()!=GL_NO_ERROR)throw runtime_error("Video readback failed.");
        // Hand off the previous frame while this frame is still in flight.
        if(primed){
            BindBuffer(pack,buffers[1]);
            const void* pixels=MapBuffer(pack,readOnly);
            if(!pixels)throw runtime_error("Cannot read video frame.");
            DWORD sent=0;
            BOOL ok=WriteFile(GetStdHandle(STD_OUTPUT_HANDLE),pixels,bytes,&sent,nullptr);
            if(!UnmapBuffer(pack))throw runtime_error("Video frame lost.");
            if(!ok||sent!=bytes)throw runtime_error("Video encoder disconnected.");
        }
        BindBuffer(pack,0);
        swap(buffers[0],buffers[1]);
        primed=true;
    }
};
