#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <gl/GL.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <execution>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;
using Clock = chrono::steady_clock;

extern "C" __declspec(dllexport) DWORD NvOptimusEnablement = 1;
extern "C" __declspec(dllexport) DWORD AmdPowerXpressRequestHighPerformance = 1;

#define GL_API(X) \
 X(GLuint,CreateShader,GLenum) X(void,ShaderSource,GLuint,int,const char**,const int*) \
 X(void,CompileShader,GLuint) X(void,GetShaderiv,GLuint,GLenum,int*) \
 X(void,GetShaderInfoLog,GLuint,int,int*,char*) X(GLuint,CreateProgram,void) \
 X(void,AttachShader,GLuint,GLuint) X(void,LinkProgram,GLuint) \
 X(void,GetProgramiv,GLuint,GLenum,int*) X(void,GetProgramInfoLog,GLuint,int,int*,char*) \
 X(void,UseProgram,GLuint) X(void,DeleteShader,GLuint) X(void,Uniform1f,int,float) \
 X(void,Uniform2f,int,float,float) X(void,Uniform1i,int,int) X(void,Uniform4fv,int,int,const float*) \
 X(void,ActiveTexture,GLenum) X(void,GenFramebuffers,int,GLuint*) \
 X(void,BindFramebuffer,GLenum,GLuint) X(void,FramebufferTexture2D,GLenum,GLenum,GLenum,GLuint,int) \
 X(GLenum,CheckFramebufferStatus,GLenum) X(void,DrawBuffers,int,const GLenum*) \
 X(void,GenerateMipmap,GLenum) X(void,GenBuffers,int,GLuint*) \
 X(void,BindBuffer,GLenum,GLuint) X(void,BufferData,GLenum,ptrdiff_t,const void*,GLenum) \
 X(void*,MapBuffer,GLenum,GLenum) X(GLboolean,UnmapBuffer,GLenum) \
 X(void,EnableVertexAttribArray,GLuint) X(void,VertexAttribPointer,GLuint,int,GLenum,GLboolean,int,const void*)
