// Geometry for the skyline's signs. Each pair of hex digits is one pen point.
vector<unsigned> letterAtlas(){
    const char* glyph[]={
        "0e60ce 2a9a","0e0080b2b597 0797c9ccae0e","c290302105090d3e9ecc","000e8ebdccca c4ca c4b28000",
        "c0000ece 07a7","c0000e 07a7","c290302105090d3eaecc ccc767","000e c0ce 07c7",
        "2060a0 606e 2eae","40c0cbad8e3e0b","000e c009 55ce","000ece",
        "0e0068c0ce","0e00cec0","3080b1c4cabd8e4e1d0b041130","0e0090c2c59707",
        "3080b1c4cabd8e4e1d0b041130 88ce","0e0090c2c59707 67ce","c2903021042677a7c9ccae3e0c","00c0 606e",
        "000a1d3e9ebdcac0","006ec0","003e668ec0","00ce 0ec0","0067c0 676e","00c00ece",
        "3080b1c4cabd8e4e1d0b041130","24606e 3e9e","023090c2c40ece","0030b0c2c587 4787b9bb9e3e0c",
        "9e90 9009d9","c0100797c9cb9e3e0c","c2a03011040b1d3e9ebdcb c89717","00c04e",
        "3090c2c5973726041230 3797c9cbad8e3e1d0b0937","0caecbc3a03012042797c6"
    };
    const char* words[]={"KAIRO","ORBIT","AERA","NOVA","DUSK","SKYLINE","NIGHT","METRO",
        "02","KOSMO","NORTH","SYSTEM","OPEN","RAMEN","HOTEL","SAKE",
        "ZONE 7","24","BAR","ION","DIGITAL","K O I","KAIRO 09","ROBOT",
        "MARKET","SUSHI","STATION","EAST","VOLT","CAFE","9","V E L A",
        "CLUB","TAXI","ZERO","EXPRESS","0123456789","LOOP","ORBITAL","LUX",
        "UNION","MOTION","STUDIO","DELTA","ARCADE","CARGO","BLUE","K 7",
        "AXIS","NEVE","SOL 9","VANTA","RYFT","PHASE","LYRA","ONYX",
        "HELIOS","FLUX","NEXA","MIRA","AION","ECHO","PRISM","STRATA",
        "HALCYON","TESSA","SPECTRA","NOCTIS","ALEPH","ZENITH","FORMA","ELIO",
        "FATHOM","VITRA","AZUR","ATLAS","RYDE","QBIT","PULSE","NAVIS",
        "POLARIS","ARCO","VORTEX","CALYX","HYPER","INTRA","EMBER","IVORY",
        "STACK","OASIS","DRIFT","ORIEL","SOLA TEA","FIREPOT","LINK","NIMBUS",
        "LOW TIDE","TALON","CODE RED","SALT LAB","AQUA","LINO","CLOVE","THREAD",
        "HALO","LANTERN","VIOLET","NIGHT OWL","STELLAR","RELAY","MONO","CIRRUS",
        "VALE","HIVE","BOLT","HEXA","LUMEN","APEX","SILICA","BLUE FOX",
        "NORTHSTAR","FORGE","LACE","CHIP BAR","RAW 88","TEMPO","CERES","HORIZON",
        "RADIO 5","LILAC","PATCH","ODYSSEY","MOSS","ROUGE","PILOT","CIRCUIT",
        "OPAL","TERRA","MARINA","KINETIC","PIXEL","ROOFTOP","MAGMA","IRIS",
        "VAULT","TANGO","FIREFLY","SYNC","HYDRA","TIDAL","INFINITE","SOFT AIR",
        "OMEN","KESTREL","ALTO","GALAXY","MANGO","PLUTO","CUBE","ICE TEN",
        "MAGNET","HUSH","ASTER","WILLOW","MOON BAY","SILO","PICO","FRAGMENT",
        "CANVAS","SAFFRON","OXYGEN","AURORA","SOLACE","THRIVE","PAVILION","GLOW",
        "YOU ARE HERE","ETA","1","2","3","4","5","6","7","8","9","10","11","12","A",
        "N","E","S","W","BOARDING",
        "0","1","2","3","4","5","6","7","8","9",
        "B","C","D","E","F","G","H","I","J","K","L","FPS","RIDE KAIRO","FOUR LINES","ONE CITY","CLOSED","OPENING"};
    vector<unsigned> tex(4096*4096);
    int col=0,row=0;
    auto ink=[&](int x,int y,unsigned channel){
        if(x>=0&&x<512&&y>=0&&y<128) tex[(row+127-y)*4096+col+x]|=channel;
    };
    for(int i=0;i<int(sizeof(words)/sizeof(*words));i++){
        col=i%8*512; row=i/8*128;
        string word=words[i];
        // Vary stroke weight and slant across businesses while keeping each word legible.
        float width=480.f/word.size();
        int face=i>=176?1:i>=48?(i*5+i/7)%7:0;
        float slant=face==2?.227f:face==5?-.08f:i<176&&i%5==3?.087f:0;
        float radius=face==1||face==2?1.31f:face==3?.57f:i%4==0?.88f:i%4==1?1.15f:.72f;
        auto digit=[](char c){return c>='a'?c-'a'+10:c-'0';};
        for(int j=0;j<int(word.size());j++){
            char t=word[j]; if(t==' ') continue;
            const char* path=glyph[t>='A'?t-'A':t-'0'+26];
            int last=-1;
            while(*path){
                if(*path==' '){path++;last=-1;continue;}
                int q=16*digit(path[0])+digit(path[1]);path+=2;
                if(last>=0)for(int step=0;step<=128;step++){
                    float u=step/128.f;
                    float y=(1-u)*(last%16)+u*(q%16);
                    float x=(1-u)*(last/16)+u*(q/16)+slant*(7-y);
                    for(int a=-8;a<=8;a++)for(int h=-8;h<=8;h++){
                        float dx=a/max(1.f,min(7.15f,width/17.f)),dy=h*.139f;
                        int py=14+int(y*7.1f)+h;
                        if(face==4&&py>57&&py<66)continue;
                        if(face==5)dy*=1.68f;
                        if(face==6)dx*=1.51f;
                        if(dx*dx+dy*dy<radius*radius){
                            int px=16+int(width*(j+(x+2.5f)/17));
                            // Single characters use the full width of a word cell.
                            if(i>=176&&word.size()<=2){
                                int wide=px+int(a*width/122.f);
                                for(int k=0;k<int(ceilf(width/122.f));k++)ink(wide+k,py,0xff0000ff);
                            }else ink(px+a,py,0xff0000ff);
                            // Store the shop initial separately for monogram signs.
                            if(j==0&&i>=48)ink(211+int(x*7.4f)+a,py,0x0000ff00);
                            // Pack upright letters down the blade in the unused blue channel.
                            if(i>=48&&i<92){
                                int along=16+int(width*(j+(y+2.f)/18))+h;
                                ink(along,108-int(x*7.4f)-a,0x00ff0000);
                            }
                        }
                    }
                }
                last=q;
            }
        }
    }
    return tex;
}
