R"GLSL(
in vec2 uv; out vec4 pixel;
void main(){
    vec2 stepUV=.5/vec2(textureSize(beauty,0))*exp2(float(level));
    vec3 c=vec3(0.);
    for(int j=-1;j<=1;j++) for(int i=-1;i<=1;i++){
        vec2 q=uv+vec2(i,j)*stepUV*1.5;
        vec3 v=level==0?textureLod(beauty,q,0.).rgb:textureLod(bloom[level-1],q,0.).rgb;
        c+=v*((i==0?.5:.25)*(j==0?.5:.25));
    }
    pixel=vec4(c,1.);
}
)GLSL"