#define DECLARE(T,N,...) static T (APIENTRY *N)(__VA_ARGS__);
GL_API(DECLARE)
constexpr GLenum FB=0x8D40, COLOR0=0x8CE0, TEX=GL_TEXTURE_2D, HALF4=0x881A, CLAMP_EDGE=0x812F;
static void initGL(HDC dc,bool capture){
    PIXELFORMATDESCRIPTOR pf{};
    pf.nSize=sizeof(pf); pf.nVersion=1; pf.dwFlags=PFD_DRAW_TO_WINDOW|PFD_SUPPORT_OPENGL|PFD_DOUBLEBUFFER;
    pf.iPixelType=PFD_TYPE_RGBA; pf.cColorBits=32;
    if(!SetPixelFormat(dc,ChoosePixelFormat(dc,&pf),&pf)) throw runtime_error("OpenGL pixel format unavailable.");
    HGLRC context=wglCreateContext(dc);
    if(!context || !wglMakeCurrent(dc,context))
        throw runtime_error("Unable to create an OpenGL context.");
    if(capture) fprintf(stderr,"%s | %s\n",glGetString(GL_RENDERER),glGetString(GL_VERSION));
    #define LOAD(T,N,...) N=reinterpret_cast<decltype(N)>(wglGetProcAddress("gl"#N)); if(!N) throw runtime_error("OpenGL 4.3 is required. Missing gl"#N);
    GL_API(LOAD)
    auto vsync=reinterpret_cast<BOOL(WINAPI*)(int)>(wglGetProcAddress("wglSwapIntervalEXT"));
    if(vsync) vsync(capture?0:1);
}
static GLuint shader(GLenum stage,const string& code){
    GLuint s=CreateShader(stage);
    const char* p=code.c_str();
    ShaderSource(s,1,&p,nullptr); CompileShader(s);
    int ok=0; GetShaderiv(s,0x8B81,&ok);
    if(!ok){
        char msg[4096]{}; GetShaderInfoLog(s,sizeof(msg),nullptr,msg); throw runtime_error(msg);
    }
    return s;
}
#include "geometry.h"
#include "lettering.h"
#include "surfaces.h"
#include "district.h"
#include "motion.h"
#include "metro.h"
const char* common =
#include "common.glsl.h"
;
static GLuint program(const string& source,bool mesh=false){
    GLuint v=shader(0x8B31,mesh?string(common)+
#include "mesh.glsl.h"
    :R"(#version 430
        out vec2 uv;
        void main(){
            uv=vec2((gl_VertexID<<1)&2,gl_VertexID&2);
            gl_Position=vec4(2.*uv-1.,0,1);
        })");
    GLuint f=shader(0x8B30,string(common)+source);
    GLuint p=CreateProgram();
    AttachShader(p,v); AttachShader(p,f); LinkProgram(p);
    DeleteShader(v); DeleteShader(f);
    int ok=0; GetProgramiv(p,0x8B82,&ok);
    if(!ok){
        char msg[4096]{}; GetProgramInfoLog(p,sizeof(msg),nullptr,msg); throw runtime_error(msg);
    }
    return p;
}
struct Target {
    int w=0,h=0;
    GLuint texture=0,unit=0;
    void bind() const { ActiveTexture(0x84C0+unit); glBindTexture(TEX,texture); }
    void mipmaps() const { bind(); GenerateMipmap(TEX); }
    void init(int slot,int width,int height,bool repeat=false,bool mip=false,int format=HALF4,const void* data=nullptr){
        unit=slot; w=width; h=height;
        glGenTextures(1,&texture); bind();
        if(format==0x81A6||format==0x81A7) glTexImage2D(TEX,0,format,w,h,0,GL_DEPTH_COMPONENT,GL_UNSIGNED_INT,nullptr);
        else glTexImage2D(TEX,0,format,w,h,0,GL_RGBA,GL_UNSIGNED_BYTE,data);
        glTexParameteri(TEX,GL_TEXTURE_MIN_FILTER,mip?GL_LINEAR_MIPMAP_LINEAR:GL_LINEAR);
        glTexParameteri(TEX,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        if(slot==5){glTexParameteri(TEX,0x884C,0x884E);glTexParameteri(TEX,0x884D,GL_LEQUAL);}
        glTexParameteri(TEX,GL_TEXTURE_WRAP_S,repeat?GL_REPEAT:CLAMP_EDGE);
        glTexParameteri(TEX,GL_TEXTURE_WRAP_T,repeat?GL_REPEAT:CLAMP_EDGE);
    }
};
struct Renderer {
    Target noise,letters,mirror,mirDepth,hdr,depth,sunDepth,glow[6],graded,output,history,streak[2],air,movement;
    GLuint fbo{},sky{},shadow{},geometry{},blur{},flare{},atmosphere{},lens{},resolve{},show{};
    Batch buildings,street,actors,effects,panes;
    CrowdMeshes crowdMeshes;
    GLuint probe=0;
    Target probeDepth;
    int probeFace=0;
    static constexpr GLenum Cube=0x8513,PositiveX=0x8515;
    static constexpr int probeSize=512;
    float aspect{},time{},offsetX=0,offsetY=0,span=1;
    int sampleIndex=0;
    float dx=0,dy=0;
    void use(GLuint p,int level=0){
        UseProgram(p); Uniform1f(0,time); Uniform2f(1,aspect,1.f/hdr.h);
        if(p==geometry||p==shadow||p==sky||p==atmosphere||p==lens)Uniform1f(110,cityHour(time));
        Uniform1i(2,level); Uniform2f(3,offsetX+dx,offsetY+dy); Uniform1f(4,span);
    }
    void target(Target& dst,GLuint z=0){
        BindFramebuffer(FB,fbo);
        glDrawBuffer(COLOR0);
        FramebufferTexture2D(FB,COLOR0,TEX,dst.texture,0);
        FramebufferTexture2D(FB,0x8D00,TEX,z,0);
        if(CheckFramebufferStatus(FB)!=0x8CD5) throw runtime_error("Framebuffer incomplete");
        glViewport(0,0,dst.w,dst.h);
    }
    void init(int w,int h){
        aspect=float(w)/h;
        GenFramebuffers(1,&fbo);
        vector<unsigned char> data(256*256*4);
        for(auto& b:data) b=(unsigned char)(rnd()*255);
        noise.init(0,256,256,true,false,GL_RGBA8,data.data());
        letters.init(1,4096,4096,false,true,GL_RGBA8,letterAtlas().data()); letters.mipmaps();
        // Rain-blurred road reflections do not need a second full panorama.
        float mirrorScale=min(1.f,sqrtf(5400000.f/(float(w)*h)));
        mirror.init(2,int(w*mirrorScale+.5f),int(h*mirrorScale+.5f),false,true);
        probeDepth.init(3,probeSize,probeSize,false,false,0x81A6);
        ActiveTexture(0x84C0+15);
        glGenTextures(1,&probe);glBindTexture(Cube,probe);
        for(int i=0;i<6;i++)glTexImage2D(PositiveX+i,0,HALF4,probeSize,probeSize,0,GL_RGBA,GL_FLOAT,nullptr);
        glTexParameteri(Cube,GL_TEXTURE_MIN_FILTER,GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(Cube,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
        glEnable(0x884F); // seamless cubemap filtering
        mirDepth.init(3,mirror.w,mirror.h,false,false,0x81A6);
        depth.init(4,w,h,false,false,0x81A7);
        int shadowSize=w>=3840||h>=2160?4096:3072;
        sunDepth.init(5,2*shadowSize,shadowSize,false,false,0x81A6);
        hdr.init(7,w,h);
        for(int i=0;i<6;i++) glow[i].init(8+i,max(1,w>>(i+1)),max(1,h>>(i+1)));
        for(int i=0;i<2;i++)streak[i].init(2+i,glow[1].w,glow[1].h);
        air.init(2,glow[1].w,glow[1].h);
        graded.init(6,w,h,false,false,GL_RGBA8);
        movement.init(14,w,h,false,false,0x822F); // RG16F
        output.init(14,w,h);history.init(14,w,h);
        sky=program(
#include "sky.glsl.h"
        );
        shadow=program("void main(){}",true);
        geometry=program(string(
#include "ads.glsl.h"
        )+
#include "skin.glsl.h"
#include "material.glsl.h"
        ,true);
        blur=program(
#include "blur.glsl.h"
        );
        flare=program(R"GLSL(
            layout(binding=2) uniform sampler2D spread;
            in vec2 uv;out vec4 pixel;
            void main(){
                vec3 c=vec3(0.);
                for(int i=-8;i<=8;i++){
                    float k=float(i);
                    vec2 q=uv+vec2(k*(level==0?.0031:.0114)/(view.x*span),0.);
                    vec3 source=level==0?max(texture(bloom[1],q).rgb-.96,0.)+
                        .54*max(texture(bloom[2],q).rgb-.93,0.):texture(spread,q).rgb;
                    c+=source*(1.-abs(k)/9.);
                }
                pixel=vec4(c/9.,1.);
            }
        )GLSL");
        atmosphere=program(
#include "atmosphere.glsl.h"
        );
        lens=program(
#include "lens.glsl.h"
        );
        resolve=program(
#include "resolve.glsl.h"
        );
        show=program("in vec2 uv; out vec4 pixel; void main(){pixel=texture(motionImage,uv);}");
        float extent=max(span,min(1.61f,1.38f/aspect))*1.257f*aspect;
        walkLeft=extent*(.5f-offsetX)+.1f;
        walkRight=extent*(.5f+offsetX)+.02f;
        city(buildings);
        expressStation(buildings);
        plazas(buildings,street);
        buildings.upload(true); street.upload(true);
        glDepthFunc(GL_LEQUAL);
    }
    // Static architecture with live signs and lighting. Refresh one face per frame.
    void updateProbe(){
        ActiveTexture(0x84C0+15);glBindTexture(Cube,0);
        FramebufferTexture2D(FB,0x8D00,TEX,probeDepth.texture,0);
        glViewport(0,0,probeSize,probeSize);
        glDrawBuffer(COLOR0);
        int faces=probeFace==0?6:1;
        for(int i=0;i<faces;i++){
            int face=probeFace%6;
            FramebufferTexture2D(FB,COLOR0,PositiveX+face,probe,0);
            glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
            use(geometry,3+face);
            buildings.draw();
            probeFace++;
        }
        glBindTexture(Cube,probe);GenerateMipmap(Cube);
    }
    void viewScene(bool reflected){
        if(reflected) target(mirror,mirDepth.texture); else target(hdr,depth.texture);
        glClear(GL_DEPTH_BUFFER_BIT);
        glEnable(GL_DEPTH_TEST);
        // Resolve the opaque street and skyline before shading the layered
        // windows and signs. Only the remaining pixels need a sky sample.
        glColorMask(GL_FALSE,GL_FALSE,GL_FALSE,GL_FALSE);
        use(shadow,reflected);
        if(!reflected)street.draw();
        buildings.draw();
        glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
        glDepthRange(1.,1.);
        glDepthMask(GL_FALSE);
        use(sky,reflected); glDrawArrays(GL_TRIANGLES,0,3);
        glDepthRange(0.,1.);
        glDepthMask(GL_TRUE);
        use(geometry,reflected);
        if(!reflected){
            FramebufferTexture2D(FB,COLOR0+1,TEX,movement.texture,0);
            glDrawBuffer(COLOR0+1);
            glClear(GL_COLOR_BUFFER_BIT);
            const GLenum targets[]={COLOR0,COLOR0+1};
            DrawBuffers(2,targets);
            street.draw();
        }
        buildings.draw();
        actors.draw();
        for(auto& group:crowdMeshes)group.body.draw();
        // Render glass on the far side of the cabin first. Opaque occupants
        // occlude it. The near pane then adds reflections over that result.
        glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_CULL_FACE);
        glCullFace(reflected?GL_FRONT:GL_BACK);panes.draw();
        glCullFace(reflected?GL_BACK:GL_FRONT);panes.draw();
        glDisable(GL_CULL_FACE);
        if(!reflected){
            glDrawBuffer(COLOR0);
            FramebufferTexture2D(FB,COLOR0+1,TEX,0,0);
        }
        glDepthMask(GL_FALSE);
        for(auto& group:crowdMeshes)group.effects.draw();
        effects.draw();
        glDepthMask(GL_TRUE); glDisable(GL_BLEND); glDisable(GL_DEPTH_TEST);
    }
    void frame(float t,double localSeconds,int fps=0){
        // Offset the projected sample, then register last frame at the new viewpoint.
        static const float jitter[][2]={{0,0},{-.375f,.125f},{.125f,-.375f},{.375f,.375f},
                                          {-.125f,-.125f},{-.375f,-.375f},{.375f,-.125f},{.125f,.375f},{-.125f,.125f}};
        bool reuse=sampleIndex&&t>time&&t-time<.126f;
        sampleIndex=reuse?sampleIndex%8+1:1;
        float prior[]={time,offsetX,offsetY,reuse?1.f:0.f};
        int sample=reuse?sampleIndex:0;
        dx=jitter[sample][0]/hdr.w;dy=jitter[sample][1]/hdr.h;
        time=t;
        float moisture=roadMoisture(t);
        animate(actors,effects,panes,crowdMeshes,t);
        actors.upload(); effects.upload(); panes.upload();
        for(auto& group:crowdMeshes){
            group.body.upload();
            group.effects.upload();
        }
        int minutes=int(localSeconds/60)%1440;
        MetroSchedule metro(float(fmod(localSeconds,2.*MetroSchedule::leg)));
        for(GLuint p:{geometry,atmosphere}){
            UseProgram(p);
            if(p==geometry){
                Uniform1i(71,minutes);
                Uniform1f(72,moisture);
                Uniform4fv(73,32,&metro.cars[0][0][0]);
                Uniform4fv(105,2,&metro.eta[0][0]);
                Uniform1i(107,fps);
                Uniform2f(108,walkSignal(t,true)?1.f:0.f,walkSignal(t,false)?1.f:0.f);
                float power[4]={Shift(t).power(),Shift(t,1).power(),Shift(t,2).power(),Shift(t,3).power()};
                Uniform4fv(109,1,power);
            }
            Uniform1i(5,lightCount);
            Uniform4fv(6,lightCount*2,&lights[0].x);
        }
        // Near and district views share a depth atlas. Glass, projected light
        // and other effects are intentionally absent from both caster lists.
        BindFramebuffer(FB,fbo);
        glDrawBuffer(GL_NONE);glReadBuffer(GL_NONE);
        FramebufferTexture2D(FB,COLOR0,TEX,0,0);
        FramebufferTexture2D(FB,0x8D00,TEX,sunDepth.texture,0);
        glEnable(GL_DEPTH_TEST);glClear(GL_DEPTH_BUFFER_BIT);
        for(int tile=0;tile<2;tile++){
            glViewport(tile*sunDepth.h,0,sunDepth.h,sunDepth.h);
            use(shadow,tile?-2:2);
            buildings.draw();actors.draw();
            for(auto& group:crowdMeshes)group.body.draw();
        }
        updateProbe();
        glDisable(GL_DEPTH_TEST);
        ActiveTexture(0x84C2); glBindTexture(TEX,0);
        if(moisture>0.f){
            viewScene(true);
            mirror.mipmaps();
        }
        viewScene(false);
        for(int i=0;i<6;i++){target(glow[i]); use(blur,i); glDrawArrays(GL_TRIANGLES,0,3);}
        for(int i=0;i<2;i++){target(streak[i]);use(flare,i);glDrawArrays(GL_TRIANGLES,0,3);streak[i].bind();}
        target(air);use(atmosphere);glDrawArrays(GL_TRIANGLES,0,3);air.bind();
        movement.bind();
        target(graded); use(lens); glDrawArrays(GL_TRIANGLES,0,3);
        swap(output,history);
        ActiveTexture(0x84C2);glBindTexture(TEX,history.texture);
        target(output);use(resolve);Uniform4fv(70,1,prior);
        glDrawArrays(GL_TRIANGLES,0,3);
    }
    void present(int w,int h){
        BindFramebuffer(FB,0);
        glViewport(0,0,w,h);
        output.bind();
        UseProgram(show); glDrawArrays(GL_TRIANGLES,0,3);
    }
    void save(const wstring& path) {
        int w=output.w,h=output.h;
        vector<unsigned int> pixels(w*h);
        glReadBuffer(COLOR0);
        glReadPixels(0,0,w,h,0x80E1,GL_UNSIGNED_BYTE,pixels.data());
        BITMAPFILEHEADER file{}; BITMAPINFOHEADER info{};
        file.bfType=0x4D42; file.bfOffBits=sizeof(file)+sizeof(info); file.bfSize=file.bfOffBits+w*h*4;
        info.biSize=sizeof(info); info.biWidth=w; info.biHeight=h; info.biBitCount=32; info.biPlanes=1;
        FILE *fp=_wfopen(path.c_str(),L"wb");
        if(!fp) throw runtime_error("Cannot write frame.");
        fwrite(&file,sizeof(file),1,fp); fwrite(&info,sizeof(info),1,fp);
        auto count=fwrite(pixels.data(),4,pixels.size(),fp);
        if(fclose(fp)||count!=pixels.size()) throw runtime_error("Failed to save frame.");
    }
};

#include "video.h"

static bool running=true,full=false;
static POINT startMouse;
static LRESULT CALLBACK saverProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    if(full) switch(msg){
        case WM_SETCURSOR: SetCursor(nullptr); return TRUE;
        case WM_MOUSEMOVE: {
            POINT p; GetCursorPos(&p);
            if(abs(p.x-startMouse.x)>6||abs(p.y-startMouse.y)>6) running=false;
            break;
        }
        case WM_ACTIVATEAPP: if(!wp) running=false; break;
        case WM_KEYDOWN: case WM_SYSKEYDOWN: case WM_LBUTTONDOWN: case WM_RBUTTONDOWN:
        case WM_MBUTTONDOWN: case WM_MOUSEWHEEL: case WM_XBUTTONDOWN: case WM_TOUCH: running=false; return 0;
    }
    if(msg==WM_CLOSE||msg==WM_DESTROY){running=false; return 0;}
    if(msg==WM_ERASEBKGND) return 1;
    return DefWindowProcW(hwnd,msg,wp,lp);
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,LPWSTR args,int){
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    bool desktop=wcsncmp(args,L"--desktop ",10)==0;
    bool single=wcsncmp(args,L"--single ",9)==0;
    bool capture=desktop||single||wcsncmp(args,L"--render ",9)==0;
    bool stream=__argc>=2&&wcscmp(__wargv[1],L"--stream")==0;
    bool offscreen=capture||stream;
    bool preview=_wcsnicmp(args,L"/p",2)==0||_wcsnicmp(args,L"-p",2)==0;
    if(_wcsnicmp(args,L"/c",2)==0||_wcsnicmp(args,L"-c",2)==0){
        MessageBoxW(nullptr,L"Kairo Junction\n\nA living city in perpetual motion.\n\nThe view evolves continuously. Move the mouse or press any key to exit. There are no settings to configure.",L"Kairo Junction",MB_OK); return 0;
    }
    full=!preview&&!offscreen;
    HWND parent=nullptr;
    int x=0,y=0,w=1280,h=720,n=1;
    float t=0,captureRate=30;

    if(stream){
        if(GetFileType(GetStdHandle(STD_OUTPUT_HANDLE))!=FILE_TYPE_PIPE){
            fprintf(stderr,"--stream requires a video pipe. Use Kairo Live.cmd.\n");
            return 2;
        }
        const wchar_t* size=_wgetenv(L"KAIRO_STREAM_SIZE");
        if(__argc!=2){
            fprintf(stderr,"Use Kairo Live.cmd to select the streaming resolution.\n");
            return 2;
        }
        if(!size||!wcscmp(size,L"1920x1080")){
            w=1920;h=1080;
        }else if(!wcscmp(size,L"3840x2160")){
            w=3840;h=2160;
        }else{
            fprintf(stderr,"Invalid KAIRO_STREAM_SIZE. Expected 1920x1080 or 3840x2160.\n");
            return 2;
        }
        fprintf(stderr,"Kairo Live: %dx%d\n",w,h);
    }else if(capture){
        if(__argc<8) return 2;
        w=_wtoi(__wargv[2]); h=_wtoi(__wargv[3]); t=float(_wtof(__wargv[4]));
        captureRate=float(_wtof(__wargv[5])); n=_wtoi(__wargv[6]);
        if(w<64||h<64||w>8192||h>8192||captureRate<=0||n<1) return 2;
    }else if(preview){
        args+=2; while(*args==L':'||*args==' ') ++args;
        parent=(HWND)_wcstoui64(args,nullptr,10);
        RECT rect{}; if(!IsWindow(parent)||!GetClientRect(parent,&rect)||rect.right<=0||rect.bottom<=0) return 0;
        w=rect.right; h=rect.bottom;

    }else{
        x=GetSystemMetrics(SM_XVIRTUALSCREEN); y=GetSystemMetrics(SM_YVIRTUALSCREEN);
        w=GetSystemMetrics(SM_CXVIRTUALSCREEN); h=GetSystemMetrics(SM_CYVIRTUALSCREEN);
        GetCursorPos(&startMouse);
    }
    WNDCLASSW wc{}; wc.style=CS_OWNDC; wc.lpfnWndProc=saverProc; wc.hInstance=instance;
    wc.lpszClassName=L"Kairo"; wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH);
    RegisterClassW(&wc);
    HWND hwnd=CreateWindowExW(full?WS_EX_TOPMOST|WS_EX_TOOLWINDOW:0,wc.lpszClassName,L"Kairo Junction",
        preview?WS_CHILD:WS_POPUP,x,y,offscreen?32:w,offscreen?32:h,parent,nullptr,instance,nullptr);
    if(!hwnd) return 3;
    HDC dc=GetDC(hwnd);
    int status=0;
    try{
        auto begin=Clock::now();
        initGL(dc,offscreen);
        Renderer renderer;
        int iw=w,ih=h;
        if(full||desktop){
            // Keep the camera centred on the primary display across a mixed-orientation desktop.
            float vw=float(GetSystemMetrics(SM_CXVIRTUALSCREEN)),vh=float(GetSystemMetrics(SM_CYVIRTUALSCREEN));
            float pw=float(GetSystemMetrics(SM_CXSCREEN)),ph=float(GetSystemMetrics(SM_CYSCREEN));
            renderer.offsetX=.5f+(GetSystemMetrics(SM_XVIRTUALSCREEN)-.5f*pw)/vw;
            renderer.offsetY=(.5f*ph-GetSystemMetrics(SM_YVIRTUALSCREEN))/vh-.5f;
            renderer.span=vh/ph;
            if(full){
                double scale=min({1.,sqrt(17000000./(double(w)*h)),10500./w,6400./h});
                iw=int(w*scale+.5); ih=int(h*scale+.5);
            }
        }
        if(single||stream||preview||((full||desktop)&&GetSystemMetrics(SM_CMONITORS)==1)){
            // Match both horizontal edges of the original 6560 x 2562 desktop.
            // Keep its vertical centre and expose more sky and foreground.
            float aspect=float(w)/h;
            renderer.span=max(2562.f/1440.f,6560.f/(1440.f*aspect));
            renderer.offsetX=560.f/(1440.f*renderer.span*aspect);
            renderer.offsetY=561.f/(1440.f*renderer.span);
        }
        renderer.init(iw,ih);
        VideoPipe video;
        if(stream)video.init(renderer);
        if(!offscreen){ShowWindow(hwnd,SW_SHOW); if(full) SetForegroundWindow(hwnd);}
        else{glFinish();fprintf(stderr,"Setup %.3fs\n",chrono::duration<double>(Clock::now()-begin).count());}
        if(!capture)eventSeed=bits(unsigned(GetTickCount64()));
        auto start=Clock::now();
        auto previous=start;
        auto sampleStart=start;
        int frameCount=0,measuredFPS=0;
        double startSeconds=0;
        for(int i=0;running;++i){
            auto tick=Clock::now();
            MSG m;
            while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){TranslateMessage(&m); DispatchMessageW(&m);}
            if(!running||(preview&&(!IsWindow(parent)||!IsWindow(hwnd)))) break;
            SYSTEMTIME local;
            GetLocalTime(&local);
            double seconds=3600*local.wHour+60*local.wMinute+local.wSecond+.001*local.wMilliseconds;
            if(!i)startSeconds=seconds;
            double elapsed=chrono::duration<double>(tick-start).count();
            double sampleTime=chrono::duration<double>(tick-sampleStart).count();
            if(sampleTime>=1.){
                measuredFPS=int(frameCount/sampleTime+.5);
                sampleStart=tick;
                frameCount=0;
            }
            if(capture){
                float at=i/captureRate;
                renderer.frame(t+at,startSeconds+at,measuredFPS);
            }else{
                float motionTime=liveCityTime(seconds,fmod(startSeconds,3600.)+elapsed);
                if(stream)video.controls(renderer,chrono::duration<float>(tick-previous).count(),seconds,motionTime);
                renderer.frame(motionTime,seconds,measuredFPS);
            }
            previous=tick;
            ++frameCount;
            if(stream){
                video.send(renderer);
            }else if(capture){
                if(wcscmp(__wargv[7],L"-")){
                    wchar_t num[32]; swprintf_s(num,L"%05d.bmp",i);
                    renderer.save(wstring(__wargv[7])+num);
                }
                if(i==n-1){
                    glFinish();
                    fprintf(stderr,"%.2f ms/frame, %d frame(s), GL %x\n",chrono::duration<double,milli>(Clock::now()-start).count()/n,n,glGetError());
                    break;
                }
            }else{
                renderer.present(w,h);
                SwapBuffers(dc);
                double wait=(preview?66.67:(iw*ih>5400000?33.33:16.67))-chrono::duration<double,milli>(Clock::now()-tick).count();
                if(wait>=1.) Sleep(DWORD(wait));
            }
        }
    }catch(const exception& ex){
        if(offscreen) fprintf(stderr,"%s\n",ex.what());
        else if(!preview) MessageBoxA(nullptr,ex.what(),"Kairo Junction",MB_ICONERROR);
        status=1;
    }
    HGLRC context=wglGetCurrentContext();
    wglMakeCurrent(nullptr,nullptr);
    if(context) wglDeleteContext(context);
    ReleaseDC(hwnd,dc); DestroyWindow(hwnd);
    return status;
}
